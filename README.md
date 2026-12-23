<p align="center"><img src="marca/tiferet-portada.jpg" alt="Tiferet"></p>

Tiferet es una mesa de luz para etalonar por zonas, a la manera de Ansel Adams, en el iPhone, el iPad o la computadora. Una vez instalada funciona sin internet y todo se queda en el aparato.

## Qué hace

- Abre tomas ProRes en Apple Log y fotos, y las estabiliza con el análisis óptico de Gyroflow (sin giroscopio).
- Todo en lineal de escena: exposición, Printer Lights, dodge & burn por capas que siguen el movimiento, profundidad, caras y «qué es cada cosa», textura, color, aire de la fuente y bloom.
- Saturación, altas luces y sombras, de −1 a +1, en lineal y antes de la copia. La saturación cambia el color y deja cada cosa en su zona; se frena sola en los colores más vivos. Altas luces y sombras mueven la luz por zonas y el color la acompaña.
- Enseña la imagen a través de tu LUT de copia, con el mapa y el histograma de zonas de la 0 a la X, o la forma de onda de la imagen en zonas (botón «Onda»).
- Halación y grano de película: la halación en lineal, justo antes de la copia, con un solo desenfoque para el halo y la suavidad (dos deslizadores que en ×1 dan su medida original), y el grano al final, sobre la imagen ya copiada, nuevo en cada cuadro. Los números del color, la halación y el grano vienen en un archivo de película (`.tiferetfx`) que la app pide una vez.
- **Tikún**: propone el dodge & burn sola, con cada cosa en su forma real y su luz (ver abajo). Saca historias 9:16 y la toma completa en MP4, hasta 4K (H.264; HEVC si la toma es más grande que 4K de 16:9).
- Capa «onda»: la forma de onda de la toma (zona contra lugar); se pinta encima para bajar o subir solo esas zonas en ese lado del cuadro, suave.
- El color sigue la mirada: lejos del protagonista el color se va perdiendo poco a poco, en lineal y sin tocar la luz, como en las pinturas.
- Trabaja por proyectos, como DaVinci: las tomas se quedan donde están, en Archivos, y la app solo guarda el proyecto (recetas, cuadro y miniaturas), sin copiar video. Cada proyecto se puede exportar e importar como archivo `.tiferet`. Al volver a abrirlo, eliges la carpeta de las tomas y se enlazan todas de una vez.

## El astrolabio

<p align="center"><img src="marca/tiferet-astrolabio.png" width="550" alt="El astrolabio: el sol al centro, los anillos y la serpiente"></p>

Toda la mesa está en un instrumento que se lee en una sola línea, del sol hacia afuera: qué (la etapa), cuál (el control o la capa), cuánto (su valor) y cuándo (el cuadro). Cada anillo gira con el dedo. El de afuera es la serpiente que se muerde la cola: una vuelta es la toma completa y lo que ya pasó es de oro. Los picos son las once zonas, con lo que hay de cada una en el cuadro. El sol es Tikún.

Para recortar la toma se gira la serpiente: a los lados del cuadro salen «Entra aquí» y «Sale aquí». Lo que queda fuera se apaga, y sus dos orillas se jalan con el dedo.

Para dar luz no hace falta buscar un control: toca una cosa de la imagen y una línea de oro le da la vuelta por su forma real; sin soltar, desliza hacia arriba y le entra luz, hacia abajo y se le quita. Otro toque en el mismo lugar abre a la cosa que la contiene: la taza, la mesa, ese lado del cuarto. De lado, corre el tiempo.

Quien prefiera el panel de siempre lo tiene en «Panel fijo».

## Tikún: cada cosa con su luz

Es el dodge & burn de Tiferet. En vez de dibujar ventanas, separa la toma en sus partes (la mesa, el coche, el cielo, con su forma real), decide cuánta luz le toca a cada una y la sigue cuadro por cuadro. Todo se suma en un solo mapa de luz, en stops y en lineal, que se pega a los bordes de la imagen. No hay curva: la curva la pone la copia.

La luz de un rostro va con la persona: se busca en toda la toma y, donde la cara queda chica o de perfil, se vuelve a mirar de cerca a la resolución original. Donde de veras no se ve, su luz se va suave y regresa con ella.

Lo mismo pasa con todo lo que entra y sale de cuadro, y con lo que algo tapa. Quien reconoce cada cosa de un cuadro a otro es **Ariadna**, un modelo propio y chico (396 mil números, 1.6 MB) hecho solo para eso. Si alguien pasa por delante, la luz no se le pega. Si la cosa se esconde, su luz se va con lo que se le ve y regresa cuando vuelve. Y entre dos con el mismo uniforme, se queda con quien se escogió. Una elipse puesta a mano se cuida igual: lo que cruza por delante se recorta de ella con su propia forma.

Ariadna aprendió con 1,136 tomas armadas a propósito para complicarle la vida: algo que cruza o se queda enfrente, otra igual que pasa junto, un poste pegado al lente, salir y regresar, barridos, cambios de luz y de foco. En 1,529 cosas de videos que nunca vio, su máscara coincide con la verdadera 66 % (la forma anterior de seguir, 42 %) y, mientras algo tapa a la cosa, la luz que cae en otra es 4 % (antes 25 %). En una toma de prueba con cuatro personas del mismo uniforme que se tocan y se cruzan, la luz cubre el 91 % de la que se escogió (antes el 46 %).

Cuánta luz va en cada parte lo dice un modelo propio, el Pintor (1.7 millones de números, 7 MB), que corre en el aparato junto con las reglas de zonas. Aprendió con 8,500 pinturas y fotografías de dominio público de museos: a cada una se le quitó la intención de la luz, para dejarla como la habría encontrado una cámara, y él aprendió a devolvérsela. En 16 obras que nunca vio devuelve en promedio el 57 % de la luz que se les movió; las reglas de zonas solas, el 21 %.

El nombre viene de la cábala de Luria: la luz rompió las vasijas que la recibían y quedó regada; tikún es devolver cada luz a su vasija. Aquí la vasija es la forma de cada cosa.

## Instalar en el iPhone

1. Abre **https://rubaal111.github.io/tiferet/** en Safari.
2. Toca Compartir y luego **Agregar a inicio**, con **Abrir como app web** activado (si no, salen las barras de Safari).
3. Ábrela desde su ícono. La primera vez pide tu LUT de copia (`.cube`): elígelo desde Archivos. Se queda guardado en el aparato.
4. La primera vez que uses profundidad, caras o selección, con Wi‑Fi, baja los modelos (unos 130 MB) y los guarda. Después ya no necesita internet.

## Lo que no viene aquí

Ni el LUT de copia, ni el archivo de película (`.tiferetfx`), ni tomas: la app los pide y los guarda solo en tu aparato. El código del color, la halación y el grano sí viene; sus números y su tabla, no. Sin el archivo, esos controles quedan apagados.

## El nombre y la marca

Tiferet es la sexta sefirá del Árbol de la Vida: la belleza y la armonía, el centro que equilibra a Chesed (lo que da) y Gevurah (lo que contiene), como el dodge y el burn. Es la sefirá del sol; en la escala de Adams su lugar es la Zona V, el gris medio que rodea la imagen en la app.

La marca es una sola línea. Nace en el centro del planeta, da 34 vueltas sin cortarse nunca y su grueso es la luz: donde se ensancha hay luz, donde adelgaza hay sombra, y con eso nada más dibuja a Saturno, sin un solo contorno. Así grabó Claude Mellan el rostro del Velo de la Verónica en 1649, y así trabaja la app: no dibuja bordes, reparte luz. En la pantalla de inicio Saturno se queda quieto y la línea corre sin fin.

Saturno es Cronos, el tiempo, y en la alquimia el plomo que se hace oro, como el log gris que se vuelve copia. Su anillo va ladeado 360°/φ⁶. La interfaz sigue la misma proporción: grises que son zonas de la copia, espacios 3·5·8·13·21·34·55 y letra en pasos de √φ.

## Licencias

Tiferet © 2026 Ivan Rubal. Como lleva un port de Gyroflow (GPL‑3.0), la app se distribuye con la licencia GPL‑3.0 o posterior (ver `LICENSE`).

Componentes de otros, cada uno con su licencia en su carpeta:

| Componente | Uso | Licencia |
|---|---|---|
| [Gyroflow](https://github.com/gyroflow/gyroflow) 1.7.1 (portado) | estabilizar | GPL‑3.0 o posterior |
| [Depth Anything V2 Small](https://github.com/DepthAnything/Depth-Anything-V2) | profundidad | Apache‑2.0 |
| [DINOv2](https://github.com/facebookresearch/dinov2) ViT‑S/14 + cabeza ADE20K | qué es cada cosa, y los rasgos que leen el Pintor y Ariadna | Apache‑2.0 |
| Pintor (propio; imágenes CC0 o de dominio público de The Met, National Gallery of Art, Cleveland Museum of Art, Art Institute of Chicago, Rijksmuseum y Library of Congress) | cuánta luz va en cada parte | GPL‑3.0 o posterior, como la app |
| Ariadna (propio; videos de [SA‑V](https://ai.meta.com/datasets/segment-anything-video/), de Meta, CC BY 4.0, y las mismas imágenes de dominio público) | quién es quién de un cuadro a otro | GPL‑3.0 o posterior, como la app |
| [EdgeTAM](https://github.com/facebookresearch/EdgeTAM) | selección con toques | Apache‑2.0 |
| [YuNet](https://github.com/opencv/opencv_zoo) | caras | MIT |
| [ONNX Runtime Web](https://github.com/microsoft/onnxruntime) 1.31.1 | motor de los modelos | MIT |
| [TurboRes](https://github.com/Vanilagy/turbores) | leer ProRes | MPL‑2.0 |
| Hanken Grotesk, Newsreader | letra | SIL OFL 1.1 |

Los modelos van convertidos a ONNX y cuantizados a 8 bits; el `LEEME.txt` de cada carpeta dice qué se cambió.
