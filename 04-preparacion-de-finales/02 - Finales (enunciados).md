Aquí tienes la transcripción completa de los cuatro exámenes de Algoritmos y Estructuras de Datos II proporcionados:

## Examen 1: 3 de Diciembre de 2024

**Algoritmos y Estructuras de Datos II - 3 de Diciembre de 2024**

**Examen Final Teórico-Práctico**

**Alumno:**

**Email:**

_Siempre se debe explicar la solución. Una respuesta correcta no es suficiente si no viene acompañada de una justificación lo más clara y completa posible. Los algoritmos no deben escribirse utilizando código de bajo nivel, sino el código de la materia y evitando la utilización innecesaria de punteros. Realizar cada ejercicio en HOJAS SEPARADAS y NOMBRADAS. La no observación de estas recomendaciones resta puntaje._

### 1. (TADs)

Una Liquidity Pool es una especie de alcancía comunitaria donde las personas ponen dos tipos de monedas distintas, por ejemplo dólares y pesos, o dólares y euros, o cualquier par de monedas. En una de sus variantes, existe una constante que define el valor relativo entre las dos monedas: por ejemplo 1 dólar equivale a 1000 pesos. A esta constante le podemos llamar tasa de cambio. En todo momento dado, la Liquidity Pool (abreviaremos LP) debe contener una cantidad de monedas que respeten la tasa. Por ejemplo, considerando la tasa dólar-peso igual a 1000, si hay 20 dólares, debe también haber exactamente 20000 pesos. Una persona puede agregar liquidez, que consiste en agregar las dos monedas respetando su tasa de cambio. En el ejemplo anterior, se podrían agregar 5 dólares y 5000 pesos. Además de agregar liquidez, la LP permite intercambiar monedas. Por ejemplo, si la LP en un momento dado contiene 500 dólares y 500000 pesos, alguien puede querer cambiar 5 dólares por pesos, para lo cual agrega esa cantidad de dólares, y recibe a cambio 5000 pesos. Al finalizar la operación la LP tendrá 505 dólares y 495000 pesos. No podría intercambiar 600 dólares, ya que no se dispone de los 600000 pesos que se necesitan para respetar la tasa de cambio.

- **(a)** Se debe especificar el TAD `LiquidityPool` el cual tendrá un único constructor que recibe el nombre de la moneda 1 que contendrá (en el ejemplo anterior, "dólar"), el nombre de la moneda 2 (en el ejemplo anterior, "peso"), y un número racional indicando la tasa de cambio.
    
    Sus operaciones serán:
    
    - **Agregar liquidez**: que deberá recibir un racional indicando la cantidad de la moneda 1 que se está agregando, y otro racional indicando la cantidad de la moneda 2 que se está agregando. Esta operación modifica la LP (no devuelve nada). Solo podrá ejecutarse si las cantidades que se están agregando respetan la tasa de cambio (o sea hay pre-condición).
        
    - **Consultar nombre de la moneda 1**: que dada una LP, devuelve un string indicando el nombre de la moneda 1.
        
    - **Consultar nombre de la moneda 2**: que dada una LP, devuelve un string indicando el nombre de la moneda 2.
        
    - **Consultar cuántas monedas 1 hay en la LP**: que dada una LP, devuelve un número racional indicando cuántas monedas 1 contiene en ese momento.
        
    - **Consultar cuántas monedas 2 hay en la LP**: que dada una LP, devuelve un número racional indicando cuántas monedas 2 contiene en ese momento.
        
    - **Consultar la tasa de cambio que hay en la LP**: que dada una LP, devuelve un número racional indicando la tasa de cambio entre las monedas.
        
    - **Intercambiar moneda 1 por moneda 2**: que deberá recibir un número racional indicando la cantidad de la moneda 1 que se quiere agregar a la LP, y devolverá un número racional indicando la cantidad de la moneda 2 que se está obteniendo. Notar que esta operación debe ser un procedimiento que también devuelve un valor (o sea, hay un argumento que es solamente `out`).
        
    - **Intercambiar moneda 2 por moneda 1**: Análoga a la anterior, solo que se agrega moneda 2, y se recibe moneda 1.
        
- **(b)** Se debe implementar el TAD `LiquidityPool` utilizando una tupla con 2 strings que indican el nombre de la moneda 1 y la moneda 2 respectivamente, y 3 floats que indican cuántas monedas hay de cada una, y la tasa de cambio. **NO** se deben utilizar punteros.
    
- **(c)** Utilizando el tipo abstracto `LiquidityPool`, implementar una operación que dadas dos LP, y un número racional, permite intercambiar una cantidad de la moneda 1 de la primera LP por una cantidad de la moneda 2 de la segunda LP. Esta operación tendrá como pre-condición que el nombre de la moneda 2 de la primera LP coincida con el nombre de la moneda 1 de la segunda LP, además de la precondición que asegure que hay liquidez para realizar el intercambio.
    
    Por ejemplo, podemos tener una LP con moneda 1 "euro", moneda 2 "dólar", tasa de cambio 1,2, conteniendo 10 euros y 12 dólares. Y una LP con moneda 1 "dólar", moneda 2 "peso", tasa de cambio 1000, conteniendo 100 dólares y 100000 pesos. Podemos llamar a la operación para cambiar 5 euros y obtener pesos.
    
    Esta operación también será un procedimiento que debe modificar las dos LP, y a la vez devolverá un racional correspondiente a la cantidad de monedas 2 de la segunda LP. El prototipo será entonces:
    
    `proc dobleIntercambio(in/out lp1, lp2: LiquidityPool, in q1: float, out q2: float)`
    

### 2. (Backtracking)

Ya pasaste los 35 años y al fin te pones las pilas para hacer ejercicio físico. En el gimnasio tenés un plan con $n$ ejercicios donde cada ejercicio, con $1 \le i \le n$, tiene asociado un "valor de entrenamiento general" $e_i$. Además, cada ejercicio $i$ requiere un esfuerzo de brazos $b_i$, un esfuerzo de zona media $z_i$, y un esfuerzo de piernas $p_i$.

Se debe encontrar el máximo valor de entrenamiento general obtenible al elegir ejercicios sin que el esfuerzo total en brazos supere el monto $B$, el esfuerzo total en zona media supere el monto $Z$ y el esfuerzo total en piernas supere el monto $P$.

Resolvé el problema utilizando la técnica de backtracking dando una función recursiva. Para ello:

- Especificá precisamente qué calcula la función recursiva que resolverá el problema, indicando qué argumentos toma y la utilidad de cada uno.
    
- Da la llamada o la expresión principal que resuelve el problema.
    
- Definí la función en notación matemática.
    

### 3.

Para cada uno de los siguientes algoritmos determinar por separado cada uno de los siguientes incisos.

(a) ¿Qué hace? ¿Cuáles son las precondiciones necesarias para que haga eso?

(b) Si le aplicamos el procedimiento a la lista que tiene los elementos `[1, 2, 3, 4, 5]` ¿cómo es la lista resultante?

(c) ¿Cómo lo hace?

(d) El orden del algoritmo, analizando los distintos casos posibles.

Plaintext

```
type node of T = tuple
    value: T
    next: pointer to (node of T)
end tuple

type list of T = pointer to (node of T)

proc p (in/out l: list of T)
    var a, b: pointer to (node of T)
    a := l
    if a <> null then
        if a^.next <> null then
            b := a^.next
            while b^.next <> null do
                a := a^.next
                b := b^.next
            od
            b^.next := l
            l^.next := null
            l := b
        fi
    fi
end proc
```

_(Nota para alumnos libres)_: Dar la forma general de los algoritmos divide y vencerás, identificar sus características, explicarlas y mencionar ejemplos de uso conocido de esa técnica.

## Examen 2: 7 de Febrero de 2022

**Algoritmos y Estructuras de Datos II - 7 de Febrero de 2022**

**Examen Final Teórico-Práctico**

**Alumno:**

**Email:**

_Siempre se debe explicar la solución. Una respuesta correcta no es suficiente si no viene acompañada de una justificación lo más clara y completa posible. Los algoritmos no deben escribirse utilizando código de bajo nivel, sino el código de la materia y evitando la utilización innecesaria de punteros. La no observación de estas recomendaciones resta puntaje._

### 1. (Algoritmos voraces)

Te vas $n$ días de vacaciones al medio de la montaña, lejos de toda civilización. Llevás con vos lo imprescindible: una carpa, ropa, una linterna, un buen libro y comida preparada para $m$ raciones diarias, con $m > n$. Cada ración $i$ tiene una fecha de vencimiento $v_i$, contada en días desde el momento en que llegás a la montaña. Por ejemplo, una vianda con fecha de vencimiento 4, significa que se puede comer hasta el día número 4 de vacaciones inclusive. Luego ya está fuera de estado y no puede comerse.

Tenés que encontrar la mejor manera de organizar las viandas diarias, de manera que la cantidad que se vencen sin ser comidas sea mínima. Deberás indicar para cada día $j$, $1 \le j \le n$, qué vianda es la que comerás, asegurando que nunca comas algo vencido.

Se pide lo siguiente:

- **(a)** Indicar de manera simple y concreta, cuál es el criterio de selección voraz para construir la solución.
    
- **(b)** Indicar qué estructuras de datos utilizarás para resolver el problema.
    
- **(c)** Explicar en palabras cómo resolverá el problema el algoritmo.
    
- **(d)** Implementar el algoritmo en el lenguaje de la materia de manera precisa.
    

### 2. (Backtracking)

Se tiene un tablero de $9 \times 9$ con números enteros en las casillas. Un jugador se coloca en una casilla a elección de la primera fila y se mueve avanzando en las filas y moviéndose a una columna adyacente o quedándose en la misma columna. En cada movimiento, el jugador suma los puntos correspondientes al número de la casilla, pero nunca puede pisar una casilla de manera tal que el puntaje acumulado, contando esa casilla, dé un valor negativo. El juego termina cuando se llega a la novena fila, y el puntaje total es la suma de los valores de cada casilla por la que el jugador pasó.

Se debe determinar el máximo puntaje obtenible, si es que es posible llegar a la última fila.

Se pide lo siguiente:

- **(a)** Especificá precisamente qué calcula la función recursiva que resolverá el problema, indicando qué argumentos toma y la utilidad de cada uno.
    
- **(b)** Da la llamada o la expresión principal que resuelve el problema.
    
- **(c)** Definí la función en notación matemática.
    

### 3. (Programación Dinámica)

Implementá un algoritmo que utilice Programación Dinámica para resolver el problema del inciso anterior.

- ¿Qué dimensiones tiene la tabla que el algoritmo debe llenar?
    
- ¿En qué orden se llena la misma?
    
- ¿Se podría llenar de otra forma? En caso afirmativo indique cuál.
    

### 4.

Para cada uno de los siguientes algoritmos determinar por separado cada uno de los siguientes incisos.

**(a)** ¿Qué hace? ¿Cuáles son las precondiciones necesarias para que haga eso?

**(b)** ¿Cómo lo hace?

**(c)** El orden del algoritmo, analizando los distintos casos posibles.

**(d)** Proponer nombres más adecuados para los identificadores (de variables, funciones y procedimientos).

Plaintext

```
proc p(a: array [1..n] of nat)
    var d: nat
    for i := 1 to n do
        d := i
        for j := i + 1 to n do
            if a[j] < a[d] then
                d := j
            fi
        od
        swap(a, i, d)
    od
end proc

fun f(a: array [1..n] of nat) ret b: array [1..n] of nat
    var d: nat
    for i := 1 to n do b[i] := i od
    for i := 1 to n do
        d := i
        for j := i + 1 to n do
            if a[b[j]] < a[b[d]] then
                d := j
            fi
        od
        swap(b, i, d)
    od
end fun
```

### 5.

Dada la especificación del TAD Cola:

Plaintext

```
spec Queue of T where
constructors
    fun empty_queue() ret q: Queue of T
    {- crea una cola vacía. -}
    proc enqueue (in/out q: Queue of T, in e: T)
    {- agrega el elemento e al final de la cola q. -}
operations
    fun is_empty_queue(q: Queue of T) ret b: Bool
    {- Devuelve True si la cola es vacía -}
    fun first (q: Queue of T) ret e: T
    {- Devuelve el elemento que se encuentra al comienzo de q. -}
    {- PRE: not is_empty_queue(q) -}
    proc dequeue (in/out q: Queue of T)
    {- Elimina el elemento que se encuentra al comienzo de q. -}
    {- PRE: not is_empty_queue(q) -}
```

Implementá el TAD utilizando punteros (siguiendo la idea de nodos enlazados), de manera que todas las operaciones (y los constructores) sean de orden constante.

### 6. (Para alumnos libres)

Sea $T$ un árbol (no necesariamente binario) y supongamos que deseamos encontrar la hoja que se encuentra más cerca de la raíz. ¿Cuáles son las distintas maneras de recorrer $T$? ¿Cuál de ellas elegirías para encontrar esa hoja y por qué?

## Examen 3: 26 de Febrero de 2025

**Algoritmos y Estructuras de Datos II - 26 de Febrero de 2025**

**Examen Final Teórico-Práctico**

**Alumno:**

**Email:**

_Siempre se debe explicar la solución. Una respuesta correcta no es suficiente si no viene acompañada de una justificación lo más clara y completa posible. Los algoritmos no deben escribirse utilizando código de bajo nivel, sino el código de la materia y evitando la utilización innecesaria de punteros. Realizar cada ejercicio en HOJAS SEPARADAS y NOMBRADAS. La no observación de estas recomendaciones resta puntaje._

### 1. (TADs)

El TAD `PilaReversible` tiene los mismos constructores y las mismas operaciones que el TAD Pila, pero además tiene la operación `revertir` que dada una pila, invierte el orden de sus elementos: por ejemplo, si se aplica la operación `revertir` a la pila que tiene los elementos `|3|8|2|` (donde 3 es el tope), se obtendrá la pila `|2|8|3|` (donde 2 es el tope).

Se pide:

- **(a)** Especificar el TAD `PilaReversible` indicando precisamente sus constructores y operaciones con sus respectivos prototipos de funciones/procedimientos.
    
- **(b)** Completar la implementación del TAD `PilaReversible` de manera tal que todos sus constructores y operaciones sean de orden constante. Para ello, se debe utilizar la siguiente representación conocida como "arreglos circulares":
    
    Plaintext
    
    ```
    type Revstack of T = tuple
        elems: array [0..N-1] of T
        bottom: nat
        top: nat
        direction: {-1, 1}
    end tuple
    ```
    
    donde `bottom` señala la posición en que se encuentra el elemento más viejo de la pila reversible, `top` señala la del más nuevo de la pila reversible y `direction` es 1 si la pila está almacenada "de izquierda a derecha" (orden usual) y -1 si la pila está almacenada "de derecha a izquierda" (por ejemplo, luego de la primera vez que se revierte). La idea es nunca revertir realmente los valores de la pila, pues si lo hiciera sería lineal.
    
    Los constructores se implementan de esta manera:
    
    Plaintext
    
    ```
    fun empty() ret p: Revstack of T
        p.bottom := 0
        p.top := N-1
        p.direction := 1
    end fun
    
    {Pre: not is_full(p)}
    proc push(in e: T, in/out p: Revstack of T)
        p.top := (p.top + p.direction) mod N
        p.elems[p.top] := e
    end proc
    ```
    
    Notar que esta representación tiene la limitación de que no se pueden almacenar más de $N$ elementos en la pila. Por lo tanto, se debe implementar también una operación `is_full` que reciba una `PilaReversible` y devuelva `True` si la pila tiene $N$ elementos almacenados, `False` caso contrario.
    
    _NOTA_: Asumimos que la operación módulo siempre devuelve un número entre 0 y $N-1$ (cuando seu segundo argumento es $N$), incluso si el primer argumento es un número negativo. Por ejemplo, el resultado de `-1 mod N` es $N-1$.
    
- **(c)** Utilizando el tipo abstracto `PilaReversible`, implementar una operación que reciba una pila reversible y devuelva el elemento que se encuentra en la "base" de la misma. Es decir, si la pila es `|2|7|4|5|`, donde 2 es el tope, la operación debe devolver 5.
    

### 2. (Algoritmos voraces)

Sos DJ y tenés una colección de $N$ canciones de 15 artistas diferentes, cada una puntuada con un nivel de intensidad $v_i$, con $i$ entre 1 y $N$. Tenés que armar un set de 30 canciones para pasar en una fiesta, de manera que la intensidad vaya creciendo desde la canción 1 a la 30, con la condición de que no podés pasar más de 3 canciones de un mismo autor. Se pide seleccionar las 30 canciones que pasarás, de manera que la suma total de intensidad sea máxima.

Se pide lo siguiente:

- **(a)** Indicar de manera simple y concreta, cuál es el criterio de selección voraz para construir la solución.
    
- **(b)** Indicar qué estructuras de datos utilizarás para resolver el problema.
    
- **(c)** Explicar en palabras cómo resolverá el problema el algoritmo.
    
- **(d)** Implementar el algoritmo en el lenguaje de la materia de manera precisa.
    

### 3.

Sos la única programadora de una flamante empresa que provee desarrollo en distintos proyectos. Tenés $n$ proyectos posibles a los cuales ofrecer servicio y la posibilidad de trabajar $H$ horas como máximo. Para cada proyecto $i \in \{1..n\}$ ya calculaste la cantidad de horas $h_i$ que requiere de trabajo, y la paga $p_i$ que recibirás si lo hacés. Tenés la posibilidad de pedirle a un amigo que te ayude con algunos proyectos, en cuyo caso te va a tomar la mitad de las horas (división entera) realizarlo, pero vas a cobrar la mitad del dinero (ya que la otra mitad se la darás a tu amigo). Tu tarea es calcular la máxima ganancia que podés obtener eligiendo qué proyectos tomar y cuándo recurrir a la ayuda de tu amigo.

- **(a) (Backtracking)** Resolvé el problema utilizando la técnica de backtracking dando una función recursiva. Para ello:
    
    - Especificá precisamente qué calcula la función recursiva que resolverá el problema, indicando qué argumentos toma y la utilidad de cada uno.
        
    - Da la llamada o la expresión principal que resuelve el problema.
        
    - Definí la función en notación matemática.
        
- **(b) (Programación dinámica)** Implementá un algoritmo que utilice Programación Dinámica para resolver el problema.
    
    - ¿Qué dimensiones tiene la tabla que el algoritmo debe llenar?
        
    - ¿En qué orden se llena la misma?
        
    - ¿Se podría llenar de otra forma? En caso afirmativo indique cuál.
        

### 4.

Dados el siguiente procedimiento:

Plaintext

```
type Node = tuple
    value: Int
    next: pointer to Node
end

type List = pointer to Node

proc p (in/out l: List)
    var a, b: pointer to Node
    a := l
    while a <> null do
        b := a^.next
        if b <> null then
            a^.next := b^.next
            free(b)
        fi
        a := a^.next
    od
end proc
```

- **(a)** Explicá qué hace el procedimiento `p`.
    
- **(b)** ¿Cuál es el orden del procedimiento `p`? Justificá la respuesta.
    
- **(c)** Si se llama al procedimiento `p` con una lista que tiene los valores 1, 2, 3, 4, 5, 6 y 7, en ese orden, ¿qué valores tendrá la lista luego de la llamada?
    

### 5. (Para alumnos libres)

Escribí una variante del algoritmo de ordenación por selección que vaya ordenando desde la última celda del arreglo hacia la primera. El resultado debe ser el mismo, es decir, el arreglo resultante debe estar ordenado en forma creciente, pero el modo de hacerlo debe ser diferente: en cada paso se debe seleccionar el máximo elemento aún no ordenado y colocarlo en la posición que corresponda desde el extremo final del arreglo.

## Examen 4: 12 de Febrero de 2025

**Algoritmos y Estructuras de Datos II - 12 de Febrero de 2025**

**Examen Final Teórico-Práctico**

**Alumno:**

**Email:**

_Siempre se debe explicar la solución. Una respuesta correcta no es suficiente si no viene acompañada de una justificación lo más clara y completa posible. Los algoritmos no deben escribirse utilizando código de bajo nivel, sino el código de la materia y evitando la utilización innecesaria de punteros. Realizar cada ejercicio en HOJAS SEPARADAS y NOMBRADAS. La no observación de estas recomendaciones resta puntaje._

### 1. (TADs)

Acabás de aprobar la materia Algoritmos y Estructuras de Datos en FaMAF y te contrataron para que diseñes e implementes el software de una máquina expendedora de café. Esta máquina ofrece cuatro tipos de cafés: café negro, café cortado, café irlandés y capuccino. Cada tipo de café requiere distintos ingredientes, los cuales están predeterminados: El café negro requiere 10 gramos de café; el café cortado requiere 10 gramos de café y 50 mililitros de leche; el café irlandés requiere 10 gramos de café, 50 mililitros de whisky y 50 mililitros de crema de leche; finalmente el capuccino requiere 10 gramos de café, 100 mililitros de leche y 5 gramos de cacao.

Se requiere especificar un TAD que represente la máquina de café, la cual debe tener constructores para crear una máquina vacía y agregar $z$ cantidad (en gramos o mililitros según corresponda) de cada ingrediente (café, leche, whisky, crema de leche y cacao) a una máquina ya existente. Además debe tener operaciones para: obtener la cantidad de café, de leche, de whisky, de crema de leche y de cacao que posee la máquina en un momento dado; servir un café negro, servir un café cortado, servir un café irlandés y servir un capuccino, las cuales solo pueden ejecutarse si los ingredientes existentes son suficientes, y al ejecutarse disminuyen los ingredientes que le quedan a la máquina.

Se pide:

- **(a)** Especificar el TAD Máquina de café, indicando constructores y operaciones con sus tipos correspondientes en el lenguaje de especificación de la materia. Se deben utilizar procedimientos para las operaciones que modifiquen la máquina de café. Utilizar variables polimórficas cuando no es necesario afectará negativamente el puntaje del ejercicio.
    
- **(b)** Implementar el TAD Máquina de café en el lenguaje de la materia utilizando como representación una tupla con naturales indicando la cantidad de cada ingrediente. Utilizar punteros cuando no es necesario afectará negativamente el puntaje del ejercicio.
    
- **(c)** El dueño de la cafetería conoce cuántos cafés de cada tipo se consumen por día y necesita poder cargar la máquina con los ingredientes necesarios de manera que se puedan servir todos los cafés. Utilizando el tipo abstracto Máquina de café, se requiere implementar un procedimiento que reciba una máquina de café y la cantidad de cafés de cada tipo que se consumen en el día, y le agregue los ingredientes necesarios para poder servir todos los cafés sin que se agote ninguno de los ingredientes.
    

### 2. (Voraz)

Es el siglo XX y no existe Netflix ni ningún servicio de TV por demanda. En esta época la gente contrata servicio de TV por cable donde te envían un librito con la programación de cada canal día por día.

Como el fin de semana estará lloviendo, planeás encerrarte a ver películas. Del librito de programación seleccionaste $n$ películas que te interesan (que se transmiten en distintos canales) y para cada película $i$, con $1 \le i \le n$, tenés el horario de comienzo $c_i$ y de final $f_i$. Por supuesto no podés ver dos películas a la vez.

Debés encontrar cuáles de las $n$ películas vas a ver, de manera que la cantidad sea máxima.

- **(a)** Indicar de manera simple y concreta, cuál es el criterio de selección voraz para construir la solución.
    
- **(b)** Indicar qué estructuras de datos utilizarás para resolver el problema.
    
- **(c)** Explicar en palabras cómo resolverá el problema el algoritmo.
    
- **(d)** Implementar el algoritmo en el lenguaje de la materia de manera precisa.
    

### 3. (Backtracking)

En una localidad cordobesa, vive José Agustín Goytisolo quien, apenado por los padecimientos de la mayoría de los vecinos, decide comprometerse en solucionarlos postulándose a la intendencia. Gracias a su entusiasmo y creatividad, en pocos minutos enumera una larga lista de $N$ propuestas para realizar. Pronto descubre que a pesar de que cada una de ellas generaría una satisfacción popular $p_1, p_2, ..., p_N$ también provocaría desagrado $q_1, q_2, ..., q_N$ en el sector más acomodado de la sociedad local. En principio, el desagrado de cada propuesta es insignificante en número de votos ya que la alta sociedad no es muy numerosa. Pero a José le interesa cuidar su relación con este sector, ya que el mismo tiene suficientes recursos como para dificultar su triunfo en caso de proponérselo.

Pronto descubre que las propuestas elaboradas son demasiadas para ser publicitadas: tantas propuestas ($N$) generarían confusión en el electorado. Esto lo lleva a convencerse de seleccionar solamente $K$ de esas $N$ propuestas ($K \le N$). Se dispone, entonces, a seleccionar $K$ de esas $N$ propuestas de forma tal que la suma de satisfacción popular de las $K$ propuestas elegidas sea máxima y que el descontento total de esas $K$ propuestas en la alta sociedad no supere un cierto valor $M$.

José Agustín te contrata para que desarrolles un algoritmo capaz de calcular el máximo de satisfacción popular alcanzable con $K$ de esas $N$ propuestas sin que el descontento supere $M$.

Resolvé el problema utilizando la técnica de backtracking dando una función recursiva. Para ello:

- Especificá precisamente qué calcula la función recursiva que resolverá el problema, indicando qué argumentos toma y la utilidad de cada uno.
    
- Da la llamada o la expresión principal que resuelve el problema.
    
- Definí la función en notación matemática.
    

### 4.

Para cada uno de los siguientes algoritmos determinar por separado cada uno de los siguientes incisos.

**(a)** ¿Qué hace? ¿Cuáles son las precondiciones necesarias para que haga eso?

**(b)** Si le aplicamos el procedimiento a la lista que tiene los elementos `[1, 2, 3, 4, 5]` ¿cómo es la lista resultante?

**(c)** ¿Cómo lo hace?

**(d)** El orden del algoritmo, analizando los distintos casos posibles.

Plaintext

```
proc q(in/out a: array [1..N] of nat)
    var i: nat
    i := 1
    while i <= N do
        swap(a, i, q(a, i))
        i := i + 1
    od
end proc

fun q(a: array [1..N] of nat, i: nat) ret j: nat
    var m, k: nat
    j := i
    if i mod 2 == 0 then
        m := a[i]
        k := i + 2
        while k <= N do
            if a[k] < m then
                m := a[k]
                j := k
            fi
            k := k + 2
        od
    fi
end fun
```
### 5. (Para alumnos libres)

Dar la forma general de los algoritmos divide y vencerás, identificar sus características, explicarlas y mencionar ejemplos de uso conocido de esa técnica.