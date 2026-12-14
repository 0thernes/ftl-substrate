// Gray-Scott-like reaction-diffusion on a float texture, stored as rgba32float.
// Feed and kill come from the creature's stored C and emit (state), not from a new RNG.
struct RdParam { feed: f32, kill: f32, }
@group(0) @binding(0) var src: texture_2d<f32>;
@group(0) @binding(1) var dst: texture_storage_2d<rgba32float, write>;
@group(0) @binding(2) var<uniform> rd: RdParam;

@compute @workgroup_size(8, 8)
fn main(@builtin(global_invocation_id) id: vec3<u32>) {
  let dim = textureDimensions(src);
  if (id.x >= dim.x || id.y >= dim.y) { return; }
  let p = vec2<i32>(id.xy);
  let c = textureLoad(src, p, 0);
  var lap = vec4<f32>(0.0);
  lap = lap + textureLoad(src, p + vec2<i32>(1, 0), 0);
  lap = lap + textureLoad(src, p + vec2<i32>(-1, 0), 0);
  lap = lap + textureLoad(src, p + vec2<i32>(0, 1), 0);
  lap = lap + textureLoad(src, p + vec2<i32>(0, -1), 0);
  lap = lap - 4.0 * c;
  let f = rd.feed;
  let k = rd.kill;
  let du = 0.16;
  let dv = 0.08;
  let uvv = c.r * c.g * c.g;
  let u = c.r + du * lap.r - uvv + f * (1.0 - c.r);
  let v = c.g + dv * lap.g + uvv - (f + k) * c.g;
  textureStore(dst, p, vec4<f32>(clamp(u, 0.0, 1.0), clamp(v, 0.0, 1.0), c.b, 1.0));
}
