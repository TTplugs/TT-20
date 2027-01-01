# TT-20-Space · R1 for S2400

Twelve tuned resonators per channel feed a shared Focus filter. Adjust the return colour without filtering each feedback pass.

[Build and installation](../README.md) · [Measurements R1](TT-20-Space-resultados.txt)

## Listening test

1. Play a dry snare with several seconds between hits. Start with Amount 0.15, PreDly 10 ms, FocLo 200 Hz, FocHi 8000 Hz, Stereo off and Flux zero. Compare Decay at 1, 2 and 8 seconds. Let long tails fade between hits.
2. Enable Stereo and raise Flux gradually. Listen for pitch movement in the tail and check the mono sum. Sustained notes can build up. Lower Amount if resonance dominates.
3. Alternate PreDly between 0 and 100 ms. Let it settle before each hit. The first reflection includes the shortest resonator path as well as pre-delay.
4. Shape only the return with FocLo and FocHi. Zero Amount to check dry pass-through. Older high-Decay patches can sound much longer.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | Decay | PreDly | FocLo |
| 2 | FocHi | Stereo | Flux | |

The seven controls, URI, reverb graph and filter graphs remain. The physical panel needs checking.

## Model

Twelve chromatic resonators per channel retain nominal frequencies of 220–415.305 Hz. Each N-sample section attenuates by `10^(-3N/(Fs × Decay))`. Fractional delay uses an all-pass filter with an orthogonal matrix and per-sample state attenuation. Flux moves this delay without integer index jumps. A soft curve contains feedback above unity. Active output is limited to ±1.

Focus now filters the sum once. Previously it filtered every pass and feedback topped out at 0.985. Decay now mainly determines tail length and the colour changes. At 48 kHz and a 2 s setting, an orthogonal network gave an estimated 1.998 s versus 1.978 s for independent combs. The combs retained individual resonances.

## QEMU measurements

Two ARM64 builds were identical. Estimated 60 dB decay times use an impulse of amplitude 0.5 with Focus at 200–8000 Hz. Left energy at 50–250 ms was compared with 750–950 ms. Extrapolation depends on window and band.

| Sample rate | Stereo and Flux | Decay 1 s | Decay 2 s | Decay 8 s |
|---|---|---|---|---|
| 44.1 kHz | Off | 0.99 s | 1.97 s | 7.65 s |
| 44.1 kHz | On with Flux at 1 | 1.00 s | 1.99 s | 7.81 s |
| 48 kHz | Off | 0.99 s | 1.98 s | 7.81 s |
| 48 kHz | On with Flux at 1 | 1.00 s | 2.00 s | 7.97 s |

At 8 s Decay the run lasted nine seconds. Energy in the last 200 ms was at least 65 dB below the initial window. Checks covered individual channels at 0.05 s Decay and direct audio at zero Amount. At 96 kHz moving PreDly from 0 to 100 ms added 9600 samples in R1 and 8191 previously.

In the [measurement log](TT-20-Space-resultados.txt) v0 is the original, v1 R1 and v2 the orthogonal network. Columns low and high use a first-order low-pass with coefficient 0.10 and its residual. An instrumented copy checked 64-byte alignment, pre-delay capacity changes, cleanup and retry after each allocation failure. Sound and CPU use await S2400 checks.

Base revision [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
