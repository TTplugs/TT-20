# TT-20-Wobble · R1 para S2400

La modulación mantiene centrado el retardo al cambiar de profundidad. Depth o Mix a cero dejan pasar la señal seca.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Wobble-resultados.txt)

## Prueba de escucha

1. Reproduce una nota sostenida o un acorde. Deja Depth a cero y mueve Mix entre 0, 0,50 y 1. Comprueba que se conserva el ataque. Repite con Mix a cero y mueve Depth.
2. Prueba WowFl a 0,25, WowRt a 0,80 Hz, FlutRt a 10 Hz, Depth a 0,20, Mix a 1 y Flux a cero. Escucha el movimiento de afinación. Sube WowFl para dar más peso a la fluctuación rápida.
3. Activa Stereo y escucha en estéreo y en mono. Sube Depth a 0,55 para comparar con la primera posición. Al moverlo, el centro del retardo se mantiene fijo.
4. Prueba Mix a 0,50. La parte seca queda sin retrasar y al mezclarse con el efecto puede producir coloración de chorus. Usa Mix a 1 si quieres escuchar solo el transporte modulado. Al activar el efecto hay una transición de 12 ms una vez lleno el historial. El retorno a cero es inmediato y puede producir un salto si se hace de golpe. Para suavizarlo, baja Mix gradualmente.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | WowFl | WowRt | FlutRt | Depth |
| 2 | Stereo | Mix | Flux | |

Se conservan los siete controles y el gráfico de modulación asociado a WowRt y Depth. El panel se ha revisado en los metadatos. Falta comprobar la pantalla en la máquina.

## Modelo

El retardo central con el efecto activo es de 3 ms más tres muestras de margen para la interpolación. La excursión máxima de diseño es de 3 ms para wow y 0,30 ms para flutter. Son valores más moderados que los del original. Puede ser necesario reajustar Depth en sesiones guardadas. Se conserva el orden de los puertos y la URI.

Ambos canales comparten las velocidades de wow y flutter. Stereo introduce progresivamente un desfase de 3 grados en el wow y de 18 grados en la fundamental del flutter, con los componentes aleatorios compartidos. El interpolador de Lagrange usa seis muestras. Las dos líneas de retardo se dimensionan al crear el plugin, con 512 muestras por canal a 44,1 y 48 kHz y alineación de 64 bytes. No hay reservas en el procesado de audio.

## Comprobaciones

Dos compilaciones idénticas para ARM64. En QEMU se comprobó la igualdad exacta del impulso estéreo con Depth a cero y Mix a 0, 0,50 y 1 y con Depth a 1 y Mix a cero. También se verificó la vuelta a Depth cero durante la modulación. Con Mix a 1 y Depth a cero, el máximo del impulso pasó de la muestra 24 a la 0 y el error máximo para un seno de 1 kHz y amplitud 0,10 pasó de 0,211585 a cero a 48 kHz.

Con entrada mono de 1 kHz, velocidades por defecto y Depth de 0,20 a 0,55, se midieron los siguientes valores en el intervalo ensayado.

| Frecuencia | Correlación L/R con Stereo | Desviación máxima estimada en cents | Nivel a 12 kHz con cúbica | Nivel a 12 kHz con seis puntos |
|---|---|---|---|---|
| 44,1 kHz | 0,994 | 55,06 | −0,738 dB | −0,429 dB |
| 48 kHz | 0,993 | 48,40 | −0,477 dB | −0,253 dB |

La desviación se estimó entre cruces ascendentes por cero del canal izquierdo desde el cambio de Depth. La comparación de nivel a 12 kHz usa el mismo movimiento en las dos variantes y mide RMS relativo a la entrada. En [el registro de medidas](TT-20-Wobble-resultados.txt), v0 es el original, v1 R1 y v2 la variante cúbica. MOD test0 y test1 comparan Stereo apagado y encendido. test2 corresponde a 12 kHz.

Una copia instrumentada comprobó la alineación, el cambio de capacidad de 256 a 512 muestras, el fallo individual de las dos reservas, la liberación y el reintento. Falta evaluar el sonido y el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
