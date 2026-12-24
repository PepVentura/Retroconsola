# Esplora Arcade Handheld

Consola portatil arcade casera construida con una **Raspberry Pi Zero 2 W** y un **Arduino Esplora** reutilizado como mando.

La idea es aprovechar lo que ya trae la Esplora — joystick analogico, cuatro botones, deslizador, acelerometro, buzzer y LED RGB — y meterla en una carcasa monobloque impresa en 3D con una pantalla de 3,5 pulgadas en formato 4:3, bateria interna y gatillos traseros L/R.

> Estado: diseno y prototipo. Todavia no es una consola terminada.

## Caracteristicas previstas

- Raspberry Pi Zero 2 W con RetroPie o Batocera
- Pantalla IPS HDMI de 3,5 pulgadas, 640x480, formato 4:3
- Arduino Esplora como mando USB HID, sin soldar botones de accion
- Joystick analogico usado como cruceta digital con zona muerta
- Cuatro botones de accion y gatillos traseros L/R anadidos
- Deslizador de la Esplora como control de volumen
- Bateria LiPo plana con carga USB-C
- Carcasa monobloque impresa en PETG, de unos 195 x 92 mm
- Tapa trasera de bateria atornillada y ventilacion sobre la Pi

## Catalogo objetivo

Arcade clasico y de principios de los 90: Pac-Man, Galaga, Donkey Kong,
1942, Ghosts'n Goblins, Bubble Bobble, Final Fight, Street Fighter II,
Cadillacs and Dinosaurs y gran parte de Neo Geo.

No es el objetivo emular Model 2/3, Naomi, Atomiswave ni MAME moderno.

## Estructura del repositorio

- `docs/` — guia de montaje, conexiones y puesta en marcha
- `hardware/` — lista de material
- `software/esplora-controller/` — sketch de Arduino para la Esplora
- `case/` — notas de diseno de la carcasa y medidas
- `images/` — renders y fotos del prototipo

## Documentacion

- [Lista de material](hardware/BOM.md)
- [Conexiones](docs/wiring.md)
- [Montaje](docs/assembly.md)
- [Software](docs/software.md)
- [Diseno de la carcasa](case/README.md)
- [Hoja de ruta](docs/roadmap.md)

## Licencia

MIT. Ver [LICENSE](LICENSE).

Las ROMs no forman parte de este proyecto. Usa solo copias de juegos
que tengas legalmente.
