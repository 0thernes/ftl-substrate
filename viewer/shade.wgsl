// Fullscreen shade. Reads creature records and a reaction-diffusion field.
// Channels are the functions in docs/VISUAL_PROVENANCE.md. No unbound RNG.
struct Creature {
  x: f32, y: f32, atp: f32, age: f32,
  lineage: f32, verbs: f32, emit: f32, style: f32,
  L: f32, C: f32, H: f32, glyph: f32,
}
@group(0) @binding(0) var<storage, read> creatures: array<Creature>;
@group(0) @binding(1) var field: texture_2d<f32>;
@group(0) @binding(2) var samp: sampler;
struct VsOut { @builtin(position) pos: vec4<f32>, @location(0) uv: vec2<f32> }
@vertex
fn vs(@builtin(vertex_index) v: u32) -> VsOut {
  var p = array<vec2<f32>, 3>(vec2<f32>(-1.0, -1.0), vec2<f32>(3.0, -1.0), vec2<f32>(-1.0, 3.0));
  var o: VsOut;
  o.pos = vec4<f32>(p[v], 0.0, 1.0);
  o.uv = o.pos.xy * 0.5 + vec2<f32>(0.5, 0.5);
  return o;
}
fn pal(i: i32) -> vec3<f32> {
  let k = i % 12;
  if (k == 0) { return vec3<f32>(1.0, 0.16, 0.16); }
  if (k == 1) { return vec3<f32>(1.0, 0.55, 0.08); }
  if (k == 2) { return vec3<f32>(1.0, 0.86, 0.12); }
  if (k == 3) { return vec3<f32>(0.63, 1.0, 0.16); }
  if (k == 4) { return vec3<f32>(0.08, 1.0, 0.47); }
  if (k == 5) { return vec3<f32>(0.08, 0.90, 1.0); }
  if (k == 6) { return vec3<f32>(0.16, 0.31, 1.0); }
  if (k == 7) { return vec3<f32>(0.55, 0.16, 1.0); }
  if (k == 8) { return vec3<f32>(1.0, 0.16, 0.78); }
  if (k == 9) { return vec3<f32>(1.0, 0.63, 0.71); }
  if (k == 10) { return vec3<f32>(0.78, 1.0, 0.82); }
  return vec3<f32>(1.0, 1.0, 1.0);
}
@fragment
fn fs(in: VsOut) -> @location(0) vec4<f32> {
  let uv = vec2<f32>(in.uv.x, 1.0 - in.uv.y);
  var col = textureSample(field, samp, uv).rgb * 0.35;
  let n = arrayLength(&creatures);
  for (var i: u32 = 0u; i < n; i = i + 1u) {
    let c = creatures[i];
    let d = uv - vec2<f32>(c.x, c.y);
    let r = length(d);
    let body = 0.045 + c.age * 0.001;
    let sdf = body - r;
    if (sdf > 0.0) {
      let e = clamp(c.atp / 255.0, 0.0, 1.0);
      let base = pal(i32(c.lineage)) * e;
      let glow = c.emit * 0.15;
      col = base + vec3<f32>(glow);
    } else if (sdf > -0.02) {
      col = col + pal(i32(c.lineage)) * (c.emit + c.atp / 255.0) * 0.4;
    }
  }
  return vec4<f32>(col, 1.0);
}
