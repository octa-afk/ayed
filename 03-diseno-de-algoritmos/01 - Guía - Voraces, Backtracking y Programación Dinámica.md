---
tags:
  - algoritmos
  - voraces
  - backtracking
  - programación-dinámica
aliases:
  - Guía de diseño de algoritmos
---

# Guía para resolver problemas: voraces, backtracking y programación dinámica

> [!abstract] Idea central
> Las tres técnicas construyen soluciones a partir de decisiones. Un **voraz** se compromete con una decisión local; **backtracking** prueba alternativas y deshace decisiones; **programación dinámica (PD)** evita recalcular subproblemas repetidos. La dificultad no está en escribir el `for`: está en modelar el estado, justificar la decisión y demostrar corrección.

## 0. Cómo elegir la técnica

| Si el problema tiene... | Probá primero con... | Señal clave |
|---|---|---|
| Una elección local que parece dejar un problema del mismo tipo y puede justificarse por intercambio | Voraz | Se puede demostrar que existe un óptimo que toma la elección hecha. |
| Pocas alternativas por posición; hace falta enumerar soluciones, encontrar una o el óptimo | Backtracking | La decisión actual puede invalidarse más adelante. |
| Subproblemas que se repiten y un estado pequeño/acotado | PD | La respuesta de un estado depende de respuestas de estados menores. |
| Pesos/capacidades o montos enteros con cota manejable | PD pseudopolinomial | Por ejemplo, `O(nW)` o `O(nM)`. |
| Grafo con pesos no negativos y objetivo de camino mínimo desde una fuente | Voraz (Dijkstra) | Al extraer la distancia mínima, queda definitiva. |

> [!warning] No elijas por intuición solamente
> Ordenar no convierte a un algoritmo en voraz correcto. Para un voraz se necesita una **propiedad de elección voraz**. Para PD se necesitan **subproblemas superpuestos**; si todos los estados se visitan una sola vez, la memorización no aporta.

### Árbol de decisión rápido

1. Escribí qué es una solución, qué restricciones debe respetar y qué se optimiza.
2. ¿Hay una regla local que siempre se pueda asumir en algún óptimo? Intentá una prueba de intercambio. Si sí, voraz.
3. Si no, definí una decisión por nivel y resolvé con backtracking si el espacio es pequeño o hay poda eficaz.
4. Si el backtracking vuelve repetidamente al mismo estado (mismos parámetros que determinan el futuro), definí una tabla de PD.
5. Calculá la complejidad antes de implementar: un estado por cada `(i, W)` puede ser excelente para `W=10^4` y imposible para `W=10^9`.

## 1. Vocabulario que ordena la solución

- **Candidato:** elemento o decisión disponible para agregar (una actividad, arista, moneda, objeto).
- **Solución parcial:** decisiones tomadas hasta ahora.
- **Factible:** respeta todas las restricciones; no implica ser óptima.
- **Óptima:** factible y de valor máximo/mínimo entre todas las factibles.
- **Estado:** información mínima que determina qué decisiones futuras importan. Dos situaciones con igual estado deben tener el mismo óptimo restante.
- **Caso base:** estado cuya respuesta se conoce sin recurrencia.
- **Transición:** forma de obtener la respuesta de un estado desde estados más simples.
- **Invariante:** propiedad verdadera antes y después de cada iteración; es la base de una prueba de un algoritmo iterativo.

## 2. Algoritmos voraces

### 2.1. Qué son

Un voraz toma, en cada paso, el candidato que parece mejor según un **criterio de selección** y no revisa esa elección. Suele ser rápido (`O(n log n)` si hay que ordenar), pero sólo es correcto si el problema admite esa elección local.

Esquema:

```text
S := solución vacía
mientras queden candidatos y S no esté completa:
    c := mejor candidato según el criterio
    eliminar c de los candidatos
    si S ∪ {c} es factible:
        agregar c a S
devolver S
```

La selección y la factibilidad son conceptos distintos. Por ejemplo, en selección de actividades se selecciona la que termina antes; es factible agregarla sólo si no se superpone con la última elegida.

### 2.2. Receta de resolución

1. **Modelá:** indicá entradas, salida, restricciones y función objetivo.
2. **Proponé el criterio:** “elijo el intervalo que termina antes”, no “elijo el mejor”.
3. **Elegí representación:** ordenar por fin, heap de mínimos/máximos, `Union-Find`, lista de adyacencia, etc.
4. **Describí factibilidad:** qué condición se verifica antes de agregar.
5. **Demostrá seguridad:** prueba por intercambio o elección voraz.
6. **Deducí complejidad:** costo de ordenar + recorrido + estructura auxiliar.

### 2.3. Cómo probar un voraz: argumento de intercambio

La forma más habitual:

1. Sea `g` el elemento elegido por el algoritmo en el primer paso.
2. Considerá una solución óptima cualquiera `O`.
3. Si `g ∈ O`, perfecto. Si no, identificá en `O` un elemento `o` compatible con reemplazarlo.
4. Probá que reemplazar `o` por `g` conserva la factibilidad y no empeora el objetivo.
5. Concluí que existe un óptimo que empieza con `g`.
6. El resto es el mismo problema, reducido: aplicá inducción.

> [!example] Selección de actividades
> Si `g` es la actividad compatible de menor tiempo de finalización y un óptimo toma primero `o`, entonces `fin(g) ≤ fin(o)`. Cambiar `o` por `g` no bloquea ninguna actividad posterior que `o` permitía. Por eso hay un óptimo que toma `g`; se repite con las actividades que empiezan después de `fin(g)`.

### 2.4. Patrones clásicos

| Problema | Criterio correcto | Estructura / complejidad | Trampa común |
|---|---|---|---|
| Máximo número de intervalos no solapados | Menor hora de finalización | Ordenar por fin; `O(n log n)` | Elegir el que empieza antes o dura menos. |
| Mínimo número de puntos que cubren intervalos | Tomar el final del intervalo no cubierto que termina antes | Ordenar por fin; `O(n log n)` | Tomar el inicio. |
| Programar trabajos con plazo y ganancia (una unidad) | Ganancia descendente y ubicar lo más tarde posible | DSU / arreglo de slots | Ubicarlo lo más temprano posible. |
| Fraccionar mochila | Mayor `valor/peso` | Ordenar por razón; `O(n log n)` | Usarlo en mochila 0/1. |
| MST | Kruskal: arista más barata que no forme ciclo; Prim: arista más barata que expanda el árbol | DSU / heap | Confundir MST con camino mínimo. |
| Dijkstra | Vértice no fijado con menor distancia tentativa | Heap; `O((V+E)log V)` | Usar aristas de peso negativo. |
| Huffman | Unir siempre los dos pesos mínimos | Min-heap; `O(n log n)` | Unir los dos máximos. |

### 2.5. Ejemplo: selección de actividades

Cada actividad tiene inicio `s[i]` y fin `f[i]`; se busca maximizar la cantidad de actividades compatibles. Supongamos que si una termina el día `d`, otra puede comenzar en `d` (si no, reemplazar `>=` por `>`).

```text
ordenar actividades por f ascendente
elegidas := []
fin_última := -∞
para cada actividad a en orden:
    si a.inicio >= fin_última:
        agregar a a elegidas
        fin_última := a.fin
devolver elegidas
```

**Invariante:** después de procesar las primeras `k` actividades, `elegidas` es una selección compatible máxima entre esas `k` y, entre las máximas, termina lo más temprano posible. Esto permite que queden tantas opciones como sea posible.

### 2.6. Ejemplo: Dijkstra

Mantiene `dist[v]`, la menor distancia conocida desde el origen. Al extraer de la cola de prioridad el vértice `u` con menor `dist`, esa distancia es óptima si todos los pesos son no negativos.

```text
para v en V: dist[v] := ∞; padre[v] := NIL
dist[origen] := 0
pq := heap mínimo con (0, origen)
mientras pq no sea vacía:
    (du, u) := extraer_mínimo(pq)
    si du != dist[u]: continuar       // entrada vieja
    para cada arista (u, v, w):
        si dist[u] + w < dist[v]:
            dist[v] := dist[u] + w
            padre[v] := u
            insertar (dist[v], v) en pq
```

> [!danger] Pesos negativos
> Dijkstra puede fijar un vértice antes de descubrir un camino mejor que usa una arista negativa. Usá Bellman-Ford (o Floyd-Warshall para todos los pares), según el problema.

### 2.7. Cuándo un voraz falla

- **Mochila 0/1:** elegir primero mayor `valor/peso` puede impedir una combinación mejor. La versión fraccionaria sí admite ese criterio.
- **Cambio de monedas arbitrario:** tomar la mayor moneda posible no siempre minimiza cantidad. Con monedas `{1, 3, 4}` y monto `6`, el voraz devuelve `4+1+1`, pero `3+3` es mejor.
- **Camino mínimo con pesos negativos:** falla Dijkstra.

Un contraejemplo útil es pequeño, respeta todas las restricciones y compara explícitamente el resultado voraz con una solución factible mejor.

## 3. Backtracking

### 3.1. Idea y árbol implícito

Backtracking explora un árbol de decisiones sin construirlo entero en memoria. Cada nodo es una solución parcial; cada arista toma una decisión; una hoja es una solución completa o un estado inválido. Se hace DFS: elegir, explorar, deshacer.

Sirve para:

- encontrar **una** solución (por ejemplo, un sudoku);
- enumerar todas las soluciones;
- decidir si existe una solución;
- buscar una solución óptima cuando no hay mejor estructura disponible.

En el peor caso suele ser exponencial: no es un defecto de la implementación sino del espacio de posibilidades. La poda y un buen orden de decisiones son esenciales.

### 3.2. Plantilla general

```text
resolver(estado):
    si estado es solución completa:
        registrar / comparar con mejor solución
        devolver

    para cada decisión d posible desde estado:
        si d es factible:
            aplicar d
            si no se puede podar:
                resolver(nuevo estado)
            deshacer d
```

La operación **deshacer** debe dejar el estado exactamente como estaba antes de aplicar. Si se usa un arreglo mutable, restaurá la celda; si se usan conjuntos, insertá/eliminá en pares. Otra opción segura es pasar copias, pero suele consumir más tiempo y memoria.

### 3.3. Las cinco piezas que hay que definir

1. **Estado:** datos mínimos de la solución parcial (ej.: fila actual y columnas/diagonales ocupadas).
2. **Decisión:** qué se elige en cada nivel (ej.: columna de la reina de la fila `r`).
3. **Factibilidad:** condición local que evita continuar por soluciones inválidas.
4. **Caso base:** cuándo se tiene una solución completa y cómo se informa/mejora.
5. **Poda:** condición que certifica que ningún descendiente puede mejorar o completar la solución.

### 3.4. Tipos de poda

- **Por factibilidad:** viola una restricción ahora. Ej.: dos reinas comparten diagonal.
- **Por cota (branch and bound):** aun en el mejor caso, la rama no supera la mejor solución conocida.
- **Por imposibilidad:** faltan recursos/posiciones para completar lo requerido.
- **Por simetría:** evita explorar soluciones equivalentes (con cuidado de no eliminar soluciones distintas si hay que enumerarlas).
- **Por memoización:** si el mismo estado ya fue resuelto, guardar su resultado lo transforma gradualmente en PD.

> [!tip] Ordenar cambia mucho el tiempo
> Para hallar una solución, elegí primero la variable más restringida (MRV: *minimum remaining values*). Para optimizar, explorá primero opciones prometedoras para encontrar pronto una buena cota. La corrección no cambia; el rendimiento sí.

### 3.5. Ejemplo: N reinas

Ubicar una reina por fila. Para una posición `(fila, col)`, las diagonales se identifican por `fila-col` y `fila+col`.

```text
buscar(fila):
    si fila = n:
        registrar solución
        devolver
    para col := 0 hasta n-1:
        d1 := fila - col + (n-1)
        d2 := fila + col
        si no usadaCol[col] y no usadaDiag1[d1] y no usadaDiag2[d2]:
            colocar reina en (fila, col)
            marcar col, d1, d2
            buscar(fila + 1)
            desmarcar col, d1, d2
            quitar reina
```

El chequeo de factibilidad es `O(1)` con arreglos booleanos, en lugar de recorrer las reinas ya ubicadas. En el peor caso es aproximadamente `O(n!)`, pero la poda reduce mucho la exploración real.

### 3.6. Ejemplo: mochila 0/1 por backtracking

Para cada objeto `i`, las ramas son no tomarlo o tomarlo si entra. Para maximizar valor, guardar `mejorValor` y una copia de las elecciones cuando se lo mejora.

```text
bt(i, peso, valor):
    si i = n:
        actualizar mejor si valor es mayor
        devolver
    si valor + cotaSuperior(i, capacidad-peso) <= mejorValor:
        devolver

    bt(i+1, peso, valor)                 // no tomar
    si peso + w[i] <= capacidad:
        tomar[i] := verdadero
        bt(i+1, peso+w[i], valor+v[i])   // tomar
        tomar[i] := falso
```

Una cota válida puede obtenerse llenando la capacidad restante con objetos fraccionables ordenados por `valor/peso`; como permite más libertad que la mochila 0/1, es un límite superior seguro.

### 3.7. Errores habituales en backtracking

- No deshacer una marca, contador o celda antes de volver.
- Actualizar el mejor resultado en una solución parcial cuando sólo las completas son válidas.
- Podar con una cota que no es segura: se puede perder el óptimo.
- Copiar la referencia de una solución mutable como “mejor”; luego cambia al seguir explorando. Copiá los valores.
- Declarar éxito demasiado pronto: si se necesita el óptimo, no se puede cortar al hallar la primera solución (salvo que el orden garantice optimalidad).

## 4. Programación dinámica (PD)

### 4.1. Cuándo aplica

PD es apropiada cuando se cumplen ambas propiedades:

1. **Subestructura óptima:** una solución óptima se arma a partir de soluciones óptimas de subproblemas.
2. **Subproblemas superpuestos:** distintos caminos de decisión llegan al mismo estado y lo recalcularían.

No es “hacer una tabla”. Es definir una función de estado correcta y calcular cada estado una sola vez.

### 4.2. Método de diseño en siete pasos

1. Definí `dp[estado]` con una frase completa y precisa.
2. Elegí el objetivo: máximo, mínimo, cantidad, booleano, costo, etc.
3. Escribí los casos base y el valor imposible (`∞`, `-∞`, `false`, según corresponda).
4. Separá las decisiones posibles y escribí la recurrencia.
5. Verificá que cada estado de la derecha sea más pequeño/ya calculado.
6. Elegí implementación: **memoización** (top-down) o **tabulación** (bottom-up).
7. Si hace falta la solución y no sólo su valor, guardá decisiones o reconstruí comparando estados.

> [!important] La definición evita la mayoría de errores
> `dp[i][j] = mejor valor usando los primeros i objetos y capacidad máxima j` no es lo mismo que “capacidad exactamente j”. Escribí esa oración antes de toda fórmula: determina bases, desigualdades y respuesta final.

### 4.3. Top-down vs. bottom-up

| Enfoque | Ventajas | Riesgos |
|---|---|---|
| Memoización (recursivo) | Sigue naturalmente la recurrencia; sólo visita estados necesarios | Profundidad de pila; olvidar guardar un resultado; overhead recursivo. |
| Tabulación (iterativo) | Sin recursión; orden de cálculo visible; facilita compresión de memoria | Hay que encontrar un orden válido y llenar quizá estados innecesarios. |

### 4.4. Valores sentinela

- Para un **mínimo**, un estado imposible vale `∞`; nunca sumes a `∞` sin chequearlo si puede desbordar.
- Para un **máximo**, un estado imposible vale `-∞` (o una marca explícita).
- Para una **decisión**, usar `false/true`.
- Para contar formas, una forma imposible vale `0`; cuidado con el módulo si el enunciado lo pide.

### 4.5. Ejemplo base: mochila 0/1

Objetos `1..n`, peso `w[i]`, valor `v[i]`, capacidad `W`. Definición:

`dp[i][c]` = máximo valor usando los primeros `i` objetos sin exceder capacidad `c`.

```text
para c := 0 hasta W: dp[0][c] := 0
para i := 1 hasta n:
    para c := 0 hasta W:
        dp[i][c] := dp[i-1][c]                 // no tomar i
        si w[i] <= c:
            dp[i][c] := max(dp[i][c], v[i] + dp[i-1][c-w[i]])
respuesta := dp[n][W]
```

Complejidad: tiempo `O(nW)`, memoria `O(nW)`. Es pseudopolinomial: depende de la magnitud numérica de `W`, no sólo de la cantidad de bits de entrada.

**Reconstrucción:** desde `(n,W)`, si `dp[i][c] != dp[i-1][c]`, el objeto `i` fue tomado; agregarlo y hacer `c := c-w[i]`. En caso de empate, cualquiera de las alternativas óptimas sirve, salvo que el enunciado exija un desempate.

**Memoria `O(W)`:**

```text
dp[0..W] := 0
para i := 1 hasta n:
    para c := W hasta w[i]:       // ¡hacia atrás!
        dp[c] := max(dp[c], v[i] + dp[c-w[i]])
```

> [!danger] Dirección del bucle
> En mochila **0/1**, recorrer `c` hacia atrás evita usar el objeto `i` más de una vez. En mochila **ilimitada**, recorrer hacia adelante es justamente lo correcto, porque se permite reutilizarlo.

### 4.6. Cambio de monedas: distinguir tres problemas

Con denominaciones `d[1..n]` y monto `M`:

| Pregunta | Estado / transición típica | Base |
|---|---|---|
| Mínima cantidad de monedas (ilimitadas) | `dp[m] = min(1 + dp[m-d])` para `d ≤ m` | `dp[0]=0`; imposible = `∞` |
| ¿Se puede formar el monto? | `dp[m] = OR(dp[m-d])` | `dp[0]=true` |
| Número de combinaciones (sin importar orden) | por cada moneda `d`, `dp[m] += dp[m-d]` para `m` ascendente | `dp[0]=1` |

Para mínimo número:

```text
dp[0] := 0; dp[1..M] := ∞
para m := 1 hasta M:
    para cada d en denominaciones:
        si d <= m y dp[m-d] != ∞:
            dp[m] := min(dp[m], 1 + dp[m-d])
```

Si `dp[M] = ∞`, el monto no puede formarse. Para recuperar monedas, guardá `ultimaMoneda[m]` cuando mejora `dp[m]` y restá hasta llegar a 0.

### 4.7. Subsecuencia común más larga (LCS)

Para cadenas `A` y `B`:

`dp[i][j]` = longitud de una LCS entre los prefijos `A[0..i)` y `B[0..j)`.

```text
dp[0][j] := 0; dp[i][0] := 0
para i := 1 hasta |A|:
    para j := 1 hasta |B|:
        si A[i-1] = B[j-1]:
            dp[i][j] := 1 + dp[i-1][j-1]
        si no:
            dp[i][j] := max(dp[i-1][j], dp[i][j-1])
```

Para reconstruir, partir de `(n,m)`: si los caracteres coinciden, agregar ese carácter y ir en diagonal; si no, ir a la celda vecina con el mismo valor máximo. La respuesta se obtiene al revés.

### 4.8. Distancia de edición

`dp[i][j]` = mínimo número de inserciones, borrados y reemplazos para convertir `A[0..i)` en `B[0..j)`.

- Bases: `dp[i][0]=i`, `dp[0][j]=j`.
- Si `A[i-1]=B[j-1]`: `dp[i][j]=dp[i-1][j-1]`.
- Si no: `1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])` (borrar, insertar, reemplazar).

### 4.9. Caminos en grillas y DAGs

Para costo mínimo desde `(0,0)` a `(i,j)` moviendo abajo/derecha:

`dp[i][j] = costo[i][j] + min(dp[i-1][j], dp[i][j-1])`.

Inicializá cuidadosamente primera fila y columna. Si hay obstáculos, su estado puede ser imposible (`∞` para mínimo, `0` para contar caminos). En un DAG, la misma idea se calcula en orden topológico: cada arista relaja un estado futuro desde uno ya resuelto.

### 4.10. Interval DP

Útil si el subproblema es un segmento `i..j`: multiplicación de matrices, cortes óptimos, triangulación, juego de extremos.

```text
para longitud := 1 hasta n:
    para i := 0 hasta n-longitud:
        j := i + longitud - 1
        dp[i][j] := combinar soluciones dp[i][k] y dp[k+1][j]
```

El orden por longitud garantiza que los intervalos chicos ya estén disponibles.

### 4.11. Más patrones de estado

| Familia | Estado frecuente | Decisión |
|---|---|---|
| Prefijos de secuencias | `dp[i]` o `dp[i][j]` | tomar/no tomar, alinear, cortar |
| Capacidad/monto | `dp[i][c]` o `dp[c]` | incluir objeto/moneda |
| Grilla | `dp[f][c]` | predecesor permitido |
| Subconjuntos pequeños | `dp[mask][i]` | último elemento / próximo elemento |
| Árbol | `dp[u][estado_del_padre]` | tomar o no tomar el nodo |
| Intervalos | `dp[l][r]` | punto de corte `k` |

> [!tip] Prueba de estado mínimo
> Preguntate: “si dos ejecuciones llegan con estos mismos valores, ¿el conjunto de decisiones futuras y su respuesta óptima son idénticos?”. Si no, falta información en el estado. Si sí pero guardás más datos, quizá la tabla sea innecesariamente grande.

## 5. Correctitud: qué escribir en un examen

### Voraz

1. Enunciá el criterio.
2. Demostrá que la primera elección es segura (intercambio, *stays ahead* o propiedad de corte).
3. Mostrá que el subproblema restante tiene la misma forma.
4. Concluí por inducción.

### Backtracking

1. Mostrá que cada llamada representa una solución parcial factible.
2. Mostrá que se consideran todas las decisiones factibles posibles.
3. Mostrá que toda solución completa factible aparece en una hoja.
4. Justificá cada poda: sólo elimina ramas sin solución o sin posibilidad de mejorar.
5. Por lo tanto, registrar el mejor de las hojas devuelve un óptimo (o se encuentra una solución si existe).

### PD

1. Definí semánticamente `dp[estado]`.
2. Probá casos base.
3. Para un estado cualquiera, separá exhaustivamente las decisiones posibles.
4. Mostrá que la transición elige el mejor resultado entre ellas y usa estados correctamente resueltos.
5. Inducción en el orden de llenado (índice, suma de índices, longitud de intervalo, orden topológico).

## 6. Checklist práctico antes de entregar

- [ ] ¿La salida pide valor óptimo, una solución, todas las soluciones o sólo decidir existencia?
- [ ] ¿Definí claramente qué significan índices, inclusive/exclusive y si un intervalo `[a,b]` permite tocarse en `b`?
- [ ] ¿Contemplé entradas vacías, capacidad/monto 0, imposibilidad, empates y elementos repetidos?
- [ ] ¿El algoritmo mantiene factibilidad en cada paso?
- [ ] ¿La complejidad incluye ordenamiento, heap, tabla y/o reconstrucción?
- [ ] ¿Si guardo una solución mutable, la copié al actualizar la mejor?
- [ ] ¿Las condiciones de poda son necesarias y seguras?
- [ ] ¿Probé casos mínimos y un caso que contradiga la heurística alternativa más tentadora?

## 7. Estrategia para interpretar enunciados

1. **Traducí el relato:** escribí variables, dominios y restricciones. “Se presta desde `p` hasta `r` y el siguiente recién al día siguiente” significa compatibilidad `p_siguiente > r_anterior`.
2. **Clasificá el objetivo:** máximo número, mínimo costo, valor máximo, contar configuraciones, factibilidad.
3. **Detectá la unidad de decisión:** un intervalo, un objeto, una posición, una arista, una moneda.
4. **Buscá el recurso limitante:** tiempo, capacidad, monto, posición, vértices restantes. Suele formar parte del estado o de la condición de factibilidad.
5. **Elegí y justificá:** no basta con nombrar la técnica; explicá por qué cubre todas las alternativas o por qué la elección local es segura.

## 8. Complejidad: lectura rápida

| Técnica / estructura | Tiempo típico | Memoria típica |
|---|---:|---:|
| Voraz con ordenamiento | `O(n log n)` | `O(n)` o según salida |
| Dijkstra con heap binario | `O((V+E) log V)` | `O(V+E)` |
| Backtracking con `b` decisiones y profundidad `d` | `O(b^d)` peor caso | `O(d)` más estado auxiliar |
| PD tabla `n × W` | `O(nW)` | `O(nW)`; a veces `O(W)` |
| PD de dos cadenas `n × m` | `O(nm)` | `O(nm)`; a veces una fila |
| Interval DP con todos los cortes | `O(n^3)` | `O(n^2)` |

> [!note] Pseudopolinomial no significa polinomial
> `O(nW)` es polinomial en el valor de `W`; si `W` viene codificado en binario, su tamaño de entrada es `log W`. Siempre compará con las cotas del enunciado.

## 9. Resumen para memorizar

- **Voraz:** elegir, comprobar factibilidad, no volver atrás. Se demuestra con elección segura.
- **Backtracking:** elegir, explorar, deshacer. Se demuestra que explora todas las alternativas no podadas.
- **PD:** definir estado, base, transición y orden de cálculo. Se demuestra por inducción sobre estados.
- Si un voraz no tiene prueba, no es una solución: es una hipótesis.
- Si el estado de PD no cabe en la memoria/tiempo, hay que reformular o cambiar de técnica.
- La reconstrucción de la solución debe diseñarse desde el principio si el enunciado la exige.

## 10. Ejercicios de entrenamiento sugeridos

Para cada ejercicio, antes de programar, escribí: criterio/estado, caso base, transición o factibilidad, prueba de corrección y complejidad.

1. Seleccionar la mayor cantidad de reuniones compatibles.
2. Dar un contraejemplo del voraz de mayor moneda para denominaciones arbitrarias.
3. Resolver mochila 0/1 con backtracking y luego con PD; comparar estados repetidos.
4. Contar formas de subir `n` escalones con pasos de 1 o 2; luego generalizar a pasos permitidos.
5. Reconstruir una LCS, no sólo su longitud.
6. Implementar Dijkstra y recuperar el camino usando `padre`.
7. N reinas: encontrar una solución, contar todas y luego incorporar una poda por simetría.

