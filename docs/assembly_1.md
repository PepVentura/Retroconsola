# Montaje

Orden recomendado: primero la electronica en la mesa, despues la carcasa.

## 1. Prototipo en mesa

1. Subir el sketch de `software/esplora-controller/` a la Esplora.
2. Conectar la Esplora a la Zero 2 W con el adaptador OTG.
3. Conectar la pantalla por HDMI y alimentarla a 5 V.
4. Arrancar RetroPie o Batocera y comprobar menu, juego y audio.

## 2. Medidas

Medir con calibre la posicion exacta en la Esplora de:

- Centro del joystick
- Centro de los cuatro botones
- Deslizador inferior
- Conector micro-USB
- Taladros o bordes de la placa

La placa mide 164 x 60 mm, pero la carcasa necesita las posiciones
reales de los controles.

## 3. Plantilla impresa

Imprimir solo la tapa frontal en PLA, presentarla sobre la Esplora y
corregir los agujeros antes de imprimir la carcasa completa.

## 4. Carcasa final

Imprimir en PETG. Montar en este orden:

1. Pantalla en la tapa frontal
2. Raspberry Pi Zero 2 W detras de la pantalla, con disipador
3. Esplora en la parte inferior
4. Bateria plana tras la Esplora, fijada con cinta de doble cara
5. Placa de carga con el USB-C accesible desde el borde inferior
6. Amplificador y altavoz
7. Gatillos L/R y su cableado
8. Tapa trasera con ventilacion y tapa de bateria atornillada

## 5. Prueba final

- Autonomia y temperatura tras 30 minutos de juego
- Que ningun cable presione la bateria
- Que la carcasa cierre sin forzar la pantalla
