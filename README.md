> **WIP:** TT-20 is a seven-plugin LV2 effect set inspired by the RC-20 module layout, optimized for native aarch64/S2400-style builds.

# TT-20

This repository contains seven independent LV2 stereo effect plugins:

- `TT-20-Noise.lv2`
- `TT-20-Wobble.lv2`
- `TT-20-Distort.lv2`
- `TT-20-Digital.lv2`
- `TT-20-Space.lv2`
- `TT-20-Magnetic.lv2`
- `TT-200-Flux.lv2`

Each plugin has stereo audio input, stereo audio output, no GUI, no MIDI, and its own URI, `.so`, manifest, and TTL metadata.

## Build on Ubuntu ARM64

```bash
cd /home/asier/TT-20
make clean
make
make check
```

## Expected ABI Checks

```bash
file TT-20-Noise.lv2/TT-20-Noise.so
readelf -d TT-20-Noise.lv2/TT-20-Noise.so | grep NEEDED
strings -a TT-20-Noise.lv2/TT-20-Noise.so | grep -E 'GLIBC_|GLIBCXX_|GCC_' | sort -V | uniq
nm -D TT-20-Noise.lv2/TT-20-Noise.so | grep lv2_descriptor
```

Run the same commands for the other bundles.

## Copy to S2400/Unraid

```bash
ssh root@[IP] 'rm -rf "/mnt/user/Musica/Desarrollo LV2/TT-20-Noise.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-20-Wobble.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-20-Distort.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-20-Digital.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-20-Space.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-20-Magnetic.lv2" "/mnt/user/Musica/Desarrollo LV2/TT-200-Flux.lv2"'
scp -r TT-20-Noise.lv2 TT-20-Wobble.lv2 TT-20-Distort.lv2 TT-20-Digital.lv2 TT-20-Space.lv2 TT-20-Magnetic.lv2 TT-200-Flux.lv2 root@[IP]:'/mnt/user/Musica/Desarrollo LV2/'
```

## Port Layout

All plugins use:

- `0` `in_l`
- `1` `in_r`
- `2` `out_l`
- `3` `out_r`
- `4+` module controls, in the same order as the included DSP guide files

## Notes

- Parameters are smoothed in DSP and user floats are internally quantized to `0.01`.
- Integer/toggled controls are declared in TTL and rounded internally.
- Output is soft-limited and hard-clamped.
- Build flags avoid exceptions, RTTI, stack protector, and heavy external dependencies.

