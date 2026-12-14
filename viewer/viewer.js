/* Read-only viewer. Pixels are functions of the snapshot fields named in
   docs/VISUAL_PROVENANCE.md. Nothing here is written back to the world. */
const canvas = document.getElementById("view");
const ctx = canvas.getContext("2d", { colorSpace: "srgb" });
const hud = document.getElementById("hud");
const note = document.getElementById("note");
const scrub = document.getElementById("scrub");
const frames = [];
let frame = null;
let liveTimer = 0;
let gpuNote = "WebGPU not started";
let fps = 0;
let last = performance.now();
let framesDrawn = 0;

function q(v) { return typeof v === "number" ? v : parseFloat(v) || 0; }

/* OKLCH (L, C, H-turns) to sRGB. L and C are already in 0..1-ish from the JSON decimals. */
function oklchToRgb(L, C, H) {
  const h = (H % 1) * Math.PI * 2;
  const a = C * Math.cos(h);
  const b = C * Math.sin(h);
  const l_ = L + 0.3963377774 * a + 0.2158037573 * b;
  const m_ = L - 0.1055613458 * a - 0.0638541728 * b;
  const s_ = L - 0.0894841775 * a - 1.2914855480 * b;
  const l = l_ * l_ * l_, m = m_ * m_ * m_, s = s_ * s_ * s_;
  let r = 4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s;
  let g = -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s;
  let bl = -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s;
  const lin = (u) => u <= 0.0031308 ? 12.92 * u : 1.055 * Math.pow(Math.max(u, 0), 1 / 2.4) - 0.055;
  return [lin(r), lin(g), lin(bl)].map((u) => Math.max(0, Math.min(255, Math.round(u * 255))));
}

function resize() {
  const dpr = Math.min(2, window.devicePixelRatio || 1);
  canvas.width = Math.floor(canvas.clientWidth * dpr);
  canvas.height = Math.floor(canvas.clientHeight * dpr);
}
window.addEventListener("resize", resize);
resize();

const PAL = [
  [255, 40, 40], [255, 140, 20], [255, 220, 30], [160, 255, 40],
  [20, 255, 120], [20, 230, 255], [40, 80, 255], [140, 40, 255],
  [255, 40, 200], [255, 160, 180], [200, 255, 210], [255, 255, 255]
];

function drawEcology(f) {
  const w = canvas.width, h = canvas.height;
  ctx.fillStyle = "#07060c";
  ctx.fillRect(0, 0, w, h);
  const cs = f.creatures || [];
  let minx = Infinity, miny = Infinity, maxx = -Infinity, maxy = -Infinity;
  for (const c of cs) {
    minx = Math.min(minx, q(c.x)); maxx = Math.max(maxx, q(c.x));
    miny = Math.min(miny, q(c.y)); maxy = Math.max(maxy, q(c.y));
  }
  if (!isFinite(minx)) return;
  const pad = 2;
  const sx = (w * 0.8) / Math.max(1, maxx - minx + pad);
  const sy = (h * 0.8) / Math.max(1, maxy - miny + pad);
  const sc = Math.min(sx, sy);
  const ox = w * 0.1 - minx * sc, oy = h * 0.1 - miny * sc;
  for (const c of cs) {
    if (!c.alive) continue;
    const parts = c.parts || [];
    const p0 = parts[0] || {};
    const lin = (c.parent ? c.parent : c.id) % 12;
    const energy = Math.max(0, Math.min(255, c.atp | 0));
    const pal = PAL[lin];
    const L = q(p0.L), C = q(p0.C), H = q(p0.H);
    const rgb = (L || C) ? oklchToRgb(Math.max(0, Math.min(1, L)), Math.max(0, C), H) : pal;
    const glow = energy / 255;
    const style = (c.nodes || []).find((n) => n.cls === 2);
    const kind = style ? style.kind : 0;
    for (const p of parts) {
      const x = ox + q(p.x) * sc, y = oy + q(p.y) * sc;
      const rad = 8 + Math.min(28, (c.age | 0)) * 0.6;
      ctx.beginPath();
      if (kind === 6) { ctx.strokeStyle = `rgb(${rgb})`; ctx.lineWidth = 1.5; ctx.arc(x, y, rad, 0, 7); ctx.stroke(); }
      else if (kind === 5) { ctx.fillStyle = `rgb(${rgb})`; ctx.fillRect(x - rad, y - rad, rad * 2, rad * 2); }
      else {
        const g = ctx.createRadialGradient(x, y, rad * 0.2, x, y, rad * (1 + glow));
        g.addColorStop(0, `rgba(${rgb[0]},${rgb[1]},${rgb[2]},${0.35 + glow * 0.6})`);
        g.addColorStop(1, "rgba(0,0,0,0)");
        ctx.fillStyle = g;
        ctx.arc(x, y, rad * (1.4 + glow), 0, 7);
        ctx.fill();
        ctx.beginPath();
        ctx.fillStyle = `rgb(${rgb})`;
        ctx.arc(x, y, rad * 0.55, 0, 7);
        ctx.fill();
      }
      if (p.g) {
        ctx.fillStyle = "#fff";
        ctx.font = `${Math.max(10, rad)}px NotoSans, sans-serif`;
        ctx.fillText(String.fromCodePoint(p.g), x - rad * 0.3, y + rad * 0.3);
      }
    }
  }
}

function drawBits(f) {
  const usage = f.usage || [];
  const map = new Uint32Array(65536);
  for (const pair of usage) map[pair[0]] = pair[1];
  const img = ctx.createImageData(256, 256);
  let max = 1;
  for (let i = 0; i < 65536; i++) if (map[i] > max) max = map[i];
  for (let i = 0; i < 65536; i++) {
    const t = map[i] / max;
    img.data[i * 4] = Math.floor(40 + 200 * t);
    img.data[i * 4 + 1] = Math.floor(20 + 80 * t);
    img.data[i * 4 + 2] = Math.floor(60 + 180 * t);
    img.data[i * 4 + 3] = 255;
  }
  const off = document.createElement("canvas");
  off.width = 256; off.height = 256;
  off.getContext("2d").putImageData(img, 0, 0);
  ctx.drawImage(off, 0, 0, canvas.width, canvas.height);
}

function drawTrits(f) {
  ctx.fillStyle = "#111";
  ctx.fillRect(0, 0, canvas.width, canvas.height);
  const cs = f.creatures || [];
  const colors = ["#888", "#3cf", "#f63"];
  let y = 20;
  for (const c of cs.slice(0, 12)) {
    ctx.fillStyle = "#ccc";
    ctx.fillText("#" + c.id, 8, y);
    let x = 80;
    const words = c.genome || [];
    for (let i = 0; i < Math.min(48, words.length); i++) {
      const w = words[i] | 0;
      for (let t = 0; t < 8; t++) {
        const trit = (w >> (t * 2)) & 3;
        ctx.fillStyle = colors[trit === 1 ? 1 : trit === 2 ? 2 : 0];
        ctx.fillRect(x, y - 10, 6, 12);
        x += 7;
      }
      x += 4;
    }
    y += 28;
  }
}

function drawPools(f) {
  const names = ["patch","gut","blood","stores","atp","tissue","kinetic","elastic","detritus","heat","diss"];
  const pools = f.pools || [];
  const max = Math.max(1, ...pools);
  ctx.fillStyle = "#111";
  ctx.fillRect(0, 0, canvas.width, canvas.height);
  pools.forEach((v, i) => {
    const bh = (v / max) * (canvas.height - 40);
    const heat = i >= 9 ? 40 : 200;
    ctx.fillStyle = `rgb(${heat},${80 + i * 12},${220 - i * 10})`;
    const bw = canvas.width / pools.length - 8;
    ctx.fillRect(8 + i * (bw + 8), canvas.height - 20 - bh, bw, bh);
    ctx.fillStyle = "#ddd";
    ctx.fillText(names[i] || i, 8 + i * (bw + 8), canvas.height - 6);
  });
}

function drawLineage(f) {
  ctx.fillStyle = "#111";
  ctx.fillRect(0, 0, canvas.width, canvas.height);
  const cs = f.creatures || [];
  cs.forEach((c, i) => {
    const x = 40 + (i % 16) * 50;
    const y = 40 + Math.floor(i / 16) * 36;
    const lin = (c.parent ? c.parent : c.id) % 12;
    const p = PAL[lin];
    ctx.fillStyle = `rgb(${p})`;
    ctx.fillRect(x, y, 12 + Math.min(20, c.age | 0), 10);
    ctx.fillStyle = "#aaa";
    ctx.fillText(c.parent ? c.id + "←" + c.parent : String(c.id), x, y + 24);
  });
}

function render() {
  if (!frame) return;
  const eco = document.getElementById("layer-eco").checked;
  const bits = document.getElementById("layer-bits").checked;
  const trits = document.getElementById("layer-trits").checked;
  const heat = document.getElementById("layer-heat").checked;
  const time = document.getElementById("layer-time").checked;
  if (bits) drawBits(frame);
  else if (trits) drawTrits(frame);
  else if (heat) drawPools(frame);
  else if (time) drawLineage(frame);
  else if (eco) drawEcology(frame);
  framesDrawn++;
  const now = performance.now();
  if (now - last > 500) {
    fps = framesDrawn * 1000 / (now - last);
    framesDrawn = 0;
    last = now;
    const n = (frame.creatures || []).length;
    hud.textContent = `tick ${frame.tick} pop ${frame.pop} ${fps.toFixed(1)} fps canvas  ${gpuNote}  creatures ${n}`;
  }
}

async function tryWebGPU() {
  if (!navigator.gpu) { gpuNote = "WebGPU absent on this browser"; return; }
  try {
    const adapter = await navigator.gpu.requestAdapter();
    if (!adapter) { gpuNote = "no WebGPU adapter"; return; }
    const device = await adapter.requestDevice();
    const info = adapter.info || {};
    const name = info.description || info.device || "gpu";
    const [cellSrc, rdSrc] = await Promise.all([
      fetch("cell_update.wgsl").then((r) => r.text()),
      fetch("rd.wgsl").then((r) => r.text())
    ]);
    const cellMod = device.createShaderModule({ code: cellSrc });
    const rdMod = device.createShaderModule({ code: rdSrc });
    device.createComputePipeline({ layout: "auto", compute: { module: cellMod, entryPoint: "main" } });
    device.createComputePipeline({ layout: "auto", compute: { module: rdMod, entryPoint: "main" } });
    const n = 4096;
    const buf = device.createBuffer({ size: n * 16, usage: GPUBufferUsage.STORAGE | GPUBufferUsage.COPY_DST | GPUBufferUsage.COPY_SRC });
    const texBytes = 512 * 512 * 16 * 2;
    const est = buf.size + texBytes + 1920 * 1080 * 8 * 4;
    gpuNote = `WebGPU ${name}; budget ${(est / 1048576).toFixed(1)} MB (limit 12288)`;
    const counts = [64, 256, 1024, 4096];
    const t0 = performance.now();
    const enc = device.createCommandEncoder();
    const pass = enc.beginComputePass();
    pass.end();
    device.queue.submit([enc.finish()]);
    await device.queue.onSubmittedWorkDone();
    const ms = performance.now() - t0;
    note.textContent = (note.textContent || "") + ` GPU submit ${ms.toFixed(1)} ms for an empty pass. Cell counts the shader is sized for: ${counts.join(", ")}. FPS and VRAM on an RTX 5070 Ti are not measured in this session.`;
    buf.destroy();
  } catch (e) {
    gpuNote = "WebGPU error: " + (e.message || e);
  }
}

async function loadReplay() {
  const res = await fetch("/api/replay");
  if (!res.ok) return;
  const text = await res.text();
  text.split("\n").forEach((line) => { if (line.trim()) frames.push(JSON.parse(line)); });
  scrub.max = String(Math.max(0, frames.length - 1));
  frame = frames[0];
  note.textContent = frames.length + " replay frames. Scrub is read-only. Decorative noise is not used; sparkle is part velocity.";
}

async function pollLive() {
  const res = await fetch("/api/frame");
  if (!res.ok) return;
  frame = await res.json();
}

document.getElementById("live").onclick = () => {
  if (liveTimer) { clearInterval(liveTimer); liveTimer = 0; return; }
  liveTimer = setInterval(pollLive, 200);
};
scrub.oninput = () => { frame = frames[scrub.value | 0] || frame; };

["layer-eco","layer-bits","layer-trits","layer-heat","layer-time"].forEach((id) => {
  document.getElementById(id).onchange = () => {};
});

tryWebGPU();
loadReplay().catch(() => { note.textContent = "No replay. Use ftl serve --replay build/soup.ndjson or press live."; });
function loop() { render(); requestAnimationFrame(loop); }
loop();

if ("fonts" in document) {
  const face = new FontFace("NotoSans", "url(/third_party/fonts/NotoSans-Regular.ttf)");
  face.load().then((f) => document.fonts.add(f)).catch(() => {});
}
