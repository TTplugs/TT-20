# TT-20-Noise · R1 for S2400

At zero Level the input passes through unchanged. Follow and Duck shape how noise responds to input dynamics.

[Build and installation](../README.md) · [Measurements R1](TT-20-Noise-resultados.txt)

## Listening test

1. Play stereo audio and toggle bypass with Level at zero. Level should stay constant. Jumping straight to zero mutes noise without a ramp. Reduce high noise levels gradually to avoid a sudden change.
2. Try Type 6 (Hiss), Level 0.10, Tone centred and Flux and Follow at zero. Raise Duck from zero to one over drums. Noise should dip on hits and recover gradually.
3. Zero Duck and raise Follow. Noise should track the input and drop in gaps.
4. At low volume, try Noise before and after distortion. Putting it first distorts the noise too. Place Noise after EQ to keep it out of the EQ path.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Type | Level | Tone | Follow |
| 2 | Duck | Resvd | Flux | |

Resvd replaces Post. The long name Post Routing, index 9, symbol post_routing and saved values remain. This reserved control has no audible effect. The standalone module has no internal effects chain to reorder. S2400 insert order sets the mixing point.

## Changes

Zero Level passes finite input unchanged even when muted mid-playback. The generator keeps running. With noise active the dry path no longer has permanent saturation. The sum clips at ±1, so leave headroom. Follow and Duck read the larger absolute channel value before mixing. Duck uses 2 ms attack and 90 ms recovery constants. At maximum it can lower noise gain to 15%.

## Verification

Two ARM64 builds were identical with GLIBC 2.17 and 2.27. In QEMU at 44.1 and 48 kHz, maximum stereo ramp error at zero Level fell from 0.160845 to zero. In-place pass-through also worked. All nine textures gave identical output when toggling the reserved port with the same seed.

With a 5 ms right-channel pulse and maximum Duck, left noise gain at 25 ms was 15% versus about 96% previously. R1 recovered to about 95% by 310 ms. The order check used a reference tanh distortion and identical seeds. RMS difference between orders was 0.208 at 48 kHz and 0.216 at 44.1 kHz.

The [measurement log](TT-20-Noise-resultados.txt) uses v0 for the original and v1 for R1. Checks covered Follow and, on an instrumented copy, cleanup and retry after allocation failure. Sound, panel layout and CPU use still need checking on the S2400.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
