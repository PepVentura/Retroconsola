# Montaje

Orden: electrónica en la mesa, medidas, plantilla y carcasa.

## 1. Mando

1. Subir el sketch a la Esplora con `START_COIN_INSTALLED` en `false`.
2. Probarla en un PC: ejes, cuatro botones, Start y Coin.
3. Conectar los cuatro botones añadidos siguiendo
   [conexiones](wiring.md).
4. Cambiar la opción a `true`, volver a subirlo y probar los ocho botones.

## 2. Pantalla

1. Sin corriente, insertar el cable plano recto y hasta el fondo, y cerrar
   la pestaña. No doblarlo en ángulo vivo.
2. Conectarla a la Pi y alimentarla a 5 V.
3. Comprobar 640x480 y mirar desde todos los lados. Si los colores se
   invierten al inclinarla, el panel no es IPS.

## 3. Consola completa en mesa

1. Añadir audio, volumen y botón de apagado según [software](software.md).
2. Alimentar todo con la IP5306 y la batería.
3. Medir y apuntar:

| Prueba | Resultado |
| --- | --- |
| Consumo a 5 V, en el menú | |
| Consumo a 5 V, jugando, con brillo y volumen al máximo | |
| Autonomía | |
| Temperatura tras 30 minutos de juego | |
| ¿Se reinicia al enchufar el cargador? | |
| ¿Se reinicia al desenchufarlo? | |

El consumo máximo debe quedar claramente por debajo de 2 A.

## 4. Medidas y plantilla

1. Completar las tablas de [carcasa](../case/README.md).
2. Imprimir solo la tapa frontal en PLA.
3. Presentar la Esplora y la pantalla, y corregir los agujeros.

## 5. Carcasa final

Imprimir en PETG. Orden provisional, según el corte lateral:

1. Panel en la tapa frontal, con un marco que lo sujete sin presionar el
   cristal
2. Esplora
3. Placa PCB800850 de la pantalla y Raspberry Pi, con disipador
4. Placa de carga, con el USB-C accesible
5. Amplificador y altavoz
6. Gatillos L/R, Start, Coin, apagado e interruptor
7. Batería, en un hueco propio y sin tornillos ni bordes que la toquen
8. Tapa trasera con ventilación y tapa de batería atornillada

## 6. Prueba final

- Ningún cable ni pieza presiona la batería.
- La carcasa cierra sin forzar la pantalla ni su cable plano.
- Se repiten autonomía y temperatura con la carcasa cerrada.
