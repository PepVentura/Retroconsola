# Esplora Arcade Handheld

| Vista frontal | Vista trasera |
| --- | --- |
| ![Render frontal del diseño monobloque](images/render-monobloque.jpg) | ![Render trasero con gatillos L/R, ventilación y tapa de batería](images/render-trasero.jpg) |

Consola portátil arcade casera construida con una **Raspberry Pi Zero 2 W**
y un **Arduino Esplora** reutilizado como mando.

La Esplora aporta el joystick analógico y los cuatro botones. Va dentro de
una carcasa monobloque impresa en 3D con pantalla de 3,5 pulgadas en
formato 4:3, batería interna y gatillos traseros L/R.

> Estado: diseño y prototipo. Todavía no es una consola terminada.
> Los renders son conceptos: aún no muestran Start, Coin ni el botón de
> apagado.

## Características previstas

- Raspberry Pi Zero 2 W con RetroPie
- Pantalla IPS de 3,5 pulgadas, 640x480, con placa controladora mini-HDMI
- Arduino Esplora como gamepad USB estándar, sin controladores
- Joystick analógico con zona muerta
- Seis botones de juego: cuatro frontales y gatillos L/R
- Botones de Start y Coin
- Volumen con Start + arriba/abajo
- Audio I2S con MAX98357A
- Botón de apagado seguro
- Batería LiPo de 3000 mAh o más, con carga USB-C
- Carcasa monobloque de PETG, de unos 195 x 92 mm

## Catálogo objetivo

Arcade clásico y de principios de los 90: Pac-Man, Galaga, Donkey Kong,
1942, Ghosts'n Goblins, Bubble Bobble, Final Fight, Street Fighter II,
Cadillacs and Dinosaurs y buena parte de Neo Geo.

No es el objetivo emular Model 2/3, Naomi, Atomiswave ni MAME moderno.

## Documentación

- [Lista de material](hardware/BOM.md)
- [Conexiones](docs/wiring.md)
- [Montaje](docs/assembly.md)
- [Software](docs/software.md)
- [Diseño de la carcasa](case/README.md)
- [Hoja de ruta](docs/roadmap.md)

## Estructura del repositorio

- `docs/`: montaje, conexiones y puesta en marcha
- `hardware/`: lista de material
- `software/esplora-controller/`: sketch de la Esplora
- `software/raspberry/`: configuración de la Raspberry Pi
- `case/`: medidas y notas de la carcasa
- `images/`: renders y fotos del prototipo

## Licencia

MIT. Ver [LICENSE](LICENSE).

Las ROMs no forman parte de este proyecto. Usa solo copias de juegos
que tengas legalmente.
