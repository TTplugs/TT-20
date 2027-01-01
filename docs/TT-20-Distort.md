# TT-20-Distort · R1 for S2400

Distortion targets the selected band. Zero Amount preserves the input. R1 reduces aliasing.

[Build and installation](../README.md) · [Measurements R1](TT-20-Distort-resultados.txt)

## Listening test

1. Play drums with bass and cymbals. Set Amount to zero and Mix to 1. Compare all six types against bypass. Repeat with Amount 1 and Mix zero.
2. Try Soft Clip with FocLo at 400 Hz and FocHi at 4000 Hz. Raise Amount from zero to 0.50 and 1. Listen to the snare body and remaining bass. Filter slopes are gradual.
3. Alternate Transformer and Fuzz at Mix 0.50. Try Asym Clip and Half Wave. Feed Fold a strong signal and raise Amount gradually to hear the folding. Fold is milder than before.
4. Compare cymbals through Soft Clip and Fold against the previous version at matched listening levels. Check CPU use. Zero takes effect immediately. Lower Mix gradually under heavy distortion to avoid jumps.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Type | Amount | FocLo | FocHi |
| 2 | Mix | Flux | | |

Saturation, high-pass and low-pass graphs remain. Metadata is identical. The physical display still needs checking.

## Model

R1 adds the difference between processed and original bands to the input, weighted by Mix and Amount with Flux variation. Only the difference runs at double rate with DC removal. Downsampling delays the processed return by one sample. Dry audio stays direct. The shared soft limiter is gone. With distortion active the sum clips at ±1.

Type changes crossfade curves with a 3 ms time constant while Transformer and Fuzz states keep updating. Fold uses less input drive and filters the difference at 6 kHz. Gain compensation was tuned per model at two Amount settings. Loudness still depends on the signal and preset.

## Design and verification

Two Linux ARM64 builds were identical. QEMU covered all six types at 44.1 and 48 kHz with Amount at 0, 0.50 and 1, plus zero Mix in each case. With either control at zero R1 matched the input exactly in these checks.

With Focus at 400–4000 Hz, a sine peaked at 0.25 at 43 × Fs / 2048. The other channel added bass peaking at 0.10 at 4 × Fs / 2048. First-channel RMS change ranged from −0.175 to +0.194 dB. The bass spectral peak stayed between 0.0991 and 0.1001. Absolute first-channel mean settled below 0.000001.

### Aliased third harmonic relative to carrier

| Curve | Sample rate | Original | Antiderivative variant | R1 |
|---|---|---|---|---|
| Soft Clip | 44.1 kHz | −10.0 dBc | −23.3 dBc | −23.8 dBc |
| Soft Clip | 48 kHz | −10.1 dBc | −23.5 dBc | −23.8 dBc |
| Fold | 44.1 kHz | −18.8 dBc | −13.2 dBc | −29.9 dBc |
| Fold | 48 kHz | −19.2 dBc | −13.5 dBc | −30.6 dBc |

A sine peaked at 0.35 at 421 × Fs / 2048 with Amount and Mix at 1 and Focus at 20–20000 Hz. This isolates one product rather than total aliasing. The antiderivative variant replaces difference processing for these two curves. Results include filter differences.

In the [measurement log](TT-20-Distort-resultados.txt) v0 is the original, v1 R1 and v2 the alternative. CASE uses k for type 0–5 and a for Amount position 0–2. The im field measures intermodulation at 82 × Fs / 2048. An instrumented copy passed allocation failure, retry and cleanup. Sound and CPU use need S2400 checks.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
