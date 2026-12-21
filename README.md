<p align="center"><img src="marca/tiferet-firma.png" width="405" alt="Tiferet"></p>

Tiferet es una mesa de luz para etalonar por zonas, a la manera de Ansel Adams, en el iPhone, el iPad o la computadora. Una vez instalada funciona sin internet y todo se queda en el aparato.

## Qué hace

- Abre tomas ProRes en Apple Log y fotos, y las estabiliza con el análisis óptico de Gyroflow (sin giroscopio).
- Todo en lineal de escena: exposición, Printer Lights, dodge & burn por capas que siguen el movimiento, profundidad, caras y «qué es cada cosa», textura, aire de la fuente, tonos (Smooth Tetra) y bloom.
- Enseña la imagen a través de tu LUT de copia, con el mapa y el histograma de zonas de la 0 a la X.
- Propone las zonas sola y saca historias 9:16 y la toma completa en MP4.
- Trabaja por proyectos, como DaVinci: las tomas se quedan donde están, en Archivos, y la app solo guarda el proyecto (recetas, cuadro y miniaturas), sin copiar video. Cada proyecto se puede exportar e importar como archivo `.tiferet`.

## Instalar en el iPhone

1. Abre **https://rubaal111.github.io/tiferet/** en Safari.
2. Toca Compartir y luego **Agregar a inicio**, con **Abrir como app web** activado (si no, salen las barras de Safari).
3. Ábrela desde su ícono. La primera vez pide tu LUT de copia (`.cube`): elígelo desde Archivos. Se queda guardado en el aparato.
4. La primera vez que uses profundidad, caras o selección, con Wi‑Fi, baja los modelos (unos 120 MB) y los guarda. Después ya no necesita internet.

## Lo que no viene aquí

Ni el LUT de copia ni tomas: la app los pide y los guarda solo en tu aparato.

## El nombre y la marca

Tiferet es la sexta sefirá del Árbol de la Vida: la belleza y la armonía, el centro que equilibra a Chesed (lo que da) y Gevurah (lo que contiene), como el dodge y el burn. Es la sefirá del sol; en la escala de Adams su lugar es la Zona V, el gris medio que rodea la imagen en la app.

La marca es el punto dentro del círculo: el sol y el oro de la alquimia, la mónada hermética, entre las dos paralelas de la masonería. Todas sus medidas salen del radio del anillo con φ: trazo R/φ⁵, punto R/φ³, aire R/φ⁴; en el ícono, el anillo es la sección áurea del lado. La interfaz sigue la misma regla: grises que son zonas de la copia, espacios 3·5·8·13·21·34·55 y letra en pasos de √φ.

## Licencias

Tiferet © 2026 Ivan Rubal. Como lleva un port de Gyroflow (GPL‑3.0), la app se distribuye con la licencia GPL‑3.0 o posterior (ver `LICENSE`).

Componentes de otros, cada uno con su licencia en su carpeta:

| Componente | Uso | Licencia |
|---|---|---|
| [Gyroflow](https://github.com/gyroflow/gyroflow) 1.7.1 (portado) | estabilizar | GPL‑3.0 o posterior |
| [Depth Anything V2 Small](https://github.com/DepthAnything/Depth-Anything-V2) | profundidad | Apache‑2.0 |
| [DINOv2](https://github.com/facebookresearch/dinov2) ViT‑S/14 + cabeza ADE20K | qué es cada cosa | Apache‑2.0 |
| [EdgeTAM](https://github.com/facebookresearch/EdgeTAM) | selección con toques | Apache‑2.0 |
| [YuNet](https://github.com/opencv/opencv_zoo) | caras | MIT |
| [ONNX Runtime Web](https://github.com/microsoft/onnxruntime) 1.31.1 | motor de los modelos | MIT |
| [TurboRes](https://github.com/Vanilagy/turbores) | leer ProRes | MPL‑2.0 |
| Hanken Grotesk, Newsreader | letra | SIL OFL 1.1 |

Los modelos van convertidos a ONNX y cuantizados a 8 bits; el `LEEME.txt` de cada carpeta dice qué se cambió.
