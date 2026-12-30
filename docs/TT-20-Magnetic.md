# TT-20-Magnetic · R1 para S2400

Amount mezcla también las caídas de señal. Las transiciones de Amount y Drops se suavizan para reducir los saltos de nivel.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Magnetic-resultados.txt)

## Prueba de escucha

1. Mantén un sonido continuo varios segundos con Drops a 1 y Amount a cero. Compáralo con el plugin desactivado. Después sube Amount poco a poco.
2. Prueba Amount a 0,50, WearFl a 0,25, FlutRt a 12 Hz, Drops a 0,50 y Flux a cero. Escucha cómo se atenúan los agudos y baja el nivel durante las pérdidas de contacto.
3. Lleva WearFl hacia 1 para dar más peso a la fluctuación de nivel y hacia cero para destacar el desgaste lento. Sube Flux para reducir la regularidad de la modulación.
4. Escucha una señal mono en ambos canales. Alterna Stereo y comprueba la suma mono. Vuelve a poner Amount a cero durante un corte.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | WearFl | FlutRt | Drops |
| 2 | Stereo | Flux | | |

## Modelo

Amount mezcla el efecto completo con la señal seca. Amount y Drops recorren la escala completa en unos 12 ms para evitar cambios bruscos. Al llegar Amount a cero, la entrada finita pasa sin limitador y el reloj interno continúa. Al reactivar el efecto se recupera el punto actual de la cinta simulada.

Drops controla la profundidad y la frecuencia media. A 1 la espera entre el final de una pérdida y el inicio de la siguiente varía de 0,25 a 0,75 s. A 0,50 varía de 0,50 a 1,50 s. A cero no hay pérdidas audibles. Se mantienen duraciones de 5 a 100 ms y se suavizan los bordes. El generador usa una semilla reproducible al activar el plugin.

La envolvente de contacto controla tanto la reducción de nivel como la mezcla de una señal filtrada a 1,8 kHz. Stereo añade variaciones laterales en el desgaste, el nivel de los cortes y el flutter sin separar los disparos. Cada canal procesa su propia señal. El flutter modula el nivel. Para modular la afinación está TT-20-Wobble.

## Pruebas

Dos compilaciones idénticas para ARM64. En QEMU a 44,1 y 48 kHz, con Amount a cero y Drops a 1, se mantuvo un tono de amplitud 0,20 durante dos segundos. La diferencia máxima de R1 respecto a la entrada fue cero. En la versión anterior a 48 kHz fue 0,1888. Se comprobó también que los agudos se atenúan durante una pérdida y que al bajar Amount se recupera la señal original tras la rampa.

A 48 kHz se aplicó una señal constante de 0,20 a ambos canales, con Amount, WearFl y Flux a 1. Se descartó el primer sexto de segundo. Los intervalos se midieron entre caídas de la salida izquierda por debajo del 75 % de su nivel nominal, con rearme por encima del 90 %. Se usaron 0,155 como referencia para R1 y 0,172 para el original. Estas muestras cortas describen una ejecución reproducible y no estiman la distribución a largo plazo.

| Versión | Duración | Stereo | Drops | Cortes | Intervalos | Correlación |
|---|---|---|---|---|---|---|
| Anterior | 3 s | Sí | 1 | 4 | 0,546–0,578 s | −0,031 |
| R1 | 4 s | No | 0,50 | 4 | 0,751–1,397 s | 1 |
| R1 | 4 s | No | 1 | 7 | 0,318–0,741 s | 1 |
| R1 | 4 s | Sí | 1 | 7 | 0,318–0,741 s | 0,982 |

En el ajuste extremo, un canal puede llegar a silenciarse brevemente. En [el registro de medidas](TT-20-Magnetic-resultados.txt), v0 es el original y v1 es R1. Se verificaron la liberación y el reintento tras fallo de reserva en una copia instrumentada. Quedan pendientes la escucha, el panel y el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
