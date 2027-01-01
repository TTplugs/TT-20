# TT-200-Flux · R1 for S2400

Master controls the final blend. Width moves from mono through normal stereo at 1 to the channel difference at 2.

[Build and installation](../README.md) · [Measurements R1](TT-200-Flux-resultados.txt)

## Listening test

1. Place the plugin last. Zero Master and vary Width, Tone and filters to check direct pass-through. Master changes take up to about 12 ms to settle.
2. Use a stereo mix with centred kick and bass. Set Input and Output to 0 dB, EQOn off and Master to 1. Compare Width at 0, 1 and 2. At 2 only the channel difference remains. Mono input disappears and summing the output to mono cancels it. Return to 1 for original stereo.
3. With Width at 2 lower Master to 0.50. Centre amplitude should halve while side amplitude stays constant. Return Width to 1.
4. Enable EQOn and try HPHard at zero Tone. Switching ToneMd should sound identical. Raise Tone slightly to compare bass/treble balance and mid boost.
5. With EQOn off and Width at 1, set Input to +9 dB, Output to −3 dB and Master to 0.50. Leave at least 6 dB headroom. Resulting gain is +3 dB.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Master | Input | EQOn | HPFreq |
| 2 | HPHard | LPFreq | LPHard | Tone |
| 3 | ToneMd | Output | Width | |

Master replaces Magn as the short name. The long name Magnitude, symbol magnitude, index 4 and remaining ports are unchanged. Width metadata adds Mono, Stereo and Side. Display support needs checking.

## Operation

Master affects this instance only. The other six modules are independent. It scales Input and Output in dB, blends EQ with input and moves width from 1 towards the selected value. Disabling EQOn excludes filters and Tone. Filters keep updating through switching. The second high-pass and mid filter now have separate state.

R1 removes soft saturation that coloured neutral settings. Active output clips at ±1. Recheck gain in older sessions. Zero Master passes both finite input channels unchanged.

## Design and verification

Two Linux ARM64 builds were identical. QEMU covered 27 combinations at each rate, 44.1 and 48 kHz, with EQOn off and zero gain. Mono, pure side and stereo signals used three Master and three Width positions. Entries show mid / side amplitude factors. Maximum sample error against the expected matrix was below 0.00000001.

| Master | Width 0 | Width 1 | Width 2 |
|---|---|---|---|
| 0 | 1 / 1 | 1 / 1 | 1 / 1 |
| 0.50 | 1 / 0.50 | 1 / 1 | 0.50 / 1 |
| 1 | 1 / 0 | 1 / 1 | 0 / 1 |

With EQ on, steep filters, gains at +18 dB and Width 2, maximum pass-through error was zero at zero Master. Checks covered returning to zero, dB gain, independent ToneMd and HPHard states and all eight mode and slope combinations. An instrumented build passed allocation failure, retry and cleanup.

In the [measurement log](TT-200-Flux-resultados.txt) v0 is the original and v1 R1. Sound, panel layout and CPU use still need checking on the S2400.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
