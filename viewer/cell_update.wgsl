// Integer per-cell step. Must match fsa_cell_shader in src/visual.c.
// Lab mode is bit-exact because every op is an i32 arithmetic shift, not a float.
struct Cell {
  x: i32,
  y: i32,
  vx: i32,
  vy: i32,
}
@group(0) @binding(0) var<storage, read_write> cells: array<Cell>;

@compute @workgroup_size(64)
fn main(@builtin(global_invocation_id) id: vec3<u32>) {
  let i = id.x;
  if (i >= arrayLength(&cells)) { return; }
  var c = cells[i];
  let nvx = c.vx - (c.x >> 4);
  let nvy = c.vy - (c.y >> 4);
  c.x = c.x + (nvx >> 2);
  c.y = c.y + (nvy >> 2);
  c.vx = nvx;
  c.vy = nvy;
  cells[i] = c;
}
