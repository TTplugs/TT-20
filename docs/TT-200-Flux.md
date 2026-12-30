# TT-200-Flux · R1 para S2400

Master controla la mezcla final. Width recorre desde mono hasta la diferencia entre canales, con estéreo normal en 1.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-200-Flux-resultados.txt)

## Prueba de escucha

1. Coloca el plugin al final de la cadena. Pon Master a cero y mueve Width, Tone y los filtros. Comprueba el paso directo. Los cambios de Master se suavizan durante un máximo aproximado de 12 ms.
2. Usa una mezcla estéreo con bombo y bajo centrados. Deja Input y Output a 0 dB, EQOn apagado y Master a 1. Compara Width a 0, 1 y 2. A 2 se oye solo la diferencia entre canales. Una entrada mono desaparece y la salida se cancela al sumarla a mono. Vuelve a 1 para escuchar el estéreo original.
3. Deja Width a 2 y baja Master a 0,50. La amplitud del centro debe quedar a la mitad y la de los laterales debe mantenerse. Vuelve a Width 1.
4. Activa EQOn y prueba HPHard con Tone a cero. Alterna ToneMd. El sonido debe permanecer igual. Sube Tone ligeramente para comparar el balance grave/agudo y el realce de medios.
5. Con EQOn apagado y Width a 1, prueba Input a +9 dB, Output a −3 dB y Master a 0,50. Deja al menos 6 dB de margen. La ganancia resultante es +3 dB.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Master | Input | EQOn | HPFreq |
| 2 | HPHard | LPFreq | LPHard | Tone |
| 3 | ToneMd | Output | Width | |

Master sustituye a Magn como nombre corto. Se mantienen el nombre largo Magnitude, el símbolo magnitude, el índice 4 y los demás puertos. Los metadatos de Width añaden las referencias Mono, Stereo y Side. El soporte de estas etiquetas en la pantalla queda pendiente de comprobar.

## Funcionamiento

Master actúa únicamente en esta instancia. No modifica los otros seis módulos. Escala Input y Output en dB, mezcla la señal ecualizada con la de entrada y lleva la anchura desde 1 hacia la posición elegida. Con EQOn desactivado se excluyen los filtros y Tone. Los filtros siguen actualizándose durante la conmutación. Se ha separado la memoria del segundo paso alto de la del filtro de medios.

R1 elimina la saturación suave que coloreaba la salida incluso en ajustes neutros. La salida activa se recorta a ±1 si se supera el margen. Revisa las ganancias de sesiones anteriores. Con Master a cero, los dos canales finitos pasan sin cambios.

## Pruebas

Dos compilaciones idénticas para ARM64. En QEMU se probaron 27 combinaciones por frecuencia a 44,1 y 48 kHz con EQOn apagado y ganancias a cero. Se usaron señales mono, laterales puras y estéreo, tres posiciones de Master y tres de Width. La tabla muestra factores de amplitud del centro y los laterales. El error máximo de muestra respecto a la matriz prevista fue inferior a 0,00000001.

| Master | Width 0 | Width 1 | Width 2 |
|---|---|---|---|
| 0 | 1 / 1 | 1 / 1 | 1 / 1 |
| 0,50 | 1 / 0,50 | 1 / 1 | 0,50 / 1 |
| 1 | 1 / 0 | 1 / 1 | 0 / 1 |

La prueba adicional de paso directo con EQ activa, filtros pronunciados, ganancias a +18 dB y Width a 2 dio una diferencia máxima de cero con Master a cero. Se comprobó también el retorno a cero, la ganancia en dB, la separación de estados de ToneMd y HPHard y el comportamiento con las ocho combinaciones de modos y pendientes. Una copia instrumentada superó la prueba de fallo de reserva, reintento y liberación.

En [el registro de medidas](TT-200-Flux-resultados.txt), v0 es el original y v1 R1. Falta escuchar la salida, verificar el panel y comprobar el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
