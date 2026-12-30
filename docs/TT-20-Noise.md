# TT-20-Noise · R1 para S2400

Level a cero deja pasar la entrada intacta. Follow y Duck controlan cómo responde el ruido a la dinámica de la señal.

[Compilación e instalación](../README.md) · [Mediciones R1](TT-20-Noise-resultados.txt)

## Prueba de escucha

1. Reproduce una señal estéreo y compara el plugin activado y desactivado con Level a cero. La señal debe mantener el nivel. Al pasar directamente a cero se silencia el ruido sin rampa. Si el nivel de ruido es alto, baja Level poco a poco para evitar un salto.
2. Prueba Type 6 (Hiss), Level a 0,10, Tone centrado, Flux y Follow a cero. Sube Duck de cero a uno mientras suena una batería. El ruido debe bajar con los golpes y volver gradualmente.
3. Pon Duck a cero y sube Follow. Escucha cómo el ruido acompaña a la entrada y disminuye en las pausas.
4. Coloca Noise antes de una distorsión y luego después, manteniendo el nivel de escucha bajo. La distorsión también procesa el ruido cuando Noise va primero. Para dejar el ruido fuera de la ecualización, coloca Noise después del ecualizador.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Type | Level | Tone | Follow |
| 2 | Duck | Resvd | Flux | |

Resvd identifica el antiguo Post. Se mantienen el nombre largo Post Routing, el índice 9, el símbolo post_routing y los valores guardados. Este control queda reservado y no cambia el audio. El módulo independiente carece de una cadena interna de efectos que pueda reordenar. El orden de los inserts en la S2400 determina el punto de mezcla.

## Cambios

Con Level a cero la entrada finita pasa sin modificación, incluso al silenciar durante la reproducción. El generador sigue avanzando. Con ruido activo se elimina la saturación permanente de la señal seca y se limita la suma a ±1. Deja margen en la entrada para evitar recortes. Follow y Duck leen el mayor valor absoluto de los dos canales antes de la mezcla. Duck usa constantes de ataque y recuperación de 2 y 90 ms. Al máximo puede reducir la ganancia del ruido hasta el 15 %.

## Comprobaciones

Dos compilaciones idénticas para ARM64 con GLIBC 2.17 y 2.27. En QEMU, a 44,1 y 48 kHz, la diferencia máxima entre entrada y salida con Level a cero en una rampa estéreo pasó de 0,160845 a cero. Se comprobó también el paso con búferes compartidos. Las nueve texturas dieron salidas idénticas al alternar el puerto reservado con la misma semilla.

Con un pulso de 5 ms en el canal derecho y Duck al máximo, la ganancia relativa del ruido en el izquierdo a los 25 ms fue del 15 % frente a aproximadamente el 96 % anterior. A los 310 ms R1 recuperó alrededor del 95 %. La prueba de orden utilizó una distorsión de referencia de tipo tanh en el banco de pruebas, con la misma semilla en ambas posiciones. La diferencia RMS entre ambos órdenes fue 0,208 a 48 kHz y 0,216 a 44,1 kHz.

En [el registro de medidas](TT-20-Noise-resultados.txt), v0 es el original y v1 es R1. Se comprobó también Follow y se probó la liberación de memoria y el reintento tras un fallo de reserva en una copia instrumentada. Quedan pendientes la escucha, el panel y el consumo de CPU en la S2400.

Código base [TTplugs/TT-20](https://github.com/TTplugs/TT-20/tree/b517ad2d2bb951343ddc2657b799cd773f705618).
