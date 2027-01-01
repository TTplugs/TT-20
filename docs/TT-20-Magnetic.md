# TT-20-Magnetic · R1 for S2400

Amount now blends dropouts too. Smoothed Amount and Drops transitions reduce level jumps.

[Build and installation](../README.md) · [Measurements R1](TT-20-Magnetic-resultados.txt)

## Listening test

1. Hold a sound for several seconds with Drops at 1 and Amount at zero. Compare against bypass, then raise Amount gradually.
2. Try Amount 0.50, WearFl 0.25, FlutRt 12 Hz, Drops 0.50 and Flux zero. Listen for treble loss and level dips as tape contact weakens.
3. Move WearFl towards 1 for level flutter or zero for slow wear. Raise Flux for less regular modulation.
4. Send identical mono audio to both channels. Toggle Stereo and check the mono sum. Return Amount to zero during a dropout.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | WearFl | FlutRt | Drops |
| 2 | Stereo | Flux | | |

## Model

Amount blends the whole effect with dry audio. Amount and Drops take about 12 ms to travel full scale. At zero Amount finite input passes without limiting and the clock keeps running. Re-engaging resumes at the current simulated tape position.

Drops controls depth and average frequency. At 1 the gap from the end of one dropout to the next onset ranges from 0.25 to 0.75 s. At 0.50 it ranges from 0.50 to 1.50 s. At zero no dropouts are audible. Durations remain 5–100 ms with smooth edges. Activation sets a repeatable random seed.

The contact envelope controls attenuation and the blend of a 1.8 kHz filtered signal. Stereo varies wear, dropout level and flutter between channels while keeping triggers together. Each channel processes its own input. Flutter modulates level. Use TT-20-Wobble for pitch modulation.

## Design and verification

Two Linux ARM64 builds were identical. In QEMU at 44.1 and 48 kHz, a tone at amplitude 0.20 ran for two seconds with Amount zero and Drops 1. Maximum input error was zero in R1 versus 0.1888 previously at 48 kHz. Checks confirmed treble loss during dropouts and dry signal recovery after the Amount ramp.

At 48 kHz both inputs received a constant 0.20 with Amount, WearFl and Flux at 1. After discarding the first sixth of a second, intervals were measured between left output dips below 75% of nominal, rearming above 90%. Reference levels were 0.155 for R1 and 0.172 previously. These short repeatable runs cannot establish long-term distribution.

| Version | Duration | Stereo | Drops | Dropouts | Intervals | Correlation |
|---|---|---|---|---|---|---|
| Previous | 3 s | Yes | 1 | 4 | 0.546–0.578 s | −0.031 |
| R1 | 4 s | No | 0.50 | 4 | 0.751–1.397 s | 1 |
| R1 | 4 s | No | 1 | 7 | 0.318–0.741 s | 1 |
| R1 | 4 s | Yes | 1 | 7 | 0.318–0.741 s | 0.982 |

Extreme settings may briefly mute one channel. In the [measurement log](TT-20-Magnetic-resultados.txt) v0 is the original and v1 R1. An instrumented copy covered cleanup and retry after allocation failure. Sound, panel layout and CPU use still need checking on the S2400.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
