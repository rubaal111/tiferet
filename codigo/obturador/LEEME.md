# El obturador

Una toma grabada a 1/500 o a 1/2000 se convierte en la que habría salido a 1/48. No se le pone un desenfoque: se abre el obturador.

## La cuenta

El tiempo se mide en cuadros: a 24 por segundo, 1/48 es 0.5 (180°) y 1/500 es 0.048. Si la toma ya estuvo abierta `ta` y se quiere `T`, el barrido que falta mide `√(T² − ta²)`: así lo que sale tiene la misma extensión que una exposición de `T`. Por eso 1/500 y 1/2000 dan lo mismo, y a una toma de 1/48 no se le agrega nada. La velocidad la trae la ficha de la cámara.

## Los pasos

1. **tono**: los tres cuadros (el de antes, el de en medio y el de después) como los ve el ojo, en chico.
2. **grueso** y **afina**: a dónde va cada punto. De chico a grande, cada uno prueba el movimiento de sus vecinos, el que tenía hacia el otro lado, el de toda la imagen y uno corregido, y se queda con el que mejor explica lo que ve. Con los dos lados sale el camino curvo: `via(s) = (F1 − F0)/2·s + (F1 + F0)/2·s²`.
3. **orden**: quién va adelante. Al que lo tapan, va atrás.
4. **lleno** y **orilla**: a tamaño completo; los puntos mezclados de la orilla se van con lo de adelante.
5. **reparte**: quién cae en cada lugar en cada momento (ocho momentos, y los de los cuadros vecinos).
6. **fondo**: cómo se mueve lo que hay detrás, también donde está tapado.
7. **recoge**: para cada punto de la pantalla y cada momento, la luz que habría pasado: primero lo de adelante, luego lo propio, luego lo de atrás, y si el cuadro no alcanza a verlo, el vecino donde sí se veía.
8. **peina**: del ruido de la cámara, después del barrido, solo quedan rayitas a lo largo del movimiento; se quitan a lo ancho, con un umbral del tamaño del ruido.

Todo en luz lineal y después del dodge & burn, así que cada cosa se barre con la luz que se le puso.

**De 60 a 24.** Cada cuadro que sale se arma en su momento exacto: los cuadros de la toma que lo rodean ponen, cada uno, el pedazo de tiempo que les toca (± medio cuadro). Ninguno se repite ni se salta.

**Abrir y cerrar suave.** Un obturador abre y cierra de golpe. Aquí la luz puede entrar y salir poco a poco: la forma es un trapecio que, al tope, llega a ser un triángulo.

## Por turnos

En un teléfono la gráfica es de todos: si una app la acapara, la pantalla se traba y el sistema puede cortarle el trabajo. En Safari, un solo trabajo que falla basta para que la página pierda la gráfica hasta que se cierra la app. Por eso, en `index.html`, los pasos son generadores: cada turno dura unos milisegundos (9 en la vista, 14 al salir), hay a lo mucho dos mandados y no sale otro hasta que la gráfica avisa que va acabando (`fenceSync`). Cada paso trae lo que cuesta, y de lo que tarda en cada aparato se aprende de qué tamaño puede ser el siguiente pedazo. Partido o de un jalón, la imagen es la misma, bit por bit.

## El examen

`examen.py` mueve recortes de fotos sobre otra foto, en luz lineal, y expone de veras: así hay una respuesta exacta. Error en % del tono de pantalla, junto a las orillas que se mueven (cosas que cruzan rápido frente a un fondo con detalle):

| | orillas | todo el cuadro |
|---|---|---|
| como se grabó, a 1/500 | 3.56 | 1.04 |
| un solo vector por punto, siguiendo su propia línea (lo usual) | 1.83 | 0.39 |
| este proceso, de una toma de 24 | 0.76 | 0.20 |
| este proceso, de una de 60 | 0.46 a 0.62 | 0.15 a 0.18 |

Y con tomas de verdad: 33 momentos de [GOPRO_Large](https://seungjunnah.github.io/Datasets/gopro) (Seungjun Nah, CC BY 4.0), grabados a 240 cuadros con cámara en mano. Cinco cuadros seguidos juntos son la exposición exacta de 1/48; el proceso solo ve el de en medio y dos vecinos a 1/24 de segundo:

| | donde más se mueve | todo el cuadro |
|---|---|---|
| un cuadro solo | 5.37 | 1.59 |
| este proceso | 1.54 | 0.62 |

Casi todo lo que falta ahí es temblor de la mano adentro de la exposición. Es el límite: lo que nadie grabó entre un cuadro y el siguiente no se puede saber. Con más cuadros por segundo hay menos que suponer.

## Usarlo

```
gcc -O3 -march=native -ffast-math -fopenmp -shared -fPIC obturador.c -o libobturador.so -lm
python3 examen.py fondos/ recortes/ 12
```

Los recortes son PNG con transparencia. Los números de arriba salen de las fotos de `codigo/navaja/FOTOS.csv` (CC BY 2.0). La versión que corre en la app es la misma, en WebGL2, dentro de `index.html`.
