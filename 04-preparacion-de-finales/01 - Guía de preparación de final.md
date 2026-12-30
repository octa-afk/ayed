# Guía para preparar el final — Algoritmos y Estructuras de Datos II

Esta guía se armó a partir de los cuatro finales transcritos en `finales.md` y de los PDFs teóricos disponibles: ordenación elemental y avanzada, tipos concretos, TADs, voraces y programación dinámica.

La regla de oro que se repite literalmente en los finales es: **una respuesta correcta sin explicación o justificación pierde puntaje**. Escribí siempre qué representa cada variable, por qué se cumple una precondición, qué hace una llamada recursiva o qué representa una celda de una tabla.

## 1. Mapa de los finales

| Tema | 2022-02 | 2024-12 | 2025-02-12 | 2025-02-26 | Qué dominar |
| --- | --- | --- | --- | --- | --- |
| TAD + implementación | Cola con punteros | Liquidity Pool con tupla | Máquina de café con tupla | Pila reversible circular | Especificar, representar y mantener invariantes |
| Voraz | Viandas con vencimiento | — | Selección de películas | Playlist con restricciones | Criterio, factibilidad, estructura y algoritmo |
| Backtracking | Caminos en tablero | Mochila con 3 recursos | Elegir exactamente `K` propuestas | Proyectos: no tomar / tomar solo / con ayuda | Definición matemática y casos base |
| Programación dinámica | Versión del tablero | — | — | Versión de proyectos | Tabla derivada de la recurrencia |
| Lectura de código + orden | Selección directa e indirecta | Lista enlazada | Arreglo con índices pares | Lista que elimina nodos alternos | Trazar, dar precondiciones y analizar orden |
| Tema de libres | Árbol: hoja más cercana | Divide y vencerás | Divide y vencerás | Selección desde el final | Recorridos y técnicas básicas |

Conclusión: priorizá **TADs, voraces, backtracking, DP, punteros/listas y orden de algoritmos**. No alcanza con reconocer el nombre de una técnica: hay que poder escribirla en el pseudocódigo de la materia.

---

## 2. Cómo escribir una respuesta de final

Para cada algoritmo nuevo, usá esta secuencia mental:

1. **Qué entra y qué sale.** Indicá tipos y significado de cada parámetro.
2. **Precondiciones.** Sólo condiciones necesarias para que la operación tenga sentido.
3. **Invariante / estado.** Qué conserva el algoritmo mientras avanza.
4. **Casos.** Base y recursivos si corresponde; factible/no factible si es voraz.
5. **Resultado.** Explicá por qué la salida cumple lo pedido.
6. **Orden.** Decí qué operación representativa contás y cuántas veces ocurre.

En particular, no uses `assert` para una precondición del enunciado. En el lenguaje teórico se escribe como comentario:

```text
{- PRE: q > 0 ∧ q <= cantidad_disponible. -}
```

Luego el procedimiento puede asumir que la condición se cumple.

---

## 3. TADs: especificar e implementar

### Qué es un TAD

Un TAD describe **qué valores y operaciones existen**, sin decir cómo se guardan en memoria. Una representación concreta (tupla, arreglo, nodos, etc.) corresponde a la implementación.

La especificación tiene esta forma:

```text
spec Nombre of T where

constructors
    fun empty_nombre() ret x: Nombre of T
    proc agregar(in e: T, in/out x: Nombre of T)

operations
    fun consulta(x: Nombre of T) ret r: R
    proc modificar(in/out x: Nombre of T, in dato: D)
    {- PRE: ... -}
```

Un constructor puede ser una `fun` **o** un `proc`: lo importante es que, junto con los otros constructores, pueda generar todos los valores del TAD. En Pila, por ejemplo, `empty_stack` y `push` son constructores.

### `fun`, `proc`, `in`, `out`, `in/out`

| Forma | Cuándo usarla |
| --- | --- |
| `fun ... ret r: R` | Sólo devuelve un resultado; no modifica sus argumentos. |
| `proc ...` | Modifica estado o produce resultados mediante parámetros. |
| `in x: T` | Sólo se lee. |
| `out x: T` | La operación escribe el resultado allí. |
| `in/out x: T` | Se lee y se modifica. |

Un procedimiento que intercambia monedas y entrega una cantidad debe usar `out`, no `ret`:

```text
proc exchange(in/out lp: LiquidityPool, in q1: float, out q2: float)
```

### Plantilla de implementación con tupla

Si el enunciado pide tupla, no agregues punteros sin necesidad.

```text
type Machine = tuple
    coffee: nat
    milk: nat
    whisky: nat
    cream: nat
    cocoa: nat
end tuple
```

Cada operación debe preservar los invariantes. Por ejemplo, para servir un café negro:

```text
proc serve_black(in/out m: Machine)
{- PRE: m.coffee >= 10. -}
    m.coffee := m.coffee - 10
end proc
```

Para cargar ingredientes, sumás; para servir, restás. Las cantidades nunca deben quedar negativas porque la `PRE` lo evita.

### Plantilla de implementación con nodos enlazados

Usá punteros sólo cuando el enunciado los pida o cuando la estructura cambie de tamaño dinámicamente.

```text
type Node of T = tuple
    value: T
    next: pointer to (Node of T)
end tuple
```

Para implementar una cola con todas las operaciones `O(1)`, la representación debe guardar **dos** punteros:

```text
type Queue of T = tuple
    first: pointer to (Node of T)
    last: pointer to (Node of T)
end tuple
```

Ideas esenciales:

- Cola vacía: `first = null` y `last = null`.
- `enqueue`: enlaza el nodo nuevo después de `last`; si estaba vacía, también actualiza `first`.
- `dequeue`: avanza `first`; si se eliminó el último nodo, también pone `last := null`.
- Antes de `free(p)`, guardá el puntero que necesitás para no perder el resto de la lista.
- Nunca desreferencies `null` y nunca uses un puntero después de `free`.

### Casos que tenés que nombrar en una respuesta con punteros

1. Estructura vacía.
2. Estructura con un elemento.
3. Estructura con dos o más elementos.
4. Punteros que deben actualizarse al borrar/insertar primero o último.

### Pila reversible circular

En el final de 2025 se pide invertir una pila en `O(1)`. La clave es **no mover todos los elementos**: se guarda una dirección `1` o `-1`. Al revertir, se intercambian los papeles de `top` y `bottom` y se cambia el signo de `direction`. El uso de `(pos + direction) mod N` permite recorrer circularmente el arreglo.

La idea que justifica el orden constante es: se modifican una cantidad fija de campos, independientemente de `N`.

---

## 4. Tipos concretos y costos que podés asumir

De los PDFs:

- Una **tupla** tiene campos de tipos posiblemente distintos; se accede con `x.campo`.
- Un **arreglo** tiene tamaño fijo y elementos del mismo tipo; acceder o modificar `a[i]` es `O(1)`.
- Los arreglos pueden tener índices que no empiezan en cero y pueden ser multidimensionales.
- Un **puntero** puede ser `null`, puede reservarse con `alloc(p)` y liberarse con `free(p)`.
- `p->campo` equivale a acceder a un campo de la tupla a la que apunta `p`.

Errores graves:

- Hacer `p->campo` si `p = null`.
- Usar `p` luego de `free(p)`.
- Perder la única referencia al resto de una lista.
- Dejar `last` de una cola apuntando a un nodo eliminado.

---

## 5. Análisis de orden

### Método

1. El tamaño de entrada suele ser `n`.
2. Elegí una **operación representativa**, una que se repite tanto o más que las demás. En ordenamiento, suelen ser comparaciones entre elementos.
3. Contá cuántas veces se ejecuta.
4. Si depende de los datos de entrada, separá mejor, peor y —si corresponde— promedio.
5. Simplificá: se ignoran constantes y términos de menor orden.

Ejemplos:

$$3n + 7 \in O(n), \qquad 2n^2 + 5n + 1 \in O(n^2).$$

### Patrones de bucles

| Patrón | Cantidad aproximada | Orden |
| --- | ---: | --- |
| Un recorrido de `1` a `n` | `n` | $\Theta(n)$ |
| Dos bucles completos anidados | `n · n` | $\Theta(n^2)$ |
| Bucle que duplica/divide una variable | `log n` | $\Theta(\log n)$ |
| `for i := 1 to n`, interior de `i+1` a `n` | $(n-1)+...+1` | $\Theta(n^2)$ |
| Recorrido de lista hasta `null` | longitud de lista | $\Theta(n)$ |

No digas solamente “hay dos `for`, entonces es cuadrático”: verificá los límites. Si el segundo depende de `i`, sumás las longitudes.

### Mejor, peor y promedio

- Si todos los datos provocan exactamente el mismo número de comparaciones, los tres casos coinciden.
- Búsqueda lineal: mejor `O(1)` (está primero), peor `O(n)` (está último/no está), promedio `O(n)`.
- Búsqueda binaria: mejor `O(1)`, peor/promedio `O(log n)`.
- Selection sort: siempre hace `n(n-1)/2` comparaciones; todos los casos son $\Theta(n^2)$.
- Insertion sort: mejor $\Theta(n)$ si ya está ordenado; peor $\Theta(n^2)$ si está en orden inverso.
- Quick sort: promedio $\Theta(n\log n)$, peor $\Theta(n^2)$ con particiones degeneradas.

### Lo que apareció en los finales

- Los dos algoritmos de 2022 son **selección directa** y **selección indirecta**. Ambos hacen $\Theta(n^2)$ comparaciones en todos los casos. La segunda función devuelve un arreglo de índices que ordenan los valores de `a`, sin modificar `a`.
- El procedimiento de lista de 2024 recorre hasta el último nodo y lo mueve al comienzo. Para longitud `0` o `1` es `O(1)`; para longitud `n >= 2`, es $\Theta(n)$.
- El procedimiento de lista de 2025-02-26 elimina los nodos en posiciones pares: `1,2,3,4,5,6,7` queda `1,3,5,7`. Es $\Theta(n)$.
- El algoritmo del final 2025-02-12 deja las posiciones impares como están y ordena ascendentemente los elementos en posiciones pares mediante selección. Su orden es $\Theta(n^2)$ en todos los casos.

### Al explicar código con punteros

No intentes adivinar: dibujá la lista y seguí cada asignación de `next`. Para cada vuelta anotá:

```text
a apunta a ...
b apunta a ...
qué enlace se corta
qué enlace se crea
```

Eso evita casi todos los errores en preguntas de “¿qué hace?” y “¿cómo queda la lista?”.

---

## 6. Algoritmos voraces

Un voraz construye una solución paso a paso: elige un candidato localmente prometedor, chequea factibilidad y **no revisa** elecciones anteriores.

```text
fun greedy(in candidates: Set of Candidate) ret solution: Solution
    solution := empty_solution()

    while not complete(solution) and not is_empty(candidates) do
        c := select(candidates)
        remove(candidates, c)

        if feasible(solution, c) then
            add(solution, c)
        fi
    od
end fun
```

Para un ejercicio de final, respondé explícitamente:

1. **Criterio de selección:** cuál candidato se considera primero.
2. **Factibilidad:** cuándo se puede agregar sin violar restricciones.
3. **Estructuras:** conjunto/lista de candidatos, solución, variables de estado y, si hace falta, una copia para no modificar la entrada.
4. **Terminación:** cuándo ya se tienen los elementos requeridos o no quedan candidatos.

### Casos clásicos de los finales

| Problema | Criterio voraz correcto / esperado |
| --- | --- |
| Máxima cantidad de películas sin solaparse | Elegir la película compatible que termina más temprano. |
| Viandas que no se venzan | Para cada día, comer la vianda disponible con vencimiento más próximo. |
| Playlist creciente con límite por artista | Mantener factibilidad de intensidad y contador por artista; justificá cuidadosamente el criterio pedido. |

Para intervalos, la prueba intuitiva es de intercambio: si una solución óptima comienza con una película que termina después que la elegida por el voraz, se puede reemplazar por la que termina antes sin reducir la cantidad de películas posibles después.

Advertencia importante del PDF: un criterio “parece razonable” no implica que sea óptimo. La moneda con denominaciones `4,3,1` y monto `6` muestra que tomar siempre la mayor da `4+1+1`, aunque `3+3` es mejor. No inventes un voraz para un problema tipo mochila 0/1 sin justificarlo: muchos se resuelven por backtracking o DP.

---

## 7. Backtracking

Backtracking explora elecciones y devuelve el mejor resultado entre alternativas factibles. En los finales, la respuesta esperada comienza por definir con precisión una función matemática.

### Plantilla para elegir o no elegir objetos

Definí, por ejemplo:

$$F(i, r_1, r_2, \ldots)$$

como el máximo beneficio alcanzable usando los elementos desde `i` hasta `n`, teniendo disponibles recursos `r_1`, `r_2`, etc.

La forma típica es:

$$
F(i,r)=
\begin{cases}
0 & \text{si } i>n,\\
\max(F(i+1,r),\ valor_i+F(i+1,r-costo_i)) & \text{si el elemento cabe},\\
F(i+1,r) & \text{si no cabe.}
\end{cases}
$$

Si un estado es imposible, devolvé $-\infty$ (para maximizar) o $+\infty$ (para minimizar). Así evitás tratar una solución inválida como si valiera cero.

### Recursos múltiples

Para el final de ejercicios de gimnasio, una definición adecuada es:

$$F(i,b,z,p)$$

Máximo valor usando ejercicios `i..n`, con capacidad restante de brazos `b`, zona media `z` y piernas `p`. Hay dos ramas: no elegir `i`, o elegirlo si respeta las tres capacidades.

### Elegir exactamente `K`

En propuestas políticas, el estado debe incluir cuántas faltan:

$$F(i,k,m)$$

Máxima satisfacción al considerar propuestas `i..N`, debiendo elegir exactamente `k` y con desagrado disponible `m`.

Casos esenciales:

- `k = 0`: resultado `0`.
- `i > N` y `k > 0`: imposible, devolver $-\infty$.
- Rama no tomar: `F(i+1,k,m)`.
- Rama tomar, si `q_i <= m`: `p_i + F(i+1,k-1,m-q_i)`.

### Tres alternativas por objeto

En el final de proyectos hay tres opciones: no tomar, tomar solo, tomar con ayuda. La recurrencia debe contener las **tres** alternativas factibles:

$$
F(i,h)=\max\left(
F(i+1,h),
p_i+F(i+1,h-h_i),
\left\lfloor\frac{p_i}{2}\right\rfloor+F\left(i+1,h-\left\lfloor\frac{h_i}{2}\right\rfloor\right)
\right)
$$

Se descartan de ese máximo las alternativas que exceden las horas disponibles.

### Caminos de tablero

El estado suele ser `F(fila, columna, puntaje_actual)` o, si se reformula correctamente, `F(fila, columna)` con el mejor puntaje acumulable. Desde una celda se prueban las columnas permitidas de la fila siguiente: izquierda, misma columna y derecha, verificando límites y que el puntaje nunca sea negativo.

### Errores frecuentes

- No explicar qué calcula la función.
- Olvidar la alternativa “no tomar”.
- Olvidar una restricción en el estado (por ejemplo, `K` o una de tres capacidades).
- Usar `0` para una solución imposible al maximizar: puede ganar indebidamente a una solución válida negativa.
- Definir la recurrencia sin escribir la llamada principal, por ejemplo `F(1,B,Z,P)`.

---

## 8. Programación dinámica

DP es la forma iterativa de calcular una recurrencia cuando hay subproblemas repetidos. Guarda resultados en una tabla en vez de recalcularlos.

### Cómo pasar de backtracking a DP

1. Conservá la definición de estado `F(...)`.
2. Cada parámetro discreto se vuelve una dimensión de la tabla.
3. Inicializá los casos base.
4. Llená en un orden donde las celdas requeridas por la recurrencia ya estén calculadas.
5. La celda final es la llamada principal de backtracking.

Ejemplo: si el estado es $F(i,h)$, usá una tabla `dp[0..n+1, 0..H]`. Si las dependencias usan `i+1`, llená `i` de `n` hacia `1`. Si usan `i-1`, llená de `1` hacia `n`.

### Cómo responder las tres preguntas típicas

**¿Dimensiones?** Decilas y explicá qué representa cada eje. Para proyectos: `(n+1) × (H+1)`.

**¿Orden de llenado?** Derivalo de las dependencias. Si `dp[i,h]` lee `dp[i+1,...]`, filas desde `n` hacia `1`. Si lee una cantidad menor en la misma fila, columnas de menor a mayor; si es un problema 0/1 que lee la fila anterior, el sentido de columnas puede variar sin afectar esa dependencia.

**¿Se puede llenar de otra forma?** Sí, si toda celda consultada está lista antes de usarla. Explicá el orden alternativo y verificá dependencias, no respondas sólo “sí”.

### Ejemplos del teórico

- Fibonacci: vector; casos base `f[0]=0`, `f[1]=1`; luego hacia adelante. Pasa de exponencial a lineal.
- Cambio de monedas: matriz `cam[i,j]`, donde `i` representa denominaciones disponibles y `j` el monto. La primera columna vale 0; la fila con cero denominaciones vale infinito para montos positivos. Se llena fila por fila y dentro de cada fila de izquierda a derecha porque se consulta `cam[i,j-d[i]]`.

### Diferencia clave: backtracking vs DP

| Backtracking | Programación dinámica |
| --- | --- |
| Expresa decisiones recursivas. | Calcula esos estados una vez y los almacena. |
| Puede repetir subproblemas; frecuentemente exponencial. | Usa tiempo proporcional al número de estados por transiciones. |
| Es ideal para obtener la recurrencia. | Es ideal cuando el espacio de estados es manejable. |

---

## 9. Ordenamiento y divide y vencerás

### Ordenación por selección

Para cada posición `i`, busca la posición del mínimo en `a[i..n]` y hace `swap`. Mantiene el invariante: `a[1..i-1]` contiene los elementos más pequeños ya ordenados.

Número de comparaciones:

$$
(n-1)+(n-2)+\cdots+1 = \frac{n(n-1)}{2} = \Theta(n^2).
$$

### Inserción

Mantiene un prefijo ordenado e inserta el nuevo elemento en su posición. Es muy bueno si el arreglo ya está casi ordenado; peor caso cuadrático.

### Merge sort

Divide el arreglo en dos mitades, ordena cada una recursivamente y las intercala. La combinación es lineal por nivel y hay `log n` niveles: $\Theta(n\log n)$.

### Quick sort

Particiona alrededor de un pivote; luego ordena ambas particiones. Promedio $\Theta(n\log n)$ y peor caso $\Theta(n^2)$ si las particiones quedan muy desbalanceadas.

### Forma general de divide y vencerás

```text
fun solve(problem) ret solution
    if small(problem) then
        solution := direct_solution(problem)
    else
        left, right := divide(problem)
        solution := combine(solve(left), solve(right))
    fi
end fun
```

Características: subproblemas del mismo tipo, caso base, llamadas recursivas, combinación de resultados y, normalmente, división balanceada. Ejemplos de los PDFs: merge sort y quick sort.

---

## 10. Plan de estudio recomendado

1. **TADs:** escribí desde cero la especificación e implementación de Pila, Cola, Máquina de café y Liquidity Pool. Revisá para cada `proc` qué campos cambia y cuál es su `PRE`.
2. **Punteros:** dibujá listas de 0, 1, 2 y 5 nodos. Practicá insertar y borrar primero, último e intermedio.
3. **Orden:** resolvé los cuatro fragmentos de código de `finales.md` sin mirar soluciones. Para cada uno respondé “qué hace / PRE / traza / cómo / orden”.
4. **Voraz:** practicá el formato completo: criterio, factibilidad, estructura, explicación y código. Hacé especialmente interval scheduling y vencimientos.
5. **Backtracking:** para cada enunciado inventá primero el estado y escribí su significado en una oración. Recién después escribí casos base y máximo/mínimo.
6. **DP:** convertí dos recurrencias de backtracking a tabla, indicando dimensiones, inicialización, orden y respuesta final.
7. **Simulacro:** elegí uno de los finales, resolvelo en tiempo limitado y luego corregí explicaciones, precondiciones y casos borde.

## Checklist antes de entregar

- [ ] ¿Dije claramente qué calcula cada función recursiva?
- [ ] ¿Escribí la llamada principal?
- [ ] ¿Incluí casos base e imposibles?
- [ ] ¿Toda modificación usa `in/out`?
- [ ] ¿Un resultado de procedimiento usa `out` y no `ret`?
- [ ] ¿Las precondiciones están expresadas como condiciones concretas?
- [ ] ¿No uso punteros si el enunciado pide tupla/arreglo?
- [ ] ¿Traté vacía / un elemento / varios elementos cuando hay listas?
- [ ] ¿Justifiqué el orden contando una operación?
- [ ] ¿Expliqué por qué el orden de la tabla DP respeta sus dependencias?

La preparación más efectiva ahora es resolver ejercicios y recibir corrección detallada. Un buen siguiente paso es elegir uno de los finales de `finales.md` y hacerlo como simulacro, sin consultar apuntes.
