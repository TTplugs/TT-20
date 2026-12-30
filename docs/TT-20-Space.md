# TT-20-Space · R1 para S2400

Doce resonadores por canal mantienen su afinación. Focus filtra su suma y permite ajustar el timbre sin alterar cada vuelta de la realimentación.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Space-resultados.txt)

## Prueba de escucha

1. Carga una caja seca y deja varios segundos entre golpes. Empieza con Amount a 0,15, PreDly a 10 ms, FocLo a 200 Hz, FocHi a 8000 Hz, Stereo apagado y Flux a cero. Compara Decay a 1, 2 y 8 segundos. Con los ajustes largos, deja que se extinga la cola antes del siguiente golpe.
2. Activa Stereo y sube Flux poco a poco. Escucha cómo se mueve la afinación de la cola y comprueba la suma mono. En material sostenido, algunas notas pueden reforzarse. Baja Amount si la resonancia domina la mezcla.
3. Alterna PreDly entre 0 y 100 ms. Espera a que se estabilice el mando antes de disparar la caja. La primera reflexión incluye el recorrido del resonador más corto además del retardo previo.
4. Ajusta FocLo y FocHi para colorear solo el retorno. Pon Amount a cero para comprobar el paso directo. Los ajustes antiguos con Decay alto pueden sonar mucho más largos.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Amount | Decay | PreDly | FocLo |
| 2 | FocHi | Stereo | Flux | |

Se conservan los siete controles, la URI y los gráficos de reverberación y filtros. Queda pendiente comprobar el panel físico.

## Modelo

Los doce resonadores cromáticos por canal mantienen sus frecuencias nominales entre 220 y 415,305 Hz. Cada tramo de N muestras atenúa por un factor de 10 elevado a −3N/(Fs × Decay). La parte fraccionaria utiliza un filtro paso todo con matriz ortogonal y atenuación de su estado por muestra. Flux mueve ese retardo sin saltar entre índices enteros. Una curva suave contiene la realimentación si su amplitud supera la unidad. La salida activa se limita a ±1.

Focus filtra una vez la suma de los resonadores. Antes se aplicaba en cada vuelta y la realimentación tenía un máximo de 0,985. En R1 el tiempo de caída depende principalmente de Decay. El timbre de las colas cambia. La opción de red ortogonal se probó a 48 kHz y 2 segundos. Dio una estimación de 1,998 s frente a 1,978 s con los peines independientes. Se eligieron estos últimos para conservar las resonancias individuales.

## Pruebas en QEMU

Dos compilaciones idénticas para ARM64. Los valores de la tabla son estimaciones del tiempo de caída de 60 dB ante un impulso de amplitud 0,5 con Focus de 200 a 8000 Hz. Se comparó la energía del canal izquierdo entre 50 y 250 ms con la de 750 a 950 ms. La extrapolación depende de la ventana y de la banda.

| Frecuencia | Stereo y Flux | Decay 1 s | Decay 2 s | Decay 8 s |
|---|---|---|---|---|
| 44,1 kHz | Apagados | 0,99 s | 1,97 s | 7,65 s |
| 44,1 kHz | Activados con Flux a 1 | 1,00 s | 1,99 s | 7,81 s |
| 48 kHz | Apagados | 0,99 s | 1,98 s | 7,81 s |
| 48 kHz | Activados con Flux a 1 | 1,00 s | 2,00 s | 7,97 s |

Con Decay a 8 s se procesaron nueve segundos completos. La energía de los últimos 200 ms quedó al menos 65 dB por debajo de la ventana inicial. También se verificaron los canales por separado con Decay a 0,05 s y el paso directo con Amount a cero. A 96 kHz, pasar PreDly de 0 a 100 ms añadió 9600 muestras en R1 y 8191 en el original.

En [el registro de medidas](TT-20-Space-resultados.txt), v0 es el original, v1 R1 y v2 la red ortogonal. Las columnas low y high separan la señal con un paso bajo de primer orden de coeficiente 0,10 y su residuo. Se comprobaron en una copia instrumentada la alineación a 64 bytes, el cambio de capacidad del retardo previo, la liberación y el reintento tras cada fallo de reserva. Queda pendiente comprobar la escucha y el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
