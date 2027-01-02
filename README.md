<p align="center"><img src="marca/tiferet-portada.jpg" alt="Tiferet"></p>

Tiferet es una mesa de luz para etalonar por zonas, a la manera de Ansel Adams, en el iPhone, el iPad o la computadora. Una vez instalada funciona sin internet y todo se queda en el aparato.

## Qué hace

- Abre tomas ProRes en Apple Log y fotos, y las estabiliza con el análisis óptico de Gyroflow (sin giroscopio), con el lente que apuntó la cámara. Lleva un término que a Gyroflow 1.7.1 le falta (lo que cuesta dejar libre la profundidad de cada punto): sin él, en una toma larga con tele y todo lejos el giro se le va achacando a un desplazamiento que no existe, y a los 200 cuadros la toma se pierde. Y no se casa con lo primero que le cuadró: si lo de cerca llena el cuadro (un paisaje desde el coche, gente que cruza), prueba a empezar de nuevo y se queda con lo que explica la imagen con menos. Al mover la imagen, cada pixel se vuelve a armar con Lanczos, para que el detalle fino no se ablande.
- **Obturador**: una toma grabada a 1/500 o a 1/2000 sale como si se hubiera grabado a 1/48. Lee en la ficha de la cámara a qué velocidad se grabó y agrega solo el motion blur que falta (ver abajo). Las tomas de 60 cuadros salen a 24 a velocidad normal.
- Todo en lineal de escena: exposición, balance con Printer Lights, dodge & burn por capas que siguen el movimiento, profundidad, caras y «qué es cada cosa», color y óptica.
- Balance de blancos: vive entero en los tres números de Printer Lights. Un modelo propio (25 mil números) lee de qué color es la luz de la toma y la lleva hacia neutro, tanto como se le pida; también se puede tocar algo gris.
- Saturación, altas luces y sombras, de −1 a +1, en lineal y antes de la copia. La saturación cambia el color y deja cada cosa en su zona; se frena sola en los colores más vivos. Altas luces y sombras mueven la luz por zonas y el color la acompaña.
- Óptica, en el orden en que viaja la luz: la atmósfera con la distancia, el aire alrededor de una fuente (bruma, neblina o niebla) y sus rayos, la dispersión del lente medida en siete lentes de cámara, un filtro de difusión, y destellos de estrella o anamórficos. Lo que la cámara quemó recupera su fuerza solo para la luz que se abre.
- Enseña la imagen a través de **Yesod**, la copia: del negativo al positivo, calculada en cada pixel con fórmulas y un ajuste fino (dos mallas suaves que corrigen décimas de nivel), sin LUT, con el mapa y el histograma de zonas de la 0 a la X. Sus números vienen en el archivo de película (`.tiferetfx`). Sin él, sirve cualquier LUT `.cube` 3D que espere Apple Log / Rec.2020.
- Halación y grano de película, los dos en el negativo y antes de la copia, que les da su contraste y su color. La halación: un halo rojo que se derrama de lo claro a lo oscuro y un suavizado que solo toca los bordes con contraste. El grano, nuevo en cada cuadro, de dos maneras. «5219 revelada» no le suma ruido a la imagen: la revela. Cada celda del negativo recibe su luz y revela sus cristales al azar, cada cristal deja su nube de tinte y el escaneo las junta; se escoge el formato del negativo, del Súper 8 al 65, y cuánta luz recibió. La anterior es de color y lleva las mismas celdas a lo largo del cuadro en HD y en 4K. Los deslizadores en ×1 dan la medida original. Los números del color, la halación y el grano vienen en archivos de película (`.tiferetfx`) que la app pide una vez.
- **Tikún**: propone el dodge & burn sola, con cada cosa en su forma real y su luz (ver abajo). Con varias tomas abiertas, las hace todas, una tras otra. Saca historias 9:16 y la toma completa, hasta 4K (H.264; HEVC si la toma es más grande que 4K de 16:9).
- Exporta en H.264 para publicar o en **ProRes 422** de 10 bits para seguir editando (Proxy, LT, 422 y HQ), con la copia puesta o en Apple Log (también con su halación y su grano, que van en el negativo), con el código de tiempo de la cámara y su audio. Todo se codifica en el aparato y se escribe en su disco conforme sale, así que cabe una toma larga; si el archivo es muy grande, también sale en partes seguidas.
- Se maneja como se espera en un iPhone: los controles se arrastran desde donde sea y un doble toque los reinicia, el panel se jala para verlo más grande o dejar sola la imagen, y con el teléfono acostado la imagen queda a la izquierda y los controles a la derecha. El trim se jala de sus orillas; un toque con dos dedos regresa un paso, y cada toma guarda los suyos. Los controles son de vidrio y no echan sombra: el gris que rodea la imagen es el mismo en todos lados, porque con él se juzga la luz.
- En la computadora (Safari o Chrome; también se instala) usa lo que haya: la imagen va al tamaño de la toma, hasta 1920, así que lo que se ve es lo que sale, punto por punto; abrir, sacar y los modelos reparten el trabajo en más núcleos, y las tomas, una carpeta o el archivo de película se sueltan en la ventana.
- Al correr la toma, la primera vuelta calcula la luz de cada cuadro y la guarda en la gráfica; desde la segunda ya no la calcula. El cuadro que sigue se abre antes de que haga falta.
- «Medir este aparato»: prueba si los modelos corren más rápido con la gráfica (WebGPU) o con varios núcleos, y se queda con lo más rápido que dé lo mismo. Si gana la gráfica, también leen con ella qué es cada cosa y la profundidad; antes de creerle, comparan un cuadro con el procesador. La primera vez que corre Tikún, si nadie lo ha probado, lo prueba la app sola en unos segundos. Hace una carta de zonas en video y la vuelve a leer, para saber si el aparato enseña los videos igual que la mesa. Junta un reporte de lo que tarda cada paso, lo que falló y qué se le movió a lo que propuso Tikún, en puros números: sin nombres de tomas, lugares ni imágenes.
- El color sigue la mirada: lejos del protagonista el color se va perdiendo poco a poco, en lineal y sin tocar la luz, como en las pinturas.
- Trabaja por proyectos, como DaVinci: las tomas se quedan donde están, en Archivos, y la app solo guarda el proyecto (recetas, cuadro y miniaturas), sin copiar video. Cada proyecto se puede exportar e importar como archivo `.tiferet`. Al volver a abrirlo, eliges la carpeta de las tomas y se enlazan todas de una vez. El color de una toma se puede llevar a las demás del proyecto; la luz de cada una se queda como está.

## Toca una cosa

En la pestaña Zonas, toca cualquier cosa de la imagen: una línea de oro le da la vuelta por su forma real y su luz queda en el panel. Al moverla nace como capa y la sigue en toda la toma. En la lista, cada capa enseña qué parte de la imagen toca, cuánta luz le da y, con una gota, si también cambia su color. Otro toque en el mismo lugar toma lo que la contiene: la taza, la mesa, ese lado del cuarto. Tocar una cara escoge la luz de esa cara, con la forma de su piel.

La luz va con el dedo: se desliza sobre la cosa hacia arriba y sube, hacia abajo y baja; mientras tanto, nada queda encima de la imagen. En la regla de zonas, una marca dice en cuál está; al jalarla a otra zona, la mesa pone los stops que faltan. Con el dedo quieto sobre la imagen se ve sin las zonas, con la misma exposición.

Si lo que se tocó tiene caras (una caja, una pared con su esquina), el letrero también ofrece solo esa cara. Cuál es lo dice la geometría de la profundidad; dónde termina, la imagen.

## La lámpara

Una luz que se pone con el dedo, en «Añadir». Alumbra la escena como lo haría una de verdad: cada superficie la recibe según hacia dónde mira y qué tan cerca está, se apaga con la distancia y va con ese lugar en toda la toma, aunque la cámara camine. «Separación» la despega de la superficie y «Alcance» dice hasta dónde llega; bajo cero, quita luz. El punto tocado recibe lo que se le pidió, y del otro lado de una esquina casi nada. No hace sombras.

## El obturador

A pleno sol y sin filtro ND, el teléfono graba a 1/500 o a 1/2000, y el movimiento sale cortado. Tiferet vuelve a abrir el obturador hasta donde se pida: 180° son 1/48 a 24 cuadros.

- **No se adivina cuánto.** La velocidad la trae la toma. Si estuvo abierta *ta* y se quiere *T*, el barrido que falta mide √(T² − ta²): por eso 1/500 y 1/2000 quedan igual, y a una de 1/48 no se le agrega nada.
- **Cada cosa con su camino.** Con el cuadro de antes y el de después se saca qué se mueve junto (una persona, un coche, el piso, el fondo), por qué camino, en curva, y quién va adelante de quién. Luego se abre el obturador y todo pasa junto, cada cosa completa y con su orilla. Lo que un cuadro no alcanza a ver se toma del vecino donde sí se veía, así que aguanta postes, ramas y letreros que cruzan el cuadro en dos o tres pasos, y una reja con algo corriendo atrás, aunque sea de alambre.
- **Lo chico y rápido.** Una chispa, una gota, un papelito o un pájaro son un punto en cada cuadro, lejos uno del otro. Se buscan aparte y cada uno deja su propia raya.
- **Si la luz ya está, se suma.** Una toma a 120 cuadros con 1/120, o a 60 con 1/60, tiene el obturador abierto todo el tiempo: cada cuadro que sale es la suma de los que le tocan, y no hay nada que calcular.
- **En su lugar.** Va en luz lineal, después de estabilizar y del dodge & burn (cada cosa se barre con la luz que se le puso) y antes de la óptica, la halación, el grano y la copia.
- **De 60 a 24.** Cada cuadro se arma en su momento exacto con los de la toma que lo rodean, sin repetir ni saltarse ninguno, y el audio queda en su lugar.
- **Abre y cierra suave**, si se quiere: un obturador de verdad abre y cierra de golpe; aquí la luz puede entrar y salir poco a poco.

En doce escenas con respuesta exacta, por donde pasa lo rápido, el error baja de 5.0 a 0.3. Con algo corriendo atrás de una reja (barrotes gruesos y delgados, tablas, malla de alambre) baja de 5.2 a 1.0; la versión anterior lo dejaba en 2.8. Con tomas de verdad a 240 cuadros, donde cinco cuadros juntos son la exposición exacta de 1/48, baja de 5.4 a 1.6. La cuenta, los pasos y el examen están en `codigo/obturador`.

## La orilla

Para dar luz no basta con seguir una cosa: hay que saber dónde termina. Ariadna dice cuál es, y EdgeTAM la recorta en lecturas repartidas por toda la toma. Las mejores se quedan en su memoria y con ellas corta las demás, así la gorra que faltó en una sale de las otras. Las lecturas se ponen de acuerdo siguiendo el camino de cada punto, y entre una y otra la orilla viaja con el movimiento, medido de cuadro en cuadro.

Un grupo (unas botellas, una mesa puesta) no cabe en una sola pregunta: se reparte cosa por cosa en la lectura donde mejor se deja, y de ahí cada una viaja a las demás con el movimiento y se vuelve a cortar.

La pared, el piso y la profundidad terminan justo donde empieza lo de adelante: cada lado de la orilla se filtra por su cuenta, sin tomar nada del otro, aunque los dos se parezcan (una túnica blanca en sombra frente a una pared clara). La luz de un rostro termina en la silueta de la persona, para que la pared de atrás no se prenda con él. Donde la imagen no tiene orilla, el corte se desvanece. Y lo que tiene luz propia y resplandor, como un neón, no se corta en seco: baja como si se le bajara al dimmer.

Lo que no se recorta (una pared, un edificio, los árboles) termina donde la profundidad brinca: ahí hay aire y la luz no lo cruza. Tikún calcula esa profundidad solo, al final y por detrás. En 359 puntos de orilla de tres tomas, la luz que se regaba a 12 px del otro lado bajó de 14 % a 1.4 %.

Al final pasa **la navaja**, un modelo propio y chico (260 mil números, 0.5 MB). Ve la imagen y cada máscara, y lleva la orilla a la que se ve; donde no hay orilla, la deja desvanecida. Aprendió con fotos y videos públicos: cosas puestas sobre otra foto, enfocadas, desenfocadas y movidas, donde se sabe exacto dónde va la orilla; pelo de verdad, con su transparencia; y cosas en movimiento, con el recorte de hace un instante. También aprendió qué no es un hueco: la sombra de un ojo, una estampa, la franja bordada de una túnica. En fotos que nunca vio, la mitad de las orillas pasa de quedar a 5.5 puntos (de 960) de la buena a 2.3; en cosas puestas sobre otra foto, de 4.8 a 1.4. Y en cada cuadro, donde la luz cambia de golpe, cada punto toma la de sus vecinos del mismo color: entre dos máscaras no queda ninguna raya.

Una pared, un techo y un piso son **planos**, y la luz de cada uno cae solo en él: lo que está enfrente (una estola, un micrófono, una vela) no se la lleva, y la pared que se alcanza a ver entre dos personas, o por unos lentes, sí. Si la capa se acaba a media pared lisa, la luz se va desvaneciendo.

Un cabello es más delgado que cualquier máscara. Donde lo de atrás se asoma **por entre el pelo**, cada punto es una mezcla de los dos. Cuánto hay de cada uno lo dicen la máscara y el color, y a cada quien se le cree según lo que se puede equivocar: un pelo güero frente a una pared beige casi no dice nada; uno negro frente a una blanca lo dice todo. Y las dos luces se juntan como luz, no como stops: ahí nacía la rayita clara alrededor de la cabeza. En 24 personas que nunca vio, la parte de esa orilla donde el error se nota bajó de 14.6 a 10.3 %.

El hueco entre un brazo y el cuerpo es muy angosto para la profundidad. Ahí la luz de lo de atrás pasa de punto en punto por los de su mismo color, hasta la punta.

Cuando una capa es solo una parte de algo (la falda de una estatua), por fuera termina en la orilla de la estatua y por dentro pasa suave de una parte a otra. Y la luz de una cosa que tiene otras adentro (la pared con su letrero) no cae en las que ya tienen la suya.

En una toma con gente del mismo uniforme que se cruza, comparada con 15 siluetas dibujadas a mano, la luz que todavía queda a 12 px de la orilla (en 960) bajó de 27 % a 11 %, y el error de la orilla, a menos de la mitad.

La profundidad de toda la toma se resuelve junta, anclada a lo que no se mueve: una pared se queda a la misma distancia aunque alguien entre o la cámara camine. En la peor toma de prueba, una capa de medio stop que pesa por la distancia brincaba completa sobre la misma pared; ahora se mueve 0.03 stops.

**El revisor.** Un colorista revisa su dodge & burn en el mapa, no en la imagen: ahí un hueco tapado o un recorte corrido se nota luego luego. Cuando todo está terminado, la app mira así cada lectura de la toma, el mapa junto a la imagen, de dos maneras. Una es una regla: en lo liso (una pared, el cielo) la luz no puede brincar de golpe, así que un pedazo chico con otra luz es un hueco o una mancha. La otra es una red chica que aprendió con mapas descompuestos a propósito; se le pregunta lo mismo de cuatro maneras (en espejo, con la luz al revés, a otro tamaño) y solo cuenta lo que contesta igual en todas. Lo que marcan se arregla en la máscara de quien lleva esa luz, y se vuelve a ver: si no quedó mejor, se queda como estaba y el panel dice en qué cuadro conviene ver. No opina del gusto y no lo ve todo: ayuda al ojo, no lo sustituye.

## Tikún: cada cosa con su luz

Es el dodge & burn de Tiferet. En vez de dibujar ventanas, separa la toma en sus partes (la mesa, el coche, el cielo, con su forma real), decide cuánta luz le toca a cada una y la sigue cuadro por cuadro. Todo se suma en un solo mapa de luz, en stops y en lineal, que se pega a los bordes de la imagen. No hay curva: la curva la pone la copia.

Una capa, o la exposición, puede cambiar a lo largo de la toma: en «Movimiento», cada cuadro donde se mueve la luz queda como una clave, y va de una a otra despacio.

Puesta a mano, la capa «Luz desde la fuente» cae desde lo que alumbra a la toma (una ventana, una lámpara, una pantalla o el sol), se apaga con la distancia como la de una lámpara y la sigue cuadro por cuadro.

La luz de un rostro va con la persona: se busca en toda la toma y, donde la cara queda chica o de perfil, se vuelve a mirar de cerca a la resolución original. Donde de veras no se ve, su luz se va suave y regresa con ella. Y va en la piel, con la forma de la cara: ni la gorra ni la ropa ni lo de atrás se prenden con ella, y una barba o un pelo negros se quedan negros.

En 6,725 pinturas con gente, lo que queda detrás de la figura va más oscuro que su piel en 87 de cada 100. Cuando en una toma no es así, Tikún lo dice y deja una capa apagada, «Lo de atrás», con cuánto bajarlo: prenderla es decisión de quien etalona. Qué está atrás lo dice la profundidad, no qué es cada cosa.

Lo mismo pasa con todo lo que entra y sale de cuadro, y con lo que algo tapa. Quien reconoce cada cosa de un cuadro a otro es **Ariadna**, un modelo propio y chico (396 mil números, 1.6 MB) hecho solo para eso. Si alguien pasa por delante, la luz no se le pega. Si la cosa se esconde, su luz se va con lo que se le ve y regresa cuando vuelve. Y entre dos con el mismo uniforme, se queda con quien se escogió. Una elipse puesta a mano se cuida igual: lo que cruza por delante se recorta de ella con su propia forma.

Ariadna aprendió con 1,136 tomas armadas a propósito para complicarle la vida: algo que cruza o se queda enfrente, otra igual que pasa junto, un poste pegado al lente, salir y regresar, barridos, cambios de luz y de foco. En 1,529 cosas de videos que nunca vio, su máscara coincide con la verdadera 66 % (la forma anterior de seguir, 42 %) y, mientras algo tapa a la cosa, la luz que cae en otra es 4 % (antes 25 %). En una toma de prueba con cuatro personas del mismo uniforme que se tocan y se cruzan, la luz cubre el 91 % de la que se escogió (antes el 46 %).

Cuánta luz va en cada parte lo dice un modelo propio, el Pintor (1.7 millones de números, 7 MB), que corre en el aparato junto con las reglas de zonas. Aprendió con 8,500 pinturas y fotografías de dominio público de museos: a cada una se le quitó la intención de la luz, para dejarla como la habría encontrado una cámara, y él aprendió a devolvérsela. En 16 obras que nunca vio devuelve en promedio el 57 % de la luz que se les movió; las reglas de zonas solas, el 21 %.

El nombre viene de la cábala de Luria: la luz rompió las vasijas que la recibían y quedó regada; tikún es devolver cada luz a su vasija. Aquí la vasija es la forma de cada cosa.

## Instalar en el iPhone

1. Abre **https://rubaal111.github.io/tiferet/** en Safari.
2. Toca Compartir y luego **Agregar a inicio**, con **Abrir como app web** activado (si no, salen las barras de Safari).
3. Ábrela desde su ícono. La primera vez pide la copia: elige desde Archivos el archivo de película (`.tiferetfx`) o un LUT `.cube`. Se queda guardado en el aparato.
4. La primera vez que uses profundidad, caras o selección, con Wi‑Fi, baja los modelos (unos 130 MB) y los guarda. Después ya no necesita internet.

## Lo que no viene aquí

Ni el archivo de película (`.tiferetfx`), ni ningún LUT, ni tomas: la app los pide y los guarda solo en tu aparato. El código de la copia, el color, la halación y el grano sí viene; sus números y sus tablas, no. Sin el archivo, esos controles quedan apagados y la imagen se ve con el LUT que cargues.

## El nombre y la marca

Tiferet es la sexta sefirá del Árbol de la Vida: la belleza y la armonía, el centro que equilibra a Chesed (lo que da) y Gevurah (lo que contiene), como el dodge y el burn. Es la sefirá del sol; en la escala de Adams su lugar es la Zona V, el gris medio que rodea la imagen en la app.

La marca es Saturno visto desde su polo, y es una sola línea. Nace en el centro, hace el hexágono que el planeta de veras tiene ahí, se abre en el globo, sigue por los anillos y graba el nombre, sin cortarse nunca. Su grueso es la luz: donde se ensancha hay luz, donde adelgaza hay sombra, y no lleva un solo contorno. Así grabó Claude Mellan el rostro del Velo de la Verónica en 1649, y así trabaja la app: no dibuja bordes, reparte luz. En la pantalla de inicio la línea corre sin fin y el dedo mueve la luz.

Saturno es Cronos, el tiempo, y en la alquimia el plomo que se hace oro, como el log gris que se vuelve copia: en la sombra la línea es de plomo; donde pega la luz, de oro. Seis lados tiene el hexágono de su polo, y sexta es Tiferet. La interfaz lleva grises que son zonas de la copia y espacios 3·5·8·13·21·34·55; las zonas van numeradas en romanas de inscripción.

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
| La navaja y el revisor (propios; aprendieron con fotos de Flickr de licencia CC BY 2.0, listadas en `codigo/navaja/FOTOS.csv`, con videos de [SA‑V](https://ai.meta.com/datasets/segment-anything-video/), de Meta, CC BY 4.0, y con EdgeTAM de maestro) | llevar cada orilla a la que se ve en la imagen; ver si el mapa de luz quedó limpio | GPL‑3.0 o posterior, como la app |
| Balance (propio; aprendió con [SimpleCube++](https://github.com/Visillect/CubePlusPlus), CC BY 4.0) | de qué color es la luz | GPL‑3.0 o posterior, como la app |
| Protagonista (propio; aprendió a dónde mira la gente con [SALICON](https://salicon.net), CC BY 4.0, sobre 700 fotos de COCO con licencia CC BY 2.0, listadas en `codigo/mirada/FOTOS_SALICON.csv`) | quién manda en la toma (en prueba) | GPL‑3.0 o posterior, como la app |
| Dispersión del lente: lo que midieron Ritt y otros, [*Sensors* 2020](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC7663958/) | el bloom «Lente» | CC BY 4.0 |
| [EdgeTAM](https://github.com/facebookresearch/EdgeTAM) | recortar cada cosa y seleccionar con toques | Apache‑2.0 |
| [YuNet](https://github.com/opencv/opencv_zoo) | caras | MIT |
| [MediaPipe Selfie Multiclass](https://github.com/google-ai-edge/mediapipe) | la forma de la cara: qué es piel, pelo, ropa o fondo | Apache‑2.0 |
| [ONNX Runtime Web](https://github.com/microsoft/onnxruntime) 1.31.1 | motor de los modelos | MIT |
| [TurboRes](https://github.com/Vanilagy/turbores) | leer ProRes | MPL‑2.0 |
| Codificador de ProRes (propio, en `codigo/prores`, escrito con la norma SMPTE RDD 36:2022) | escribir ProRes | GPL‑3.0 o posterior, como la app |
| Movimiento de cuadro en cuadro (propio, en `codigo/fino`: Lucas‑Kanade en pirámide) | que la orilla viaje con la cosa | GPL‑3.0 o posterior, como la app |
| Hanken Grotesk, Marcellus | letra | SIL OFL 1.1 |

Apple ProRes es una marca de Apple Inc. El codificador de Tiferet es independiente y no está certificado por Apple.

Los modelos van convertidos a ONNX y cuantizados a 8 bits; el `LEEME.txt` de cada carpeta dice qué se cambió.
