# Conexiones

Hacer todas las conexiones con la batería desconectada.

## Resumen de pines de la Zero 2 W

| Función | GPIO | Pin físico |
| --- | --- | --- |
| 5 V de entrada | - | 2 y 4 |
| GND | - | 6, 9, 14, 20, 25, 30, 34 o 39 |
| Botón de apagado | GPIO 3 | 5 |
| MAX98357A BCLK | GPIO 18 | 12 |
| MAX98357A LRC | GPIO 19 | 35 |
| MAX98357A DIN | GPIO 21 | 40 |

## Vídeo

Zero 2 W (mini-HDMI) -> cable plano corto -> placa de la pantalla
(mini-HDMI) -> cable plano de 54 pines -> panel.

La placa se alimenta a 5 V por su USB-C, desde la misma salida que la Pi.
Confirmar con el vendedor o con un tester que ese USB-C es la entrada
de alimentación.

## Audio

La pantalla elegida no tiene jack de audio, así que el sonido sale de la
Pi por I2S.

| MAX98357A | Destino |
| --- | --- |
| VIN | 5 V |
| GND | GND |
| BCLK | GPIO 18 |
| LRC | GPIO 19 |
| DIN | GPIO 21 |
| SD y GAIN | Sin conectar |
| Salida + y - | Altavoz de 28 mm |

Ninguno de los dos cables del altavoz va a GND.

## Mando

Esplora (micro-USB) -> cable OTG -> puerto USB de datos de la Zero 2 W,
no el marcado PWR IN. En un cable OTG de micro-USB a micro-USB, el
extremo OTG va en la Pi.

La Esplora se alimenta por ese mismo cable.

## Botones añadidos

Todos cierran a GND.

| Botón | Conector TinkerKit | Pin | Resistencia |
| --- | --- | --- | --- |
| L | OUT-A | D3 | Interna |
| R | OUT-B | D11 | Interna |
| Coin | IN-A | Multiplexor | 10 k entre señal y 5 V |
| Start | IN-B | Multiplexor | 10 k entre señal y 5 V |

Cada conector tiene señal, 5 V y GND. Identificar los tres con un tester
antes de conectar: un pulsador entre 5 V y GND haría un cortocircuito.

Cuando Start y Coin estén conectados con sus resistencias, poner
`START_COIN_INSTALLED` a `true` en el sketch.

## Botón de apagado

Pulsador entre GPIO 3 (pin 5) y GND (pin 6). Apaga la Pi de forma segura
y, si sigue teniendo corriente, la vuelve a arrancar.

## Alimentación

Batería LiPo -> IP5306 -> interruptor -> 5 V de la Pi, la pantalla y el
MAX98357A.

- Condensador de 1000 uF entre 5 V y GND, cerca de la Pi, respetando la
  polaridad.
- El interruptor debe soportar al menos 2 A.
- Para apagar: botón de apagado, esperar a que termine y después cortar
  con el interruptor. La pantalla consume mientras haya 5 V.

Precauciones:

- No conectar una LiPo directamente a los 5 V de la Pi.
- Comprobar la polaridad de la batería con un tester: los conectores JST
  no siguen siempre el mismo orden.
- No conectar a la vez la IP5306 y un cargador en PWR IN.
- La IP5306 puede dar un microcorte al enchufar o desenchufar el
  cargador. Probarlo en la mesa. Si la Pi se reinicia, no cambiar el
  cargador durante el juego.

## Mapeo de controles

| Control físico | Botón USB | Función |
| --- | --- | --- |
| Joystick | Ejes X/Y | Direcciones |
| Botón abajo | 1 | B |
| Botón derecha | 2 | A |
| Botón izquierda | 3 | Y |
| Botón arriba | 4 | X |
| Gatillo L | 5 | L |
| Gatillo R | 6 | R |
| Coin | 7 | Select / Coin |
| Start | 8 | Start |
| Pulsación del joystick | 9 | Libre |
| Start + arriba/abajo | Teclas de volumen | Volumen |
