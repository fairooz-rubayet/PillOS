(function(){
  const mount = document.getElementById('asciiLogo');
  if(!mount) return;
  const out = document.getElementById('asciiLogoArt');
  const status = document.getElementById('asciiStatus');
  const btnBoot = document.getElementById('asciiBoot');
  const btnPause = document.getElementById('asciiPause');
  const btnReset = document.getElementById('asciiReset');

  // The logo: a pill/chip hybrid (Blue Pill + MCU + OS). Characters ARE the logo.
  const logoLines = [
"            .-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-.",
"       _.-='  o   o   o   o   o   o   o   o   o   o  '=-._",
"    .-'  .-----------------------------------------------.  '-.",
"   /    /  [ ]===+===============================+===[ ]  \\    \\",
"  |    /   |     |  01001001 01001111 01010011  |     |   \\    |",
"  |   |    | .---+---.   .-----------.   .---+---. |    |   |",
"  |   | [=]| |  ARM  |===|  P I L L  |===|  OS   | |[=] |   |",
"  |   |    | | cortex|---|  C / ASM  |---| kernel| |    |   |",
"  |   | [=]| '---+---'   '-----------'   '---+---' |[=] |   |",
"  |    \\   |     |  01001011 01000101 01001100  |     |   /    |",
"   \\    \\  [ ]===+===========+===+===========+===[ ]  /    /",
"    '-._  '-----------------------------------------------'  _.-'",
"       '-._  o   o   o   o   o   o   o   o   o   o   _.-'",
"            '-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-'"
  ];

  function isLetterZone(row, col, line){
    return /[A-Za-z\/]/.test(line[col]) && col > 18 && col < 55 && row >=5 && row <=9;
  }
  function isBinary(ch){ return ch==='0' || ch==='1'; }

  function render(lines){
    let html = '';
    for(let r=0;r<lines.length;r++){
      const line = lines[r];
      for(let c=0;c<line.length;c++){
        const ch = line[c];
        if(ch === ' ') { html += ' '; continue; }
        let cl = 'd';
        if(isBinary(ch)) cl = 'b';
        else if(isLetterZone(r,c,line)) cl = 't';
        else if(ch==='o' || ch==='[' || ch===']' || ch==='(' || ch===')') cl = 'p';
        else if("+=-|/\\._'=-".indexOf(ch) !== -1) cl = 'f';
        else cl = 'd';
        if((r===0||r===13) && (ch==='.'||ch==='-'||ch==='=' )) cl='p';
        if((r===1||r===12) && (ch==="_"||ch==="-"||ch==="="||ch==="'"||ch==="."||ch==="o")) cl='p';
        html += '<span class="'+cl+'">'+escapeHtml(ch)+'</span>';
      }
      html += '\n';
    }
    out.innerHTML = html;
  }
  function escapeHtml(s){ return s.replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;'); }

  let revealed = 0;
  const totalChars = logoLines.reduce((a,l)=>a+l.length,0);
  let bootTimer = null;
  let flowTimer = null;
  let paused = false;
  let bootDone = false;

  function blankLines(){ return logoLines.map(l => l.replace(/[^\n]/g,' ')); }
  function setStatus(t){ if(status) status.textContent = t; }
  function renderPartial(n){
    let count = 0;
    const outLines = [];
    for(const line of logoLines){
      let s = '';
      for(let i=0;i<line.length;i++){ s += (count < n ? line[i] : ' '); count++; }
      outLines.push(s);
    }
    render(outLines);
  }
  function stopBoot(){ if(bootTimer){ clearInterval(bootTimer); bootTimer=null; } }
  function stopFlow(){ if(flowTimer){ clearInterval(flowTimer); flowTimer=null; } }

  function startFlow(){
    stopFlow();
    flowTimer = setInterval(function(){
      if(paused || !bootDone) return;
      const mixed = logoLines.map((line,r)=> line.split('').map((ch,c)=>{
        if(isBinary(ch)){ if(Math.random() < 0.08) return ch === '0' ? '1' : '0'; }
        if((r===4 || r===9) && c>18 && c<55){
          if(/[01]/.test(ch) && Math.random() < 0.03) return Math.random() < 0.5 ? '0':'1';
        }
        if(ch==='o' && Math.random()<0.02) return 'o';
        return ch;
      }).join(''));
      render(mixed);
    }, 120);
  }

  function boot(){
    stopBoot(); stopFlow();
    paused = false; bootDone = false; revealed = 0;
    if(btnPause) { btnPause.textContent = 'PAUSE'; btnPause.setAttribute('aria-pressed','false'); }
    setStatus('BOOTING');
    render(blankLines());
    bootTimer = setInterval(function(){
      if(paused) return;
      revealed += 18;
      if(revealed >= totalChars){
        revealed = totalChars;
        renderPartial(revealed);
        stopBoot();
        bootDone = true;
        setStatus('RUNNING');
        startFlow();
        return;
      }
      renderPartial(revealed);
    }, 20);
  }

  function reset(){
    stopBoot(); stopFlow();
    paused = false; bootDone = false; revealed = 0;
    if(btnPause) { btnPause.textContent = 'PAUSE'; btnPause.setAttribute('aria-pressed','false'); }
    setStatus('READY');
    render(logoLines);
  }

  if(btnBoot) btnBoot.addEventListener('click', function(){ if(bootDone){ reset(); setTimeout(boot, 80); } else { boot(); } });
  if(btnPause) btnPause.addEventListener('click', function(){
    if(!bootDone && !bootTimer){ return; }
    paused = !paused;
    btnPause.textContent = paused ? 'RESUME' : 'PAUSE';
    btnPause.setAttribute('aria-pressed', paused ? 'true':'false');
    setStatus(paused ? 'PAUSED' : (bootDone ? 'RUNNING' : 'BOOTING'));
  });
  if(btnReset) btnReset.addEventListener('click', reset);

  render(logoLines);
  setStatus('READY');
  const reduce = window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  if(!reduce){ setTimeout(boot, 500); }
})();
