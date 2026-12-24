# Software

## Esplora como mando

Sketch: `software/esplora-controller/esplora-controller.ino`.

1. En el IDE de Arduino, instalar la librería **Esplora** desde el gestor
   de librerías.
2. Seleccionar la placa **Arduino Esplora** y su puerto.
3. Subir el sketch.

La placa se presenta como gamepad USB. Se puede probar en cualquier PC
antes de conectarla a la Pi.

### Dos modos

| `START_COIN_INSTALLED` | Start | Coin |
| --- | --- | --- |
| `false` (de fábrica, prueba en mesa) | Pulsar el joystick | Deslizador al extremo izquierdo; devolverlo después |
| `true` (botones soldados) | Entrada TinkerKit B | Entrada TinkerKit A |

### Start y volumen

Start se retiene hasta 0,4 s para distinguirlo del volumen:

- Toque corto: Start al soltar.
- Mantenido: Start a los 0,4 s.
- Con Coin ya pulsado: Start inmediato.
- Con el joystick arriba o abajo: cambia el volumen y no envía Start.

## Raspberry Pi

Imagen recomendada: **RetroPie 4.8 para Raspberry Pi 2/3/Zero 2 W**. La
4.7.1 no funciona en la Zero 2 W.

### 1. Pantalla, audio y apagado

Copia de seguridad y edición:

```
sudo cp /boot/config.txt /boot/config.txt.bak
sudo nano /boot/config.txt
```

Comentar `dtparam=audio=on` y añadir al final el contenido de
`software/raspberry/config.txt.fragmento`.

En sistemas más nuevos, con el controlador `vc4-kms-v3d`, las líneas
`hdmi_*` no tienen efecto. En su lugar, añadir al final de la única línea
de `cmdline.txt`:

```
video=HDMI-A-1:640x480@60
```

En Bookworm, ambos archivos están en `/boot/firmware/`.

### 2. Volumen

Desde la carpeta `software/raspberry/`:

```
sudo apt install alsa-utils triggerhappy
sudo cp asound.conf /etc/asound.conf
sudo mkdir -p /etc/triggerhappy/triggers.d
sudo cp volumen.conf /etc/triggerhappy/triggers.d/
sudo mkdir -p /etc/systemd/system/triggerhappy.service.d
sudo cp triggerhappy-usuario.conf /etc/systemd/system/triggerhappy.service.d/usuario.conf
sudo reboot
```

Después de reiniciar:

```
aplay -l
speaker-test -c 2 -t wav -l 1
amixer -c sndrpihifiberry sset Volumen 50%
sudo alsactl store
```

`aplay -l` debe mostrar `sndrpihifiberry`. El control `Volumen` no existe
hasta que suena algo por primera vez, así que hay que respetar el orden.

Si existe `~/.asoundrc`, tiene prioridad sobre `/etc/asound.conf`. El menú
de audio de RetroPie puede crearlo; en ese caso, renombrarlo.

### 3. Mando

EmulationStation pide configurar el mando al arrancar:

- Direcciones: joystick
- A, B, X, Y: según la tabla de [conexiones](wiring.md)
- L y R: gatillos
- Select: Coin
- Start: Start
- Resto: mantener cualquier botón para saltarlo
- Hotkey: Select

Con esto, Select + Start sale del juego.

## Emuladores

La Zero 2 W tiene una CPU parecida a la de una Raspberry Pi 3, pero solo
512 MB de RAM.

### Arcade

- **lr-fbneo**: emulador principal. CPS1, CPS2, Neo Geo, Sega System 16 y
  gran parte del arcade 2D.
- **lr-mame2003-plus**: alternativa ligera para lo que FBNeo no trae o no
  mueve bien.

Cada emulador necesita su propio romset. No mezclarlos.

Catálogo esperado: Pac-Man, Galaga, Donkey Kong, 1942, Ghosts'n Goblins,
Bubble Bobble, Final Fight, Street Fighter II, Cadillacs and Dinosaurs y
Metal Slug.

Por comprobar: los Neo Geo y CPS2 más grandes pueden no cargar por falta
de memoria. CPS3 es dudoso.

Fuera de alcance: Sega Model 2/3, Naomi, Atomiswave, Taito Type X y MAME
moderno.

### Consolas

- **8 y 16 bits**: NES, Master System, Mega Drive, Super Nintendo y
  PC Engine
- **Portátiles**: Game Boy, Game Boy Color y Game Boy Advance
- **PS1**: con lr-pcsx-rearmed, sobre todo 2D y 3D sencillo

Nintendo 64, Dreamcast y Saturn quedan fuera.

### Imagen

- Relación de aspecto 4:3
- Sin filtros CRT pesados
- Los juegos de 320x240 escalan exactamente a 2x

Las ROMs no se incluyen en este repositorio.
