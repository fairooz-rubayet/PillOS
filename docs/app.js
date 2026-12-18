(function(){
  const navToggle = document.getElementById('navToggle');
  const siteNav = document.getElementById('siteNav');
  if (navToggle && siteNav) {
    navToggle.addEventListener('click', function(){
      const open = siteNav.classList.toggle('open');
      navToggle.setAttribute('aria-expanded', open ? 'true' : 'false');
    });
    siteNav.querySelectorAll('a').forEach(function(a){
      a.addEventListener('click', function(){ siteNav.classList.remove('open'); navToggle.setAttribute('aria-expanded','false'); });
    });
  }

  const ports = {
    bluepill: { name: 'STM32F103C8T6 — Blue Pill', dir: 'ports/stm32f103-bluepill', board:'bluepill' },
    stm32f4_discovery: { name: 'STM32F407VG — Discovery', dir: 'ports/stm32f407-discovery', board:'stm32f4_discovery' },
    rp2040: { name: 'RP2040 — Raspberry Pi Pico', dir: 'ports/rp2040-pico', board:'rp2040' },
    samd21_zero: { name: 'SAMD21G18A — Arduino Zero', dir: 'ports/samd21-zero', board:'samd21_zero' },
    nrf52840: { name: 'nRF52840 — Nordic', dir: 'ports/nrf52840', board:'nrf52840' },
    uno: { name: 'ATmega328P — Arduino Uno', dir: 'ports/atmega328p-uno', board:'uno' }
  };

  const select = document.getElementById('portSelect');
  const cmdText = document.getElementById('cmdText');
  const cmdPortName = document.getElementById('cmdPortName');
  function setPort(key){
    const p = ports[key] || ports.bluepill;
    if (cmdPortName) cmdPortName.textContent = p.name;
    if (cmdText) cmdText.textContent = [
      '# from repo root (unified dispatcher)',
      'make BOARD=' + p.board,
      'make BOARD=' + p.board + ' test',
      '',
      '# or inside the port',
      'cd ' + p.dir,
      'make',
      'make test'
    ].join('\n');
    document.querySelectorAll('.port-card').forEach(function(card){
      card.classList.toggle('active', card.getAttribute('data-port') === key);
    });
    if (select && select.value !== key) select.value = key;
  }
  if (select) {
    select.addEventListener('change', function(e){ setPort(e.target.value); });
  }
  document.querySelectorAll('.port-card').forEach(function(card){
    card.addEventListener('click', function(e){
      if (e.target.closest('a')) return;
      const key = card.getAttribute('data-port');
      if (key) setPort(key);
    });
  });
  setPort('bluepill');

  document.querySelectorAll('.copy-btn').forEach(function(btn){
    btn.addEventListener('click', async function(){
      const id = btn.getAttribute('data-copy');
      const el = id ? document.getElementById(id) : null;
      if (!el) return;
      const text = el.textContent;
      try {
        await navigator.clipboard.writeText(text);
        const old = btn.textContent; btn.textContent = 'Copied';
        setTimeout(function(){ btn.textContent = old; }, 1200);
      } catch(err) {
        const ta = document.createElement('textarea');
        ta.value = text; document.body.appendChild(ta); ta.select();
        try { document.execCommand('copy'); btn.textContent = 'Copied'; setTimeout(function(){ btn.textContent='Copy'; }, 1200); } catch(e) {}
        document.body.removeChild(ta);
      }
    });
  });
})();
