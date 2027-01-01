# TT-20-Digital · R1 for S2400

The sample clock preserves phase through rate changes. The quantiser gives two levels at one bit, four at two bits and eight at three bits.

[Build and installation](../README.md) · [Measurements R1](TT-20-Digital-resultados.txt)

## Listening test

1. Zero Flux and Smooth, set Mix to 1 and turn Cut on. Open Focus to 20–20000 Hz. With RtBits at 1 try the table settings on a sustained sound, then percussion with a quiet tail.

| Amount | Resolution | Quantiser levels |
|---|---|---|
| 0.70 | 8 bits | 256 |
| 0.91 | 3 bits | 8 |
| 0.96 | 2 bits | 4 |
| 1.00 | 1 bit | 2 |

2. With RtBits at zero and Amount at 1, raise Smooth from zero to one. Capture falls to 4 kHz and retains sampler aliasing.
3. Set FocLo to 1000 Hz and FocHi to 6000 Hz. Cut off adds the out-of-band signal back. Cut on isolates the processed band at Mix 1. Filter slopes are gradual.
4. Zero Amount or Mix and compare with bypass. Both pass dry audio even with Cut on. For large level changes, ease Mix down before reaching zero.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | RtBits | FocLo | FocHi |
| 2 | Cut | Smooth | Mix | Flux |

All eight controls and Focus graphs remain. The display needs S2400 verification.

## Model

As in Origen, the stereo clock accumulates frequency in double precision and preserves phase as controls change. RtBits divides Amount between rate and resolution reduction. Quantisation uses symmetric intervals with saturation at the extremes. One-bit codes are −0.5 and +0.5. After quantisation, a per-channel peak follower with 20 ms release attenuates signals below the first level. Quiet signals can therefore take intermediate values and silence stays at zero. Pure rate reduction skips amplitude quantisation.

Smooth moves from unfiltered audio to a one-pole reconstruction filter reaching −3 dB at 1200 Hz at maximum for both 44.1 and 48 kHz. Active output clips at ±1. The direct path bypasses the old limiter.

## Design and verification

Two Linux ARM64 builds were identical. In QEMU at 44.1 and 48 kHz with Cut on and Smooth zero, a bipolar ramp produced 2, 4 and 8 levels versus 3, 5 and 9 previously. A sine peaking at 0.0001, previously muted, peaked up to 0.000102 in R1. Checks covered initial silence and sample equality at zero Amount or Mix.

| Measurement | 44.1 kHz | 48 kHz |
|---|---|---|
| Captures in 100 ms at 4 kHz | 400 | 400 |
| Bass change with Cut on | −21.96 dB | −21.17 dB |
| Treble change at maximum Smooth | −11.31 dB | −11.99 dB |
| 8-bit residual without dither | −19.89 dBc | −19.91 dBc |
| 8-bit residual with triangular dither | −15.15 dBc | −14.85 dBc |

Focus covered 1–6 kHz with tones at Fs/512 and 50 × Fs/512. The 8-bit check measured energy outside the fundamental of a sine peaking at 0.03 at 13 × Fs/512. This includes noise and distortion. Omitting dither gave less residual energy here. Listening preferences were outside the comparison.

In the [measurement log](TT-20-Digital-resultados.txt) v0 is the previous version, v1 R1 and v2 the dither experiment. An instrumented copy passed allocation failure, retry and cleanup. Sound and CPU use need hardware checks.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
