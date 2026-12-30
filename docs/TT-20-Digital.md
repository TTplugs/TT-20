# TT-20-Digital · R1 para S2400

El reloj de muestreo conserva la fase al cambiar de tasa y el cuantizador ofrece dos niveles a un bit, cuatro a dos y ocho a tres.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Digital-resultados.txt)

## Prueba de escucha

1. Pon Flux y Smooth a cero, Mix a 1 y Cut activado. Abre Focus de 20 a 20000 Hz. Con RtBits a 1 prueba los valores de la tabla. Usa una señal sostenida y luego una percusión con una cola suave.

| Amount | Resolución | Niveles del cuantizador |
|---|---|---|
| 0,70 | 8 bits | 256 |
| 0,91 | 3 bits | 8 |
| 0,96 | 2 bits | 4 |
| 1,00 | 1 bit | 2 |

2. Con RtBits a cero y Amount a 1 escucha cómo cambia la textura al subir Smooth de cero a uno. La captura se reduce a 4 kHz y conserva el aliasing del muestreador.
3. Prueba FocLo a 1000 Hz y FocHi a 6000 Hz. Con Cut apagado se vuelve a sumar la parte exterior a la banda. Con Cut encendido se oye la banda procesada cuando Mix está a 1. Los filtros tienen pendiente gradual.
4. Pon Amount o Mix a cero y compara con el plugin desactivado. Ambos mandos dan paso directo incluso con Cut activado. Si la diferencia de nivel es grande, baja Mix poco a poco antes de llegar al cero.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | RtBits | FocLo | FocHi |
| 2 | Cut | Smooth | Mix | Flux |

Se conservan los ocho controles y los gráficos de Focus. Falta comprobar la pantalla en la S2400.

## Modelo

El reloj estéreo acumula frecuencia en doble precisión y mantiene la fase al cambiar los controles, igual que en Origen. RtBits reparte Amount entre la reducción temporal y la de resolución. El cuantizador usa intervalos simétricos con saturación en los extremos. A un bit, los dos códigos son −0,5 y +0,5. Después del cuantizador, un seguidor de pico por canal con relajación de 20 ms reduce la salida cuando la señal cae por debajo del primer nivel. Así, la salida de una señal débil puede tomar valores intermedios y el silencio se mantiene a cero. La ruta de reducción temporal pura omite la cuantización de amplitud.

Smooth pasa de señal sin filtrar a un filtro de reconstrucción de un polo con el punto de −3 dB a 1200 Hz al máximo para 44,1 y 48 kHz. Con procesamiento activo, se recorta la salida a ±1 si la suma excede ese margen. La ruta directa evita el limitador anterior.

## Comprobaciones

Dos compilaciones idénticas para ARM64. Se ejecutaron en QEMU a 44,1 y 48 kHz. Con Cut activado y Smooth a cero, una rampa bipolar dio 2, 4 y 8 niveles en R1 frente a 3, 5 y 9 en la referencia anterior. Un seno de pico 0,0001 que el original silenciaba produjo picos de hasta 0,000102 en R1. Se comprobó el silencio inicial y la igualdad muestra por muestra con Amount o Mix a cero.

| Medición | 44,1 kHz | 48 kHz |
|---|---|---|
| Capturas en 100 ms a 4 kHz | 400 | 400 |
| Cambio del grave al activar Cut | −21,96 dB | −21,17 dB |
| Cambio del agudo al subir Smooth al máximo | −11,31 dB | −11,99 dB |
| Residuo a 8 bits sin dither | −19,89 dBc | −19,91 dBc |
| Residuo a 8 bits con dither triangular | −15,15 dBc | −14,85 dBc |

Focus se ajustó entre 1 y 6 kHz, con tonos de Fs/512 y 50 × Fs/512. A 8 bits se midió la energía fuera de la fundamental de un seno de pico 0,03 a 13 × Fs/512. La medida incluye ruido y distorsión. Se eligió la variante sin dither por su menor residuo en esta prueba. La comparación no evalúa preferencias de escucha.

En [el registro de medidas](TT-20-Digital-resultados.txt), v0 es el anterior, v1 R1 y v2 la prueba de dither. Una copia instrumentada superó las pruebas de fallo de reserva, reintento y liberación. Falta evaluar escucha y consumo de CPU en la máquina real.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
