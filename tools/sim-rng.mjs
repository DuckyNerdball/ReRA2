// With no explicit seed (seed+4 == 0), GetTickCount supplies the seed at
// RA2 5158de / Yuri 52fdee. This observer never writes either field.
// Pinned guest addresses, not Wasm offsets. The seed is used to initialize
// a 253-word block copied to Scenario+0x218 (RA2 515921, Yuri 52fe31).
// Each generator initializes indices 0,103 and 250 words (638790/65c6d0).
// Only the low byte at +0 is defined. Omit padding, pointers and the separate
// global RNG initialized from the same seed outside the scenario.
export function rngState(game,get) {
  if (game!=='ra2' && game!=='yuri') throw Error('unknown profile')
  const yr=game==='yuri'
  const scenario=get(yr?0xa8b230:0xa3d290)
  if (!scenario) return null
  const base=scenario+0x218
  return {
    seed:get(yr?0xa8ed94:0xa40d3c),
    disabled:get(base)&255,
    i1:get(base+4),
    i2:get(base+8),
    table:Array.from({length:250},(_,i)=>get(base+12+i*4))
  }
}
