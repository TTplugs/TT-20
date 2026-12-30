# TT-20 · LV2 para S2400

Siete efectos estéreo independientes. El Makefile selecciona cada procesador mediante `TT20_PLUGIN` y genera una carpeta por efecto.

## Cambios de R1

| Plugin y guía de escucha | Cambio principal |
| --- | --- |
| [TT-20-Noise](docs/TT-20-Noise.md) | Level a cero deja pasar la entrada intacta. Follow y Duck controlan cómo responde el ruido a la dinámica de la señal. |
| [TT-20-Wobble](docs/TT-20-Wobble.md) | La modulación mantiene centrado el retardo al cambiar de profundidad. Depth o Mix a cero dejan pasar la señal seca. |
| [TT-20-Distort](docs/TT-20-Distort.md) | La distorsión se aplica a la banda seleccionada. Amount a cero conserva la entrada y el nuevo procesamiento reduce el aliasing. |
| [TT-20-Digital](docs/TT-20-Digital.md) | El reloj de muestreo conserva la fase al cambiar de tasa y el cuantizador ofrece dos niveles a un bit, cuatro a dos y ocho a tres. |
| [TT-20-Space](docs/TT-20-Space.md) | Doce resonadores por canal mantienen su afinación. Focus filtra su suma y permite ajustar el timbre sin alterar cada vuelta de la realimentación. |
| [TT-20-Magnetic](docs/TT-20-Magnetic.md) | Amount mezcla también las caídas de señal. Las transiciones de Amount y Drops se suavizan para reducir los saltos de nivel. |
| [TT-200-Flux](docs/TT-200-Flux.md) | Master controla la mezcla final. Width recorre desde mono hasta la diferencia entre canales, con estéreo normal en 1. |

## Compilación e instalación

En Linux ARM64 con GNU Make, GCC, G++, pkg-config y las cabeceras de desarrollo LV2, ejecuta desde una copia limpia del repositorio

```sh
make -j1 all
```

Las carpetas `.lv2` se encuentran en la raíz del proyecto. Copia al directorio de plugins de la tarjeta la carpeta de cada plugin que quieras probar con su biblioteca `.so`, `manifest.ttl` y el otro archivo `.ttl`. Guarda la versión anterior fuera de la ruta de búsqueda para evitar duplicar la URI. Vuelve a escanear los plugins y empieza con el volumen bajo.

## Comprobaciones

Los binarios ARM64 de R1 se probaron en QEMU a 44,1 y 48 kHz. Las guías recogen los ajustes de escucha y las mediciones. Queda por comprobar el panel, el sonido y el consumo de CPU en la S2400 física.

[README de la versión anterior](https://github.com/TTplugs/TT-20/blob/b517ad2d2bb951343ddc2657b799cd773f705618/README.md)
