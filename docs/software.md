# Software

## Esplora como mando

Sketch en `software/esplora-controller/esplora-controller.ino`.

Se sube desde el IDE de Arduino seleccionando la placa Arduino Esplora.
La placa se presenta como teclado USB:

- Joystick: flechas del cursor, con zona muerta
- Cuatro botones: A, B, X, Y
- Pulsación del joystick: tecla 5, coin en MAME

Pendiente: gatillos L/R y volumen con el deslizador.

## Raspberry Pi Zero 2 W

Opciones: RetroPie o Batocera, imagen para Pi Zero 2 W.

Configuracion prevista:

- Salida HDMI a 640x480
- Emuladores arcade ligeros: MAME 2003-Plus y FBNeo para titulos
  compatibles con la potencia de la Zero 2 W
- Sin filtros CRT pesados
- Relacion de aspecto 4:3

## Emuladores

La Raspberry Pi Zero 2 W rinde parecido a una Raspberry Pi 3: arcade 2D
clásico y consolas hasta la era PS1, sin pedirle placas 3D.

### Arcade

- **FBNeo**: emulador principal. CPS1, CPS2, Neo Geo, Sega System 16 y
  gran parte del arcade 2D. Preciso y con savestates.
- **MAME 2003-Plus**: complemento para lo que FBNeo no trae o no mueve
  bien. Pensado para hardware modesto; cubre romsets de MAME 0.78 a 0.188.
- **MAME 2003**: solo si algún juego concreto va mejor ahí. Romset de
  referencia MAME 0.78.

FBNeo usa su propio romset, distinto del de MAME. No mezclar romsets
entre emuladores.

Catálogo esperado: Pac-Man, Galaga, Donkey Kong, 1942,
Ghosts'n Goblins, Bubble Bobble, Final Fight, Street Fighter II,
Cadillacs and Dinosaurs, Metal Slug y casi todo Neo Geo.

Dudoso: CPS3, tipo Street Fighter III. Puede arrancar, pero no se da
por fluido en todos los juegos.

Fuera de alcance: Sega Model 2/3, Naomi, Atomiswave, Taito Type X y
MAME moderno.

### Consolas

- **8 y 16 bits**: NES, Master System, Mega Drive, Super Nintendo,
  PC Engine y Neo Geo
- **Portátiles**: Game Boy, Game Boy Color y Game Boy Advance
- **PS1**: con PCSX-ReARMed, muchos juegos jugables, sobre todo 2D y
  3D sencillo

No fiables en la Zero 2 W: Nintendo 64 y Dreamcast quedan pobres, y
Saturn es injugable.

### Elección para el proyecto

RetroPie si se quiere control fino de cada core, o Batocera si se
prefiere que venga casi todo hecho. En ambos casos, FBNeo como
emulador arcade por defecto y MAME 2003-Plus como alternativa por
juego.

## Notas

Las ROMs no se incluyen en este repositorio.
