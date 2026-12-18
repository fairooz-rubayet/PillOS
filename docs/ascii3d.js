(function(){
  const pre = document.getElementById('ascii3d');
  const wrap = document.getElementById('ascii3dWrap');
  if(!pre || !wrap) return;
  const statusEl = document.getElementById('ascii3dStatus');
  const btnPause = document.getElementById('ascii3dPause');
  const btnReset = document.getElementById('ascii3dReset');

  const reduce = window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  let W = 78, H = 34; // char grid
  function sizeGrid(){
    const w = wrap.clientWidth || 600;
    if(w < 420){ W = 54; H = 28; }
    else if(w < 560){ W = 64; H = 30; }
    else { W = 78; H = 34; }
  }
  sizeGrid();

  // Build capsule points with normals
  const pts = [];
  const R = 1.0;      // radius
  const CY = 1.25;    // cylinder half-height
  // cylinder
  for(let yStep=0;yStep<=36;yStep++){
    const y = -CY + (2*CY)*yStep/36;
    const ring = 72;
    for(let i=0;i<ring;i++){
      const a = (Math.PI*2)*i/ring;
      const x = Math.cos(a)*R;
      const z = Math.sin(a)*R;
      pts.push({x,y,z,nx:Math.cos(a),ny:0,nz:Math.sin(a),kind:'body'});
    }
  }
  // caps (hemispheres)
  for(let pStep=1;pStep<=18;pStep++){
    const phi = (Math.PI/2)*pStep/18; // 0..pi/2
    const rr = Math.cos(phi)*R;
    const dy = Math.sin(phi)*R;
    const ring = Math.max(12, Math.floor(72*Math.cos(phi)));
    for(let i=0;i<ring;i++){
      const a = (Math.PI*2)*i/ring;
      const x = Math.cos(a)*rr;
      const z = Math.sin(a)*rr;
      // top cap
      let nx=Math.cos(a)*Math.cos(phi), ny=Math.sin(phi), nz=Math.sin(a)*Math.cos(phi);
      pts.push({x,y:CY+dy,z,nx,ny,nz,kind:'body'});
      // bottom cap
      pts.push({x,y:-CY-dy,z,nx,ny:-ny,nz,kind:'body'});
    }
  }
  // circuit trace accent (a band/groove line) - original motif
  for(let i=0;i<160;i++){
    const a = (Math.PI*2)*i/160;
    // trace wraps around middle with a small zig
    const zig = (i%20<10) ? 0.12 : -0.12;
    const y = zig;
    const x = Math.cos(a)*(R+0.01);
    const z = Math.sin(a)*(R+0.01);
    pts.push({x,y,z,nx:Math.cos(a),ny:0,nz:Math.sin(a),kind:'trace'});
  }
  // center split line
  for(let yStep=0;yStep<=40;yStep++){
    const y = -CY- R*0.9 + (2*(CY+R*0.9))*yStep/40;
    for(let side=-1;side<=1;side+=2){
      const a = side * Math.PI*0.5; // front/back seam subtle
      const x = Math.cos(a)*(R+0.005);
      const z = Math.sin(a)*(R+0.005);
      pts.push({x,y,z,nx:Math.cos(a),ny:0,nz:Math.sin(a),kind:'trace'});
    }
  }

  const ramp = " .:-=+*#%@";
  let yaw = 0.6;
  let pitch = -0.35;
  let auto = !reduce;
  let dragging = false;
  let lastX=0,lastY=0;
  let visible = true;
  let raf = null;

  function setStatus(t){ if(statusEl) statusEl.textContent = t; }

  function rotateY(p, a){ const ca=Math.cos(a), sa=Math.sin(a); return {x:p.x*ca+p.z*sa, y:p.y, z:-p.x*sa+p.z*ca}; }
  function rotateX(p, a){ const ca=Math.cos(a), sa=Math.sin(a); return {x:p.x, y:p.y*ca-p.z*sa, z:p.y*sa+p.z*ca}; }

  function render(){
    sizeGrid();
    const zbuf = new Float32Array(W*H).fill(-1e9);
    const cbuf = new Array(W*H).fill(' ');
    const tbuf = new Array(W*H).fill(''); // kind marker

    const light = norm({x:0.4,y:0.6,z:1.0});
    const camDist = 4.2;
    const fov = 2.2;
    const cosP=Math.cos(pitch), sinP=Math.sin(pitch);
    const cosY=Math.cos(yaw), sinY=Math.sin(yaw);

    for(let i=0;i<pts.length;i++){
      const p = pts[i];
      // rotate yaw then pitch
      let x = p.x*cosY + p.z*sinY;
      let z = -p.x*sinY + p.z*cosY;
      let y = p.y;
      let y2 = y*cosP - z*sinP;
      let z2 = y*sinP + z*cosP;

      let nx = p.nx*cosY + p.nz*sinY;
      let nz = -p.nx*sinY + p.nz*cosY;
      let ny = p.ny;
      let ny2 = ny*cosP - nz*sinP;
      let nz2 = ny*sinP + nz*cosP;

      const zz = z2 + camDist;
      if(zz <= 0.2) continue;
      const persp = fov/zz;
      const sx = Math.floor(W/2 + x*persp*W*0.28);
      const sy = Math.floor(H/2 - y2*persp*H*0.55);
      if(sx<0||sx>=W||sy<0||sy>=H) continue;
      const idx = sy*W+sx;
      const depth = -zz;
      if(depth > zbuf[idx]){
        zbuf[idx]=depth;
        // lighting
        let diff = nx*light.x + ny2*light.y + nz2*light.z;
        diff = Math.max(0, diff);
        const spec = Math.pow(Math.max(0, diff), 6) * 0.25;
        let lum = 0.12 + diff*0.75 + spec;
        lum = Math.max(0, Math.min(1, lum));
        let ci = Math.floor(lum*(ramp.length-1));
        if(ci<0) ci=0; if(ci>=ramp.length) ci=ramp.length-1;
        let ch = ramp[ci];
        if(p.kind==='trace'){
          // make trace pop
          const tc = "@%#*+=".charAt(Math.min(5, Math.floor(lum*6)));
          ch = tc;
        }
        cbuf[idx]=ch;
        tbuf[idx]=p.kind;
      }
    }

    // build string
    let outStr = '';
    for(let y=0;y<H;y++){
      for(let x=0;x<W;x++){
        outStr += cbuf[y*W+x];
      }
      if(y<H-1) outStr += '\n';
    }
    pre.textContent = outStr;
  }

  function frame(){
    if(!visible){ raf = null; return; }
    if(auto && !dragging){ yaw += 0.012; }
    render();
    raf = requestAnimationFrame(frame);
  }
  function start(){ if(!raf){ raf = requestAnimationFrame(frame); } }
  function stop(){ if(raf){ cancelAnimationFrame(raf); raf=null; } }

  function norm(v){ const l=Math.sqrt(v.x*v.x+v.y*v.y+v.z*v.z)||1; return {x:v.x/l,y:v.y/l,z:v.z/l}; }

  // controls
  if(btnPause) btnPause.addEventListener('click', function(){
    auto = !auto;
    btnPause.textContent = auto ? 'PAUSE' : 'RESUME';
    btnPause.setAttribute('aria-pressed', auto ? 'false':'true');
    setStatus(auto ? 'LIVE' : 'PAUSED');
    if(auto) start();
  });
  if(btnReset) btnReset.addEventListener('click', function(){
    yaw = 0.6; pitch = -0.35; render();
  });

  // drag
  function onDown(x,y){ dragging=true; lastX=x; lastY=y; wrap.classList.add('dragging'); }
  function onMove(x,y){ if(!dragging) return; const dx=x-lastX, dy=y-lastY; lastX=x; lastY=y; yaw += dx*0.01; pitch += dy*0.008; pitch=Math.max(-1.2,Math.min(1.2,pitch)); if(!auto) render(); }
  function onUp(){ dragging=false; wrap.classList.remove('dragging'); }

  const screen = document.getElementById('ascii3dScreen') || wrap;
  screen.addEventListener('mousedown', function(e){ onDown(e.clientX,e.clientY); });
  window.addEventListener('mousemove', function(e){ onMove(e.clientX,e.clientY); });
  window.addEventListener('mouseup', onUp);
  screen.addEventListener('touchstart', function(e){ if(e.touches.length===1){ const t=e.touches[0]; onDown(t.clientX,t.clientY);} }, {passive:true});
  window.addEventListener('touchmove', function(e){ if(dragging && e.touches.length===1){ const t=e.touches[0]; onMove(t.clientX,t.clientY);} }, {passive:true});
  window.addEventListener('touchend', onUp);

  // pause when offscreen
  if('IntersectionObserver' in window){
    const io = new IntersectionObserver(function(entries){
      visible = entries[0] && entries[0].isIntersecting;
      if(visible) start(); else stop();
    }, {threshold:0.05});
    io.observe(wrap);
  }

  // initial render
  render();
  if(reduce){ auto=false; if(btnPause){ btnPause.textContent='RESUME'; btnPause.setAttribute('aria-pressed','true'); } setStatus('PAUSED'); render(); }
  else { start(); }

  window.addEventListener('resize', function(){ sizeGrid(); if(!auto) render(); });
})();
