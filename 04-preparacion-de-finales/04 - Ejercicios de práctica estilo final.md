	****# Ejercicios de práctica — estilo final (inspirados en `Ejercicios Finales.md` y `finales.md`)

*Estos ejercicios están armados para practicar exactamente los mismos patrones que aparecen en los finales reales de la cátedra: TADs con constructor + operaciones sobre una tupla, un TAD tipo "máquina" con recetas/ingredientes, algoritmos voraces con criterio de selección, un TAD con truco de eficiencia (arreglo circular), backtracking con múltiples restricciones, backtracking combinado con programación dinámica, y lectura/análisis de código con punteros. Se dan solo los enunciados — resolvelos vos y después, si querés, los revisamos juntos.*

---

## Ejercicio 1 (TADs) — `ReservaDeCanje`

Una aerolínea maneja una **Reserva de Canje** que permite convertir **Puntos** de fidelidad en **Millas** de viajero frecuente y viceversa, respetando una **tasa de conversión** fija. Por ejemplo, si la tasa es 100 (100 puntos = 1 milla), y la reserva contiene 5000 puntos, debe contener también exactamente 50 millas.

Una persona puede **depositar** en la reserva, agregando puntos y millas juntos, siempre respetando la tasa (por ejemplo, depositar 200 puntos y 2 millas si la tasa es 100). También puede **canjear puntos por millas**: entrega una cantidad de puntos y recibe la cantidad de millas correspondiente según la tasa, siempre que la reserva tenga millas suficientes para entregar. Y de forma análoga, puede **canjear millas por puntos**.

Adicionalmente, cada vez que se canjea (en cualquier sentido), la reserva cobra una **comisión fija** de puntos (un natural conocido al crear la reserva) que se descuenta de lo que recibe la persona, y esos puntos de comisión quedan **retenidos** en la reserva (no se pueden volver a canjear).

Se pide:

- **(a)** Especificar el TAD `ReservaDeCanje`, indicando el constructor (que recibe la tasa de conversión y la comisión fija) y todas las operaciones necesarias: depositar, canjear en ambos sentidos, y consultar puntos disponibles, millas disponibles, tasa, comisión y puntos retenidos por comisiones. Indicar claramente las pre-condiciones de cada operación.
- **(b)** Implementar el TAD `ReservaDeCanje` utilizando una tupla con naturales (**no se deben utilizar punteros**; el uso innecesario de punteros o de variables polimórficas resta puntaje).
- **(c)** Usando las operaciones del TAD (sin acceder a la representación interna), implementar un procedimiento `canje_doble` que reciba dos reservas `r1` y `r2` con la misma tasa, una cantidad de puntos, y canjee esos puntos por millas en `r1`, y esas millas resultantes las vuelva a canjear por puntos en `r2`, devolviendo la cantidad final de puntos obtenida.

---

## Ejercicio 2 (TADs) — `MáquinaDeSmoothies`

Diseñaste el software de una máquina expendedora de **smoothies**. La máquina ofrece cuatro recetas fijas:

- **Smoothie Verde**: 150 ml de jugo de naranja, 100 g de espinaca y 20 g de miel.
- **Smoothie Tropical**: 150 ml de jugo de naranja, 100 g de banana y 50 g de hielo.
- **Smoothie Proteico**: 200 ml de leche, 50 g de banana y 30 g de proteína en polvo.
- **Smoothie Detox**: 100 ml de jugo de naranja, 100 g de espinaca y 50 g de hielo.

La máquina debe soportar crear una máquina vacía, agregar una cantidad de cada ingrediente (jugo de naranja, espinaca, banana, hielo, leche, proteína, miel) a una máquina existente, y consultar cuánto queda de cada ingrediente. Además debe poder **servir** cada una de las cuatro recetas, operación que solo puede ejecutarse si hay ingredientes suficientes, y que al ejecutarse descuenta los ingredientes usados.

Se pide:

- **(a)** Especificar el TAD `MáquinaDeSmoothies` en el lenguaje de especificación de la materia, indicando constructores y operaciones con sus tipos. Usar procedimientos para las operaciones que modifican la máquina.
- **(b)** Implementar el TAD utilizando una tupla con naturales para cada ingrediente (**no usar punteros**).
- **(c)** El dueño del local sabe cuántos smoothies de cada tipo se venden por día. Implementar, usando exclusivamente las operaciones del TAD (sin acceder a la tupla directamente), un procedimiento `reponer_stock` que reciba una máquina y la cantidad diaria estimada de cada receta, y agregue exactamente los ingredientes necesarios para poder servir esa demanda sin que se agote ninguno.

---

## Ejercicio 3 (Algoritmos voraces) — Riego de un vivero

Trabajás en un vivero con $n$ días disponibles antes de que empiece la temporada de lluvias. Tenés $m$ plantas ($m > n$) que necesitan ser regadas, y solo podés regar **una planta por día** (regarla “bien”, a fondo). Cada planta $i$ tiene un **plazo** $w_i$, medido en días desde hoy: si no fue regada a fondo en algún día $j \le w_i$, la planta se marchita y ya no sirve de nada regarla después (podés regarla, pero no cuenta para salvarla).

Se busca decidir qué planta regar cada día $j$, para $1 \le j \le n$, de forma de **minimizar la cantidad de plantas que se marchitan** sin haber sido regadas a tiempo.

Se pide, para este problema:

- **(a)** Proponer un criterio de selección para decidir, cada día, cuál planta regar.
- **(b)** Indicar en qué estructura(s) de datos representarías la información del problema (tipo de las plantas, y de la colección de plantas).
- **(c)** Explicar en palabras el algoritmo completo (qué hace en cada paso, no cómo está escrito el código).
- **(d)** Escribir el algoritmo voraz en el lenguaje de la materia.
- **(e)** *(opcional, para profundizar)* Justificar por qué el criterio elegido es efectivamente óptimo, o dar un contraejemplo si no lo es.

---

## Ejercicio 4 (TADs, eficiencia) — `ColaReversible`

El TAD `ColaReversible` tiene los mismos constructores y operaciones que el TAD `Cola` (`Queue`) visto en el práctico (`encolar`, `desencolar`, `frente`, `es_vacía`, etc.), pero además soporta una operación `revertir` que invierte el orden de la cola: por ejemplo, si se aplica `revertir` a la cola `<3|8|2<` (donde 3 es el frente y 2 es el final), se obtiene la cola `<2|8|3<` (donde 2 pasa a ser el frente).

Se pide:

- **(a)** Especificar el TAD `ColaReversible`, indicando con precisión constructores y operaciones (incluida `revertir`) con sus prototipos.
- **(b)** Implementar el TAD de manera que **todas** las operaciones, incluida `revertir`, sean de **orden constante**. Para esto, usar la siguiente representación de "arreglo circular con dirección":

  ```
  type Revqueue of T = tuple
      elems: array [0..N-1] of T
      front: nat
      back: nat
      size: nat
      direction: {-1, 1}
  end tuple
  ```

  donde `front` señala la posición del elemento más viejo de la cola (el próximo en salir), `back` señala la posición del más nuevo, `size` indica cuántos elementos hay ocupados, y `direction` es 1 si la cola está almacenada en el sentido usual del arreglo y -1 si fue revertida un número impar de veces. La idea, igual que en `PilaReversible`, es que `revertir` **nunca** debe recorrer ni copiar los elementos — solo debe cambiar cómo se interpretan `front`, `back` y `direction`.

  Ayuda: pensá qué le pasa a `front`, `back` y `direction` cuando revertís, y cómo tienen que usar `direction` las operaciones `encolar` y `desencolar` para avanzar en el sentido correcto dentro del arreglo (aritmética modular con `N`).

---

## Ejercicio 5 (Backtracking) — Mudanza con tres restricciones

Te estás mudando y contratás una camioneta chica. Tenés $n$ muebles y objetos candidatos a llevar, donde cada objeto $i$ ($1 \le i \le n$) tiene un valor sentimental $s_i$, y ocupa un volumen $v_i$ en la camioneta, un peso $p_i$, y un tiempo de armado/desarmado $t_i$ en el nuevo departamento.

Se debe encontrar el máximo valor sentimental total obtenible al elegir qué objetos llevar, sin que el volumen total supere la capacidad $V$ de la camioneta, el peso total supere el límite $P$ que soporta el ascensor del edificio nuevo, ni el tiempo total de armado supere las $T$ horas que tenés disponibles ese día.

Resolvé el problema utilizando la técnica de backtracking dando una función recursiva. Para ello:

- Especificá precisamente qué calcula la función recursiva que resolverá el problema, indicando qué argumentos toma y la utilidad de cada uno.
- Dá la llamada o la expresión principal que resuelve el problema.
- Definí la función en notación matemática.

---

## Ejercicio 6 (Backtracking + Programación Dinámica) — Taller con ayudante

Sos artesana y trabajás sola en tu taller. Tenés $n$ pedidos posibles y la posibilidad de trabajar $H$ horas como máximo en el mes. Para cada pedido $i \in \{1..n\}$ ya calculaste la cantidad de horas $h_i$ que te llevaría hacerlo vos misma, y la ganancia $g_i$ que obtendrías si lo hacés.

Tenés la posibilidad de tercerizar un pedido con un tallerista amigo, en cuyo caso el pedido te va a llevar solo un tercio de las horas $h_i$ (división entera) porque solo tenés que supervisarlo, pero vas a quedarte únicamente con un tercio de la ganancia $g_i$ (división entera), ya que el resto es para tu amigo. Tu tarea es calcular la máxima ganancia total que podés obtener eligiendo qué pedidos tomar, y para cuáles de ellos conviene recurrir a tu amigo tallerista.

Se pide:

- **(a) (Backtracking)** Resolvé el problema utilizando la técnica de backtracking dando una función recursiva. Especificá precisamente qué calcula, qué argumentos toma y la utilidad de cada uno; dá la llamada principal; definí la función en notación matemática.
- **(b) (Programación dinámica)** Implementá un algoritmo que utilice programación dinámica para resolver el mismo problema.
  - ¿Qué dimensiones tiene la tabla que el algoritmo debe llenar?
  - ¿En qué orden se llena la misma?
  - ¿Se podría llenar de otra forma? En caso afirmativo, indicá cuál.

---

## Ejercicio 7 (Backtracking + Programación Dinámica) — Descenso en la mina

Se tiene una grilla de $9 \times 9$ que representa los niveles de una mina abandonada, donde cada casilla tiene un número entero que indica cuánto oxígeno se gana (si es positivo) o se consume (si es negativo) al pasar por ella. Un explorador se coloca en una casilla a elección de la primera fila y desciende, moviéndose en cada paso a una casilla de la fila siguiente que esté en la misma columna o en una columna adyacente. En cada movimiento, el explorador suma el valor de la casilla a su oxígeno acumulado, pero **nunca puede quedar con oxígeno acumulado negativo** (contando la casilla en la que está parado). El descenso termina al llegar a la novena fila.

Se debe determinar, si es que es posible llegar a la última fila sin quedarse sin oxígeno en el camino, el máximo oxígeno acumulado con el que se puede llegar.

Se pide:

- **(a) (Backtracking)** Especificá precisamente qué calcula la función recursiva que resuelve el problema, indicando qué argumentos toma y la utilidad de cada uno. Dá la llamada principal. Definí la función en notación matemática.
- **(b) (Programación dinámica)** Implementá un algoritmo que use programación dinámica para resolver el mismo problema.
  - ¿Qué dimensiones tiene la tabla?
  - ¿En qué orden se llena?
  - ¿Se podría llenar de otra forma? En caso afirmativo, indicá cuál.

---

## Ejercicio 8 (Algoritmos voraces) — Maratón de series

Sos crítico de streaming y tenés $N$ episodios de distintas series marcados para ver, de $12$ series diferentes, cada uno con un puntaje de interés $v_i$. Para la maratón de este fin de semana armás un orden de $20$ episodios de manera que el interés vaya **creciendo** del episodio 1 al episodio 20, con la restricción de que **no podés incluir más de 2 episodios de la misma serie** (para no "quemarte" con una sola trama). Se pide seleccionar los 20 episodios a mirar, en orden, de forma que la suma total de interés sea máxima.

Se pide lo siguiente:

- **(a)** Indicar de manera simple y concreta cuál es el criterio de selección voraz para construir la solución.
- **(b)** Indicar qué estructuras de datos utilizarás para resolver el problema.
- **(c)** Explicar en palabras cómo resolverá el problema el algoritmo.
- **(d)** Implementar el algoritmo en el lenguaje de la materia de manera precisa.

---

## Ejercicio 9 (Lectura/análisis de algoritmos con punteros)

Dado el siguiente procedimiento sobre listas enlazadas:

```
type node of T = tuple
    value: T
    next: pointer to (node of T)
end tuple

type list of T = pointer to (node of T)

proc r (in/out l: list of T)
    var a, b: pointer to (node of T)
    if l <> null then
        if l^.next <> null then
            a := l
            l := l^.next
            b := l
            while b^.next <> null do
                b := b^.next
            od
            b^.next := a
            a^.next := null
        fi
    fi
end proc
```

Se pide:

- **(a)** ¿Qué hace el procedimiento `r`? ¿Cuáles son las precondiciones necesarias para que haga eso (más allá de las verificaciones que ya hace el propio código)?
- **(b)** Si se aplica `r` a la lista con los elementos `[1, 2, 3, 4, 5]`, ¿cómo queda la lista resultante?
- **(c)** Explicá **cómo** lo hace (el mecanismo con los punteros), no una traducción línea por línea.
- **(d)** ¿Cuál es el orden del procedimiento `r`? Justificá la respuesta.

---

## Ejercicio 10 (TADs, eficiencia amortizada) — `PilaCreciente`

El TAD `PilaCreciente` tiene las mismas operaciones que el TAD `Pila` (`apilar`, `desapilar`, `tope`, `es_vacía`), pero a diferencia de la pila vista en el práctico (que usaba un arreglo de tamaño fijo `N`), **no tiene límite fijo de capacidad**: debe poder crecer indefinidamente a medida que se apilan elementos.

Se pide:

- **(a)** Especificar el TAD `PilaCreciente` (mismos prototipos que el TAD Pila estándar).
- **(b)** Implementarlo utilizando como representación un arreglo dinámico: una tupla con un arreglo `elems: array[0..cap-1] of T`, un contador de elementos ocupados `size: nat`, y la capacidad actual `cap: nat`. La regla de crecimiento es: cuando `apilar` se ejecuta y el arreglo está lleno (`size = cap`), se debe crear un arreglo nuevo del **doble** de capacidad, copiar los elementos existentes, y recién ahí agregar el nuevo elemento.
- **(c)** `apilar` en el peor caso (cuando hay que duplicar el arreglo) es de orden $O(n)$. Sin embargo, se dice que esta implementación es de **orden constante amortizado**. Explicá con tus palabras qué significa eso, y por qué, aunque de tanto en tanto una llamada a `apilar` sea costosa, el costo total de apilar $n$ elementos uno por uno desde una pila vacía es $O(n)$ (es decir, $O(1)$ en promedio por operación).

---

## Ejercicio 11 (Teórico / estilo "para alumnos libres")

Escribí una variante del algoritmo de **ordenación por intercalación (merge sort)** que, en lugar de dividir el arreglo en dos mitades en cada llamada recursiva, lo divida en **tres partes** de tamaño similar, ordene recursivamente cada una, y las intercale con un procedimiento `merge3` que combine tres segmentos ya ordenados en uno solo.

- **(a)** Escribí el algoritmo (la recursión y el procedimiento `merge3`).
- **(b)** ¿Cambia el orden del algoritmo respecto del merge sort tradicional (que divide en dos)? Justificá comparando la cantidad de niveles de recursión y el costo de intercalar en cada nivel.
- **(c)** *(para pensar, sin necesidad de resolverlo formalmente)* ¿Qué ventaja o desventaja práctica le ves a dividir en tres partes en lugar de dos?
