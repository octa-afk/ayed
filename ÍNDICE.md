# 📚 Índice de apuntes — Algoritmos y Estructuras de Datos II

Todo el material organizado por tema y en orden de estudio, pensado para quien empieza la materia: **primero la teoría, después los ejercicios resueltos, y recién al final la preparación de finales**.

## Cómo usar esta guía

1. **Seguí el orden numérico.** Cada carpeta es un tema (`01` → `04`) y, dentro de cada carpeta, los archivos también van numerados: primero la teoría, después los ejercicios.
2. **La numeración coincide con los prácticos.** El número de carpeta refleja la unidad del curso: el **Práctico 2.3** vive en `02-tipos-y-tads`, y los **Práctico 3.1** y **3.3** viven en `03-diseno-de-algoritmos`.
3. **Método por tema:** leé la teoría → resolvé el ejercicio del práctico *sin mirar* → compará con la solución resuelta → pasá al siguiente tema.

---

## Estructura

### `01-analisis-y-ordenacion` — Cómo medir y ordenar

| Archivo | Qué contiene |
| --- | --- |
| `01 - Orden de un algoritmo.md` | Complejidad desde cero: qué operación contar, estructuras, ciclos, división/multiplicación de la variable, recursión, sumas útiles y jerarquía de órdenes. **Empezá acá.** |
| `02 - Ordenación.md` | Ordenación elemental (selection sort, insertion sort) y avanzada (divide y vencerás), con comparación general de complejidades. |

### `02-tipos-y-tads` — Tipos de datos y tipos abstractos (**Práctico 2.3**)

| Archivo | Qué contiene |
| --- | --- |
| `01 - Constructores y Operadores.md` | Referencia rápida de los TADs clásicos: pila, cola, conjunto, diccionario, tablero y contador. |
| `02 - Tipos Abstractos de Datos (TADs).md` | Implementaciones de lista, pila y cola con arreglos, arreglos circulares y punteros, con ventajas y desventajas de cada representación. |
| `03 - Práctico 2.3 - TAD Diccionario.md` | **Ejercicio resuelto:** especificar e implementar el TAD Diccionario (árbol binario de búsqueda). |

### `03-diseno-de-algoritmos` — Voraces, backtracking y PD (**Práctico 3.1 y 3.3**)

| Archivo | Qué contiene |
| --- | --- |
| `01 - Guía - Voraces, Backtracking y Programación Dinámica.md` | La guía central para elegir técnica. Incluye cómo elegir entre voraz/backtracking/PD, vocabulario, **sección 3 = teoría de backtracking** y **sección 4 = teoría de programación dinámica**, patrones clásicos, correctitud y checklist. |
| `02 - Voraces (Greedy).md` | Teoría de voraces: concepto, cuándo conviene, monedas, mochila (0/1 y fraccionaria), Dijkstra y Prim. |
| `03 - Práctico 3.1 - Voraces.md` | **Ejercicios resueltos:** viaje con carga de combustible, rescate de ballenas, teléfono satelital, estufa a leña y playlist del DJ. |
| `04 - Práctico 3.3 - Alquiler del teléfono (voraz).md` | Extensión del ejercicio del teléfono: maximizar el dinero recaudado alquilando el equipo. |

### `04-preparacion-de-finales` — Para el examen final

| Archivo | Qué contiene |
| --- | --- |
| `01 - Guía de preparación de final.md` | Mapa de qué cae en cada final, cómo escribir respuestas que no pierdan puntos, y plan de estudio con checklist. **Leela antes de empezar a preparar.** |
| `02 - Finales (enunciados).md` | Los cuatro finales transcritos (2022-02, 2024-12, 2025-02-12, 2025-02-26), solo enunciados. |
| `03 - Ejercicios Finales (resueltos).md` | Ejercicios de finales con la resolución desarrollada: Liquidity Pool (TAD), máquina de café (TAD), viandas (voraz) y pila reversible. |
| `04 - Ejercicios de práctica estilo final.md` | Doce ejercicios nuevos con el mismo formato que los finales reales, **solo enunciados**, para practicar. |

---

## El mapa completo (teoría → práctico → final)

| Tema | Dónde está la teoría | Práctico resuelto | Qué te piden en el final |
| --- | --- | --- | --- |
| Orden de un algoritmo | `01-analisis-y-ordenacion/01` | — | Trazar código y analizar su orden |
| Ordenación | `01-analisis-y-ordenacion/02` | — | Variante de selection sort (alumnos libres) |
| TADs | `02-tipos-y-tads/01` y `/02` | `02/03` — Práctico 2.3 | Especificar + implementar con tupla (en los 4 finales) |
| Voraces | `03-diseno-de-algoritmos/01` y `/02` | `03/03` y `03/04` — Práctico 3.1 y 3.3 | Criterio, factibilidad, estructuras y código |
| Backtracking | `03-diseno-de-algoritmos/01` (sección 3) | — | Definición matemática y casos base |
| Programación dinámica | `03-diseno-de-algoritmos/01` (sección 4) | — | Dimensiones y orden de llenado de la tabla |
| Punteros y listas | `02-tipos-y-tads/02` | — | Qué hace, traza, precondiciones y orden |

---

## Otros materiales

- **`pdfs_teorico/`** — Apuntes teóricos oficiales en PDF (ordenación elemental y avanzada, tipos concretos, TADs, voraces, programación dinámica).
- **`labs/`** — Prácticos de programación en C (kickstart): diccionario, cartas, grafo, partido de fútbol, y dos parciales de ejemplo con sus enunciados en PDF.

---

## Consejos para empezar

- La **regla de oro** que se repite en todos los finales: *una respuesta correcta sin explicación pierde puntaje*. Siempre justificá.
- No empieces por los finales: recorré primero `01` → `02` → `03`; recién cuando domines esas técnicas, entrá a `04`.
- `04-preparacion-de-finales/01 - Guía de preparación de final.md` tiene un **plan de estudio recomendado** y un **checklist** para usar antes de entregar.
