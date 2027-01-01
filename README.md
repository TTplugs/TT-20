# TT-20 · LV2 for S2400

Seven independent stereo effects. The Makefile selects each processor with `TT20_PLUGIN` and builds one folder per effect.

## S2400 CPU1

**[Download TT-20 for ARM64](https://github.com/TTplugs/TT-20/releases/download/s2400-cpu1/TT-20-S2400-CPU1-ARM64.zip)**

Noise, Wobble, Distort, Digital, Space, Magnetic and Flux now read control targets once per block. Smoothing still runs sample by sample while values are moving.

The ARM64 builds matched the previous release bit for bit in the audio tests at 44.1 and 48 kHz under QEMU. Actual CPU savings depend on the project and have not been measured on the S2400 DSP card.

## Changes in R1

| Plugin and listening guide | Main change |
| --- | --- |
| [TT-20-Noise](docs/TT-20-Noise.md) | At zero Level the input passes through unchanged. Follow raises the noise with the input level, while Duck lowers it on loud hits. |
| [TT-20-Wobble](docs/TT-20-Wobble.md) | The delay stays centred as modulation depth changes. Set Depth or Mix to zero for the dry signal. |
| [TT-20-Distort](docs/TT-20-Distort.md) | Apply one of six distortion curves to a selected frequency band. R1 reduces aliasing and passes the input unchanged at zero Amount. |
| [TT-20-Digital](docs/TT-20-Digital.md) | The sampling clock preserves phase when the rate changes. The quantiser produces two levels at one bit, four at two bits and eight at three bits. |
| [TT-20-Space](docs/TT-20-Space.md) | Twelve tuned resonators per channel create a stereo reverb. Focus filters their sum outside the feedback loops. |
| [TT-20-Magnetic](docs/TT-20-Magnetic.md) | Amount blends the dropouts as well as the tape wear. Smoothing on Amount and Drops reduces sudden level changes. |
| [TT-200-Flux](docs/TT-200-Flux.md) | Master sets the final blend. Width moves from mono through normal stereo at 1 to the difference between channels. |

## Build and install

On ARM64 Linux, install GNU Make, GCC, G++, pkg-config and the LV2 development headers. Run the following command from a clean checkout.

```sh
make -j1 all
```

The `.lv2` folders are in the project root. Copy each complete plugin folder to the card’s plugin directory, including the `.so` library, `manifest.ttl` and the other `.ttl` file. Move previous versions outside the scan path to avoid duplicate URIs. Rescan the plugins and start at low volume.

## Verification

The R1 ARM64 builds were tested under QEMU at 44.1 and 48 kHz. See the listening guides for settings and measurements. The panel, sound and CPU load still need checking on a physical S2400.

[Previous README](https://github.com/TTplugs/TT-20/blob/b517ad2d2bb951343ddc2657b799cd773f705618/README.md)
