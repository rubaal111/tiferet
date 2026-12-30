# El obturador

Una toma grabada a 1/500 o a 1/2000 se convierte en la que habría salido a 1/48. No se le pone un desenfoque: se abre el obturador.

## La cuenta

El tiempo se mide en cuadros: a 24 por segundo, 1/48 es 0.5 (180°) y 1/500 es 0.048. Si la toma ya estuvo abierta `ta` y se quiere `T`, el barrido que falta mide `√(T² − ta²)`: así lo que sale tiene la misma extensión que una exposición de `T`. Por eso 1/500 y 1/2000 dan lo mismo, y a una toma de 1/48 no se le agrega nada. La velocidad la trae la ficha de la cámara.

## Los pasos

Todo en luz lineal y después del dodge & burn, así que cada cosa se barre con la luz que se le puso. Se trabaja con tres cuadros: el de antes, el de en medio y el de después.

1. **Cómo se mueve cada punto** (`grueso`, `afina`). De chico a grande, cada uno prueba el movimiento de sus vecinos, el que tenía hacia el otro lado, el de toda la imagen y uno corregido, y se queda con el que mejor explica lo que ve. Con los dos lados sale el camino curvo: `via(s) = (F1 − F0)/2·s + (F1 + F0)/2·s²`.
2. **Qué se mueve junto** (`modos`, `explica`, `busca`). Un punto suelto se equivoca justo donde más se nota: en una rama, en la orilla, en lo que pasa rapidísimo. Por eso se buscan las *hojas*: pocos movimientos lisos (una persona, un coche, el piso, el fondo) que entre todos explican la imagen. Se proponen cientos, se miden en la imagen y se comparan con movimientos inventados: el que atina tanto como uno inventado no sirve de prueba. Lo que ninguna explica se busca aparte, en todas direcciones.
3. **De quién es cada punto** (`cuesta`, `dosLados`, `sabe`, `corre`, `escoge`, `parejo`). Se compara cada punto con lo que habría en los otros dos cuadros si fuera de cada hoja. Lo que cambia por puro ruido no cuenta (el ruido se mide en la misma toma). Si de un lado se sale del cuadro o lo tapa algo que va más cerca, de ese lado no se sabe nada, y decide lo que sí se sabe alrededor. Una coincidencia vale tanto como de raro sea el punto. Una mota de otra cosa, mientras más chica, más claro lo tiene que tener (`motas`). Con lo angosto es al revés: a un barrote o a una rama le pasa por encima lo que se sabe de alrededor. Si a los dos lados le atina a una hoja más lenta, es angosto a lo largo del camino y sigue de largo, del mismo color, se le devuelve a esa hoja, con todo y su orilla (`delgado`). Y un alambre es más delgado que un punto del mapa en el que se hace esta cuenta: su punto trae mezclado lo que pasa atrás y no se parece a nada. Pero los tres cuadros traen la misma mezcla de alambre con lo de atrás distinto, `c = a·f + (1 − a)·g`, y `g` se ve a los dos lados. De ahí salen cuánto tapa (`a`) y de qué color es (`f`); si con eso los tres cuadros cuadran, y así en fila, es alambre (`hilo`, `linea`). Primero se cuenta si de veras hay una reja (`censo`); si no, no se toca nada. Y a tamaño completo cada punto se va con el alambre o con lo de atrás según a cuál color se parece más (`nombra`). Y lo que ninguna hoja explica bien (un pie que gira, una tela que se dobla, una misma superficie que quedó partida en pedazos que van distinto) va suelto, con el movimiento de cada punto (`libre`). A lo rápido no se le hace: ahí el punto por punto no atina.
4. **Cada hoja, a su velocidad exacta** (`ajusta`, `funde`, `amansa`, `encima`). Se corrige nudo por nudo con los puntos que son suyos; dos que van casi igual se vuelven una. Donde sus puntos dicen poco, se queda con la forma pareja de la hoja.
5. **Quién va adelante** (`choca`, `parejas`, `tipo`, `juntos`). Al que lo tapan, va atrás. Si entre dos cosas casi siempre tapa la misma, así va en todo el cuadro. Hay un caso en que nadie dice nada: cuando lo que pasa avanza justo de un barrote al que sigue, en los tres cuadros se tapa lo mismo. Ahí se pregunta al revés (`debia`): algo grande que pasa por este punto entre un cuadro y el otro tendría que taparlo en el de junto; si se sigue viendo, es que va adelante. Y entre dos que van juntas, el orden se acuerda con los renglones de arriba y de abajo, para que no brinque de un cuadrito a otro (`alcance`). Algo se vuelve otra capa solo si se aparta del fondo lo suficiente para que se note en el barrido; lo que apenas se aparta se queda en el fondo, con su propio movimiento. Lo quieto que tapa a lo que pasa atrás (una reja, un mueble) tiene que ser una cosa entera, y va exactamente como el fondo: así entre los dos no queda costura.
6. **El fondo completo** (`pega`, `placa`, `jalado`, `recorta`). Primero, su movimiento exacto en cada lugar. Lo que algo tapa se toma del vecino donde sí se veía. Si nadie lo vio, de los lados, a lo largo del camino de lo que lo tapa: ahí todo se barre en ese sentido, y lo que sigue por el mismo renglón es lo que más se le parece; y pegado a la orilla empieza igual que lo que sí se ve, para que no quede una rayita. Cada cosa sale con su recorte suave.
7. **Abrir** (`abre`). Para cada punto de la pantalla y cada momento: de lo que puede pasar por aquí, ¿qué punto, moviéndose como se mueve él, cae en este lugar? De lo de más adelante a lo de más atrás, y al final el fondo. Lo que pasa tapado por algo angosto y nadie alcanzó a ver toma lo que esa misma cosa deja en ese lugar el resto del tiempo.
8. **Lo chico y rápido** (`chispas.js`). Una chispa, una gota, un papelito o un pájaro no alcanzan a ser hoja: son un punto en cada cuadro, lejos uno del otro. Se buscan aparte. Siguiendo a las hojas se enciman los tres cuadros, y lo que resalta en uno y no está en los otros dos es candidato. Tres manchas parecidas, a paso parejo, una en cada cuadro, son una chispa solo si eso es mucho más creíble que una casualidad: cuenta cuántas manchas parecidas hay alrededor, si las de junto van parecido y si a todas las jala lo mismo. Lo dudoso se queda como se grabó. Cada una se quita de la imagen y deja su propia raya.
9. **Peinar** (`peina2`). Del ruido de la cámara, después del barrido, solo quedan rayitas a lo largo del movimiento; se quitan a lo ancho, con un umbral del tamaño del ruido.

**De 60 a 24.** Cada cuadro que sale se arma en su momento exacto: los cuadros de la toma que lo rodean ponen, cada uno, el pedazo de tiempo que les toca (± medio cuadro). Ninguno se repite ni se salta.

**Abrir y cerrar suave.** Un obturador abre y cierra de golpe. Aquí la luz puede entrar y salir poco a poco: la forma es un trapecio que, al tope, llega a ser un triángulo.

## Cuando ya está toda la luz

Una toma a 120 cuadros con 1/120, o a 60 con 1/60, tiene el obturador abierto todo el tiempo. Ahí no hay nada que calcular: cada cuadro que sale es la suma de los que le tocan, cada uno con lo que pone de tiempo. Como no se supone nada, no hay nada que pueda salir mal.

## Por turnos

En un teléfono la gráfica es de todos: si una app la acapara, la pantalla se traba y el sistema puede cortarle el trabajo. En Safari, un solo trabajo que falla basta para que la página pierda la gráfica hasta que se cierra la app. Por eso, en `index.html`, los pasos son generadores: cada turno dura unos milisegundos (9 en la vista, 14 al salir), hay a lo mucho dos mandados y no sale otro hasta que la gráfica avisa que va acabando (`fenceSync`). Cada paso trae lo que cuesta, y de lo que tarda en cada aparato se aprende de qué tamaño puede ser el siguiente pedazo. Partido o de un jalón, la imagen es la misma, bit por bit.

## El examen

Escenas armadas con fotos, en luz lineal y expuestas de veras, así que hay una respuesta exacta: un poste que tapa a quien camina, dos que se cruzan, aspas, un paneo, un avance, una placa lisa, una mano con la cámara temblando, pelo, chispas, un camión que entra, un coche detrás de una reja y un cuadro en calma. Llevan el ruido de una cámara. Error en % del tono de pantalla:

| | por donde pasa lo rápido |
|---|---|
| como se grabó | 5.01 |
| tres cuadros promediados | 4.86 |
| punto por punto (1.18) | 1.76 |
| por hojas (1.19) | 0.53 |
| con lo chico y rápido aparte y lo angosto cuidado (1.20) | 0.32 |

Las rejas van aparte, porque cada una engaña distinto. Error por donde pasa lo rápido. Con las trece primeras se afinó; las cuatro últimas se midieron una sola vez, al final:

| algo corre atrás de una reja | como se grabó | 1.19 | 1.20 |
|---|---|---|---|
| un coche, barrotes medianos, 24 cuadros a 1/500 | 6.26 | 4.77 | 0.52 |
| lo mismo a 60 cuadros (avanza justo un barrote por cuadro) | 6.26 | 5.35 | 1.55 |
| lo mismo a 120 cuadros y 1/240 | 5.30 | 0.80 | 0.66 |
| una persona, barrotes delgados y negros | 2.99 | 2.66 | 0.62 |
| un camión, barrotes gruesos | 3.68 | 4.14 | 0.61 |
| una persona, tablas de madera | 5.63 | 0.76 | 0.61 |
| un coche más lento, barrotes medianos | 5.69 | 1.07 | 1.50 |
| una persona, barrotes muy delgados y claros | 2.96 | 1.30 | 0.57 |
| un coche, malla de alambre | 6.27 | 5.11 | 1.40 |
| una persona, malla fina y oscura | 5.61 | 1.35 | 1.17 |
| un camión, barrotes oxidados | 3.32 | 0.67 | 0.58 |
| un coche a 1/2000, barrotes blancos | 7.40 | 6.33 | 2.03 |
| una persona, y la cámara se mueve tantito | 4.67 | 1.20 | 0.69 |
| **media de estas trece** | **5.08** | **2.73** | **0.96** |
| un camión, malla oxidada | 3.09 | 3.20 | 0.67 |
| una persona a 1/1000, barrotes blancos muy delgados | 4.52 | 2.50 | 1.19 |
| un coche, barrotes verdes | 6.69 | 1.64 | 0.57 |
| una persona, malla, y la cámara en mano | 8.27 | 4.69 | 2.29 |
| **media de las cuatro últimas** | **5.64** | **3.01** | **1.18** |

Y con tomas de verdad: 33 momentos de [GOPRO_Large](https://seungjunnah.github.io/Datasets/gopro) (Seungjun Nah, CC BY 4.0), grabados a 240 cuadros con cámara en mano. Cinco cuadros seguidos juntos son la exposición exacta de 1/48; el proceso solo ve el de en medio y dos vecinos a 1/24 de segundo.

| | donde más se mueve |
|---|---|
| como se grabó | 5.37 |
| punto por punto (1.18) | 1.57 |
| por hojas (1.19) | 1.57 |
| 1.20 | 1.57 |

Son tomas de gente caminando, con movimiento de lento a mediano: ahí los dos caminos quedan igual de cerca, y el nuevo deja menos marcas (por cuadritos de 24 puntos, 106 mejoran y 38 empeoran de forma visible). La diferencia está en lo que cruza el cuadro en dos o tres pasos. La 1.20 queda igual en estas tomas: no traen chispas ni rejas.

Lo que nadie grabó entre un cuadro y el siguiente no se puede saber. Con más cuadros por segundo hay menos que suponer.

## Qué hay aquí

`obturador.c` y `obturador.py` son la primera versión (pasos 1, 5 y 7, punto por punto, sin hojas), en C, y `examen.py` su examen. La que corre en la app, por hojas, está en `index.html`, en WebGL2. Las fotos de las escenas están en `FOTOS.csv` y en `../navaja/FOTOS.csv`.

```
gcc -O3 -march=native -ffast-math -fopenmp -shared -fPIC obturador.c -o libobturador.so -lm
python3 examen.py fondos/ recortes/ 12
```

Los recortes son PNG con transparencia. Las fotos son de Flickr, con licencia CC BY 2.0.
