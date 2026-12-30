# TT-20-Distort · R1 para S2400

La distorsión se aplica a la banda seleccionada. Amount a cero conserva la entrada y el nuevo procesamiento reduce el aliasing.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Distort-resultados.txt)

## Prueba de escucha

1. Reproduce una batería con graves y platos. Pon Amount a cero y Mix a 1. Compara los seis tipos con el efecto desactivado. Repite con Amount a 1 y Mix a cero.
2. Prueba Soft Clip con FocLo a 400 Hz y FocHi a 4000 Hz. Sube Amount de cero a 0,50 y luego a 1. Escucha el cuerpo de la caja y comprueba cuánto se conserva el grave. Los filtros tienen pendiente gradual.
3. Alterna Transformer y Fuzz con Mix a 0,50. Prueba también Asym Clip y Half Wave. Para oír el pliegue de Fold, utiliza una señal con nivel suficiente y sube Amount poco a poco. La respuesta de Fold es más moderada que antes.
4. Escucha los platos con Soft Clip y Fold y compara con la versión anterior igualando de oído el volumen. Comprueba también el consumo de CPU. La vuelta a cero es inmediata. Si hay mucha distorsión, baja Mix progresivamente para evitar saltos.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Type | Amount | FocLo | FocHi |
| 2 | Mix | Flux | | |

Se conservan los gráficos de saturación, paso alto y paso bajo. Los metadatos son idénticos a los originales. Queda pendiente comprobar la pantalla física.

## Modelo

R1 suma a la entrada la diferencia entre la banda procesada y la banda original, ponderada por Mix y Amount con la variación de Flux. Solo esa diferencia se procesa a doble frecuencia y pierde la componente continua. El retorno procesado lleva una muestra de retardo por el filtro de reducción de frecuencia. La señal seca sigue directa. Se elimina el limitador suave de la ruta común. Con la distorsión activa la suma se recorta a ±1 si supera ese margen.

Al cambiar Type se cruzan las curvas con una constante de 3 ms y se siguen actualizando las memorias de Transformer y Fuzz. En Fold se reduce el impulso de entrada y se filtra la diferencia a 6 kHz. La compensación de ganancia se ha ajustado por modelo en dos posiciones de Amount. Depende de la señal y no iguala la sonoridad de todos los presets.

## Comprobaciones

Dos compilaciones idénticas para ARM64. En QEMU se probaron los seis tipos a 44,1 y 48 kHz con Amount a 0, 0,50 y 1. Se comprobó también Mix a cero en cada caso. Con cualquiera de los dos controles a cero, la salida de R1 coincidió exactamente con la entrada en los casos probados.

Con Focus de 400 a 4000 Hz, se usó un seno de pico 0,25 en la frecuencia 43 × Fs / 2048 y en el otro canal se añadió un grave de pico 0,10 a 4 × Fs / 2048. La diferencia de nivel RMS del primer canal estuvo entre −0,175 y +0,194 dB. El pico espectral del grave se mantuvo entre 0,0991 y 0,1001. La media del primer canal tras estabilizarse quedó por debajo de 0,000001 en valor absoluto.

### Tercer armónico reflejado respecto a la portadora

| Curva | Frecuencia | Original | Variante por antiderivada | R1 |
|---|---|---|---|---|
| Soft Clip | 44,1 kHz | −10,0 dBc | −23,3 dBc | −23,8 dBc |
| Soft Clip | 48 kHz | −10,1 dBc | −23,5 dBc | −23,8 dBc |
| Fold | 44,1 kHz | −18,8 dBc | −13,2 dBc | −29,9 dBc |
| Fold | 48 kHz | −19,2 dBc | −13,5 dBc | −30,6 dBc |

Se usó un seno de pico 0,35 a 421 × Fs / 2048 con Amount y Mix a 1 y Focus de 20 a 20000 Hz. Se mide un producto concreto, no el aliasing total. La variante por antiderivada sustituye el tratamiento de la diferencia en esas dos curvas. La medición incluye las diferencias de filtrado.

En [el registro de medidas](TT-20-Distort-resultados.txt), v0 es el original, v1 R1 y v2 la alternativa. En CASE, k indica el tipo de 0 a 5 y a indica la posición de Amount de 0 a 2. El campo im mide el producto de intermodulación en 82 × Fs / 2048. Una copia instrumentada superó la prueba de fallo de reserva, reintento y liberación. Queda pendiente la escucha y el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
