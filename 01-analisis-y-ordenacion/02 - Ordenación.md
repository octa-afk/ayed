# Algoritmos de Ordenación

Los algoritmos de ordenación pueden dividirse en dos grandes grupos:

- **Ordenación Elemental:** algoritmos simples de implementar, pero con complejidad cuadrática ($O(n^2)$).
- **Ordenación Avanzada:** utilizan la técnica de **Divide y Vencerás**, logrando una complejidad típica de $O(n\log n)$.

---

# 1. Algoritmos de Ordenación Elemental

> [!info] Selection Sort (Ordenación por Selección)
>
> **Idea**
>
> Busca el menor elemento del segmento no ordenado y lo intercambia con la primera posición del segmento aún no ordenado.
>
> **Características**
>
> - Siempre realiza $\frac{n(n-1)}{2}$ comparaciones.
> - Realiza exactamente $n-1$ intercambios.
> - Su rendimiento no depende del orden inicial del arreglo.
>
> **Complejidad**
>
> - Mejor caso: $O(n^2)$
> - Promedio: $O(n^2)$
> - Peor caso: $O(n^2)$
> - Memoria: $O(1)$
>
> **¿Cuándo conviene usarlo?**
>
> - Cuando mover elementos es costoso.
> - Cuando interesa minimizar la cantidad de intercambios.
>
> **Ventajas**
>
> - Muy simple de implementar.
> - Muy pocos intercambios.
> - No utiliza memoria auxiliar.
>
> **Desventajas**
>
> - Siempre cuesta $O(n^2)$.
> - No aprovecha arreglos parcialmente ordenados.
> - No es estable.

![[Pasted image 20260716211559.png]]

---

> [!info] Insertion Sort (Ordenación por Inserción)
>
> **Idea**
>
> Inserta cada elemento en la posición correcta dentro del segmento ya ordenado, igual que cuando ordenamos cartas en la mano.
>
> **Características**
>
> - Mejor caso: $n-1$ comparaciones.
> - Peor y promedio: aproximadamente $\frac{n^2}{2}$ comparaciones.
> - Mejor caso: ningún intercambio.
> - Muy eficiente cuando el arreglo ya está casi ordenado.
>
> **Complejidad**
>
> - Mejor caso: $O(n)$
> - Promedio: $O(n^2)$
> - Peor caso: $O(n^2)$
> - Memoria: $O(1)$
>
> **¿Cuándo conviene usarlo?**
>
> - Arreglos pequeños.
> - Arreglos casi ordenados.
>
> **Ventajas**
>
> - Muy rápido cuando el arreglo está casi ordenado.
> - Es estable.
> - No requiere memoria adicional.
>
> **Desventajas**
>
> - Muy lento para arreglos grandes.
> - En el peor caso realiza muchos desplazamientos.

![[Pasted image 20260716212038.png]]

---

# 2. Algoritmos de Ordenación Avanzada

Estos algoritmos utilizan **Divide y Vencerás**, resolviendo el problema sobre subarreglos más pequeños y luego combinando sus resultados.

---

> [!info] Merge Sort (Ordenación por Intercalación)
>
> **Idea**
>
> Divide el arreglo en dos mitades, ordena recursivamente cada una y luego las intercala para obtener un único arreglo ordenado.
>
> **Características**
>
> - Siempre mantiene el mismo rendimiento.
> - Requiere un arreglo auxiliar (`tmp`) para realizar la mezcla.
> - Es un algoritmo estable.
>
> **Complejidad**
>
> - Mejor caso: $O(n\log n)$
> - Promedio: $O(n\log n)$
> - Peor caso: $O(n\log n)$
> - Memoria: $O(n)$
>
> **¿Cuándo conviene usarlo?**
>
> - Cuando se desea garantizar siempre $O(n\log n)$.
> - Cuando es importante mantener la estabilidad.
>
> **Ventajas**
>
> - Tiempo de ejecución totalmente predecible.
> - Muy eficiente para grandes cantidades de datos.
> - Es estable.
>
> **Desventajas**
>
> - Necesita memoria auxiliar.
> - Consume más memoria que Quick Sort.

![[Pasted image 20260716212113.png]]

---

> [!info] Quick Sort (Ordenación Rápida)
>
> **Idea**
>
> Elige un pivote y reorganiza el arreglo colocando los elementos menores a un lado y los mayores al otro. Luego aplica el mismo procedimiento recursivamente.
>
> **Características**
>
> - Muy rápido en la práctica.
> - No necesita un arreglo auxiliar grande.
> - Su rendimiento depende de la elección del pivote.
>
> **Complejidad**
>
> - Mejor caso: $O(n\log n)$
> - Promedio: $O(n\log n)$
> - Peor caso: $O(n^2)$
> - Memoria: $O(\log n)$ (recursión)
>
> **¿Cuándo conviene usarlo?**
>
> - Como algoritmo general para ordenar arreglos.
> - Cuando se busca el mejor rendimiento promedio.
>
> **Ventajas**
>
> - Generalmente es el algoritmo más rápido.
> - Muy poco consumo de memoria.
> - Excelente rendimiento promedio.
>
> **Desventajas**
>
> - Puede degradarse a $O(n^2)$.
> - No es estable.
> - Depende de elegir un buen pivote.

![[Pasted image 20260716212547.png]]

---

# Comparación General

| Característica                    | Selection | Insertion |       Merge       |       Quick       |
| :-------------------------------- | :-------: | :-------: | :---------------: | :---------------: |
| Técnica                           | Selección | Inserción | Divide y Vencerás | Divide y Vencerás |
| Mejor caso                        | $O(n^2)$  |  $O(n)$   |   $O(n\log n)$    |   $O(n\log n)$    |
| Caso promedio                     | $O(n^2)$  | $O(n^2)$  |   $O(n\log n)$    |   $O(n\log n)$    |
| Peor caso                         | $O(n^2)$  | $O(n^2)$  |   $O(n\log n)$    |     $O(n^2)$      |
| Memoria extra                     |  $O(1)$   |  $O(1)$   |      $O(n)$       |    $O(\log n)$    |
| Estable                           |     ❌     |     ✅     |         ✅         |         ❌         |
| Aprovecha arreglos casi ordenados |     ❌     |     ✅     |         ❌         |         ❌         |
| Minimiza intercambios             |     ✅     |     ❌     |         ❌         |         ❌         |

---

> [!summary] ¿Cuál elegir?
>
> - **Selection Sort** → cuando interesa minimizar la cantidad de intercambios.
> - **Insertion Sort** → cuando el arreglo es pequeño o ya está casi ordenado.
> - **Merge Sort** → cuando se necesita estabilidad y garantizar siempre $O(n\log n)$.
> - **Quick Sort** → la mejor elección para ordenar arreglos en la mayoría de los casos por su excelente rendimiento promedio.

> [!summary] Casos de uso
>
> **Ejemplos extraídos de las fuentes**
>
> | Algoritmo | Ejemplo |
> | :-------- | :------ |
> | **Selection Sort** | Ordenar alfabéticamente exámenes de alumnos. |
> | **Selection Sort** | Organizar secuencias de números, palabras o cartas de un juego. |
> | **Insertion Sort** | Organizar una mano de cartas insertando cada nuevo naipe en su posición correcta. |
> | **Insertion Sort** | Ordenar el mazo de exámenes de un profesor cuando ya está casi ordenado. |
> | **Merge Sort** | Mauro y Santiago ordenan 100 exámenes cada uno y luego el profesor intercala ambos conjuntos ordenados. |
> | **Quick Sort** | Separar apellidos de la A–L y de la M–Z, ordenar cada grupo y luego combinarlos. |
> | **Radix Sort** | Aplicación del TAD Cola para ordenar datos. |
>
> ---
>
> **Ejemplos agregados (otras fuentes)**
>
> | Algoritmo | Ejemplo |
> | :-------- | :------ |
> | **Selection Sort** | Sistemas donde escribir en memoria es costoso (por ejemplo, memorias Flash), ya que minimiza los intercambios. |
> | **Merge Sort** | Ordenación externa de archivos muy grandes que no caben en memoria RAM. |