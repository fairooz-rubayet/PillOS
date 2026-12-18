#!/usr/bin/env python3
"""Static repository audit for PillOS (stdlib only, no network, no execution
of repo code). Used by the weekly GitHub Actions audit and /audit command.

Checks:
  1. TODO/FIXME/XXX/HACK markers (file:line)
  2. Hardcoded-secret patterns (value redacted in output)
  3. Firmware modules with no reference in the host test harness
  4. Broken relative links in README/docs Markdown
  5. GitHub workflows missing a top-level `permissions:` block

Exit code 0 by default (findings are a report, not a build failure);
--strict exits 1 when any finding exists. --json PATH writes machine output.
"""
import argparse, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SKIP_DIRS = {".git", "build", "node_modules", "__pycache__"}
TEXT_EXT = {".c", ".h", ".py", ".md", ".yml", ".yaml", ".toml", ".txt",
            ".json", ".jsonc", ".ld", ".ps1", "Makefile", ""}
MARKER = re.compile(r"\b(TODO|FIXME|XXX|HACK)\b")
SECRET = re.compile(
    r"(?i)(api[_-]?key|secret|passwd|password|access[_-]?token|auth[_-]?token)"
    r"\s*[:=]\s*['\"]([^'\"]{8,})['\"]")
PRIVATE_KEY = re.compile(r"-----BEGIN [A-Z ]*PRIVATE KEY-----")
KNOWN_TOKEN = re.compile(r"\b(ghp_[A-Za-z0-9]{20,}|sk-[A-Za-z0-9]{20,})\b")
LINK = re.compile(r"\]\(([^)]+)\)")


def iter_files():
    for dirpath, dirs, files in os.walk(ROOT):
        dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
        for f in files:
            if os.path.splitext(f)[1] in TEXT_EXT or f == "Makefile":
                yield os.path.join(dirpath, f)


def rel(p):
    return os.path.relpath(p, ROOT).replace(os.sep, "/")


def audit():
    findings = []
    test_src = ""
    host_test = os.path.join(ROOT, "tests", "host_test.c")
    if os.path.exists(host_test):
        test_src = open(host_test, encoding="utf-8", errors="replace").read()

    for path in iter_files():
        r = rel(path)
        if r == "tools/audit_repo.py":
            continue  # self-scan would only flag its own patterns
        try:
            lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
        except OSError:
            continue
        is_md = path.endswith(".md")
        for i, line in enumerate(lines, 1):
            if is_md or ".test(" in line or "markers added" in line:
                continue  # prose/detector mentions of markers are not debt markers
            m = MARKER.search(line)
            if m:
                findings.append({"check": "marker", "file": r, "line": i,
                                 "severity": "info", "detail": f"{m.group(1)}: {line.strip()[:100]}"})
            s = SECRET.search(line)
            if s:
                findings.append({"check": "secret", "file": r, "line": i,
                                 "severity": "high",
                                 "detail": f"hardcoded {s.group(1)} assignment (value redacted)"})
            if PRIVATE_KEY.search(line):
                findings.append({"check": "secret", "file": r, "line": i,
                                 "severity": "high", "detail": "private key material present"})
            if KNOWN_TOKEN.search(line):
                findings.append({"check": "secret", "file": r, "line": i,
                                 "severity": "high", "detail": "token-shaped string present (redacted)"})
        if path.endswith(".md"):
            for i, line in enumerate(lines, 1):
                for url in LINK.findall(line):
                    url = url.split("#")[0]
                    if not url or url.startswith(("http://", "https://", "mailto:", "#")):
                        continue
                    target = os.path.normpath(os.path.join(os.path.dirname(path), url))
                    if os.path.commonpath([target, ROOT]) != ROOT:
                        continue  # GitHub-relative link (e.g. ../../releases) — not locally verifiable
                    if not os.path.exists(target):
                        findings.append({"check": "broken-link", "file": r, "line": i,
                                         "severity": "medium", "detail": f"link target missing: {url}"})

    fw = os.path.join(ROOT, "firmware")
    if os.path.isdir(fw):
        for f in sorted(os.listdir(fw)):
            if f.endswith(".c"):
                stem = f[:-2]
                if stem not in test_src:
                    findings.append({"check": "no-host-test-ref", "file": f"firmware/{f}",
                                     "line": 0, "severity": "info",
                                     "detail": "no reference in tests/host_test.c (may be hardware-bound; verify) "})

    wf_dir = os.path.join(ROOT, ".github", "workflows")
    if os.path.isdir(wf_dir):
        for f in sorted(os.listdir(wf_dir)):
            if f.endswith((".yml", ".yaml")):
                text = open(os.path.join(wf_dir, f), encoding="utf-8", errors="replace").read()
                if not re.search(r"^permissions:", text, re.M):
                    findings.append({"check": "workflow-permissions", "file": f".github/workflows/{f}",
                                     "line": 0, "severity": "medium",
                                     "detail": "no top-level permissions: block (least-privilege violation)"})
    return findings


def main():
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", metavar="PATH", help="also write JSON findings to PATH")
    ap.add_argument("--strict", action="store_true", help="exit 1 if any finding exists")
    args = ap.parse_args()

    findings = audit()
    by = {}
    for f in findings:
        by.setdefault(f["check"], []).append(f)
    print("# PillOS static audit report\n")
    print(f"Total findings: {len(findings)} "
          f"({', '.join(f'{k}={len(v)}' for k, v in sorted(by.items())) or 'none'})\n")
    for check in sorted(by):
        print(f"## {check} ({len(by[check])})")
        for f in by[check][:50]:
            loc = f["file"] + (f":{f['line']}" if f["line"] else "")
            print(f"- [{f['severity']}] {loc} — {f['detail']}")
        if len(by[check]) > 50:
            print(f"- …and {len(by[check]) - 50} more (see JSON output)")
        print()
    if args.json:
        with open(args.json, "w", encoding="utf-8") as fh:
            json.dump({"root": ROOT, "total": len(findings), "findings": findings}, fh, indent=2)
    return 1 if (args.strict and findings) else 0


if __name__ == "__main__":
    sys.exit(main())
