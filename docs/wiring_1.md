# Conexiones

## Video

Raspberry Pi Zero 2 W (mini-HDMI) -> cable plano corto -> pantalla
Waveshare 3.5inch HDMI LCD (E).

La pantalla se alimenta a 5 V desde la misma linea que alimenta la Pi.

## Mando

Arduino Esplora (micro-USB) -> cable USB-A a micro-USB ->
adaptador micro-USB OTG -> puerto USB de datos de la Zero 2 W.

La Esplora lleva un ATmega32U4 con USB nativo y se programa como
teclado USB HID. RetroPie y Batocera la detectan sin drivers.

## Audio

Salida de auriculares de la pantalla -> amplificador PAM8403 ->
altavoz de 28 mm.

El deslizador inferior de la Esplora se usa como control de volumen
por software.

## Alimentacion

Bateria LiPo 3,7 V -> placa de carga/boost IP5306 -> salida 5 V / 2 A ->
Raspberry Pi Zero 2 W y pantalla.

La Esplora se alimenta por USB desde la propia Pi.

Precaucion: no conectar una LiPo directamente a la entrada de 5 V de
la Pi. Usar siempre placa de carga con proteccion y conversion a 5 V.

## Gatillos L/R

Dos microinterruptores anadidos en la parte trasera, conectados a las
entradas TinkerKit de la Esplora. Pendiente de confirmar el pin exacto
y anadir el mapeo al sketch.

## Mapeo de controles previsto

| Control fisico | Tecla USB | Funcion |
| --- | --- | --- |
| Joystick | Flechas | Direcciones |
| Boton 1-4 | A, B, X, Y | Accion |
| Pulsacion del joystick | 5 | Coin |
| Gatillo L | Q | L |
| Gatillo R | E | R |
| Deslizador | - | Volumen |
