# TT-20-Wobble · R1 for S2400

Depth changes keep the delay centred. Zero Depth or Mix passes the dry signal through.

[Build and installation](../README.md) · [Measurements R1](TT-20-Wobble-resultados.txt)

## Listening test

1. Hold a note or chord. With Depth at zero, try Mix at 0, 0.50 and 1. Check that the attack stays intact. Repeat with Mix at zero while varying Depth.
2. Set WowFl to 0.25, WowRt to 0.80 Hz, FlutRt to 10 Hz, Depth to 0.20, Mix to 1 and Flux to zero. Listen for pitch movement. Raise WowFl to emphasise faster fluctuations.
3. Enable Stereo and compare stereo and mono playback. Raise Depth to 0.55 and compare. The centre delay stays fixed.
4. At Mix 0.50 the undelayed dry signal can add chorus colour. Mix 1 isolates the modulated transport. Engagement fades in over 12 ms once history fills. Zero takes effect immediately, so lower Mix gradually to avoid a jump.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | WowFl | WowRt | FlutRt | Depth |
| 2 | Stereo | Mix | Flux | |

The seven controls and modulation graph linked to WowRt and Depth remain. Metadata was checked. The display needs hardware verification.

## Model

Active centre delay is 3 ms plus three samples for interpolation. Maximum excursions are 3 ms for wow and 0.30 ms for flutter. These are smaller than before. Saved sessions may need Depth adjustment. Port order and URI remain unchanged.

Both channels share rates and random components. Stereo gradually introduces phase offsets of 3 degrees for wow and 18 degrees for the flutter fundamental. Lagrange interpolation uses six samples. Both delay lines are allocated at instantiation with 512 samples per channel at 44.1 and 48 kHz and 64-byte alignment. No allocation occurs during audio processing.

## Design and verification

Two Linux ARM64 builds were identical. In QEMU, stereo impulses matched exactly with Depth zero at Mix 0, 0.50 and 1 and with Depth 1 at Mix zero. Checks included returning to zero Depth during modulation. At 48 kHz with Mix 1 and Depth zero the impulse peak moved from sample 24 to 0. Maximum error for a 1 kHz sine at amplitude 0.10 fell from 0.211585 to zero.

Measurements used mono 1 kHz input, default rates and a Depth change from 0.20 to 0.55.

| Sample rate | L/R correlation with Stereo | Estimated maximum deviation (cents) | 12 kHz level, cubic | 12 kHz level, six points |
|---|---|---|---|---|
| 44.1 kHz | 0.994 | 55.06 | −0.738 dB | −0.429 dB |
| 48 kHz | 0.993 | 48.40 | −0.477 dB | −0.253 dB |

Deviation estimates used left rising zero crossings from the Depth change. The 12 kHz comparison used identical movement and RMS relative to input. In the [measurement log](TT-20-Wobble-resultados.txt) v0 is the original, v1 R1 and v2 cubic interpolation. MOD test0 and test1 compare Stereo off and on. test2 uses 12 kHz.

An instrumented build checked alignment, capacity change from 256 to 512 samples, each allocation failure, cleanup and retry. Sound and CPU use need S2400 checks.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
