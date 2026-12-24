# Diseño de la carcasa

Diseño elegido: **monobloque integrado**, con la Esplora bajo la tapa
frontal, pantalla en el centro y gatillos traseros L/R.

## Medidas objetivo

- Exterior aproximado: 195 x 92 mm
- Panel: unos 77 x 65 mm, por confirmar
- Esplora: 164 x 60 mm
- Impresora: Anycubic Kobra X, 260 x 260 x 260 mm; cabe en una pieza

## Riesgo principal: el grosor

La pantalla y la Esplora suman unos 125 mm de alto y la carcasa mide 92,
así que se solapan. La pantalla tapa la parte central de la Esplora,
incluido el deslizador, que no se usa.

A lo ancho quedan unos 43 mm de Esplora a cada lado de la pantalla. El
joystick y los botones tienen que caber ahí.

Antes de modelar, comprobar las dos cosas con medidas reales.

### Grosores

| Pieza | Largo x ancho (mm) | Grosor (mm) |
| --- | --- | --- |
| Panel | | |
| Placa de la pantalla, con conectores | | |
| Esplora, sin joystick ni botones | 164 x 60 | |
| Pi Zero 2 W, con disipador | | |
| Batería, más 1 mm de holgura | | |
| IP5306 | | |
| MAX98357A | | |
| Altavoz | | |

### Posiciones en la Esplora

Desde la esquina inferior izquierda de la placa.

| Punto | X (mm) | Y (mm) | Altura sobre la placa (mm) |
| --- | --- | --- | --- |
| Centro del joystick | | | |
| Botón arriba | | | |
| Botón abajo | | | |
| Botón izquierda | | | |
| Botón derecha | | | |
| Conector micro-USB | | | |
| Conectores TinkerKit | | | |
| Taladros | | | |

Apuntar también el área visible del panel, el lado por el que sale su
cable plano y el espacio de los conectores mini-HDMI y USB.

### Si no cabe

1. Aumentar el fondo de la parte central.
2. Aumentar el alto de la carcasa para reducir el solape.

## Piezas previstas

1. Tapa frontal con ventana de pantalla y agujeros de controles
2. Cuerpo trasero con grips, ventilación y hueco de batería
3. Tapa de batería atornillada
4. Tapas de botones sobre los pulsadores de la Esplora
5. Gatillos L y R
6. Botones pequeños de Start y Coin
7. Acceso al botón de apagado, al interruptor, al USB-C y a la microSD

## Material

PETG para la carcasa final y PLA para las plantillas. TPU opcional para
tapas de botones y pies.
