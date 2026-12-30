
---
# Cómo calcular el orden de un algoritmo

## Paso 1. Elegí la operación a contar

Podés contar cualquier operación elemental:

- Asignaciones
- Comparaciones
- Sumas
- Llamadas recursivas

Todas llevan al mismo orden de complejidad (difieren sólo por una constante).

---

# Paso 2. Analizá cada estructura

## Sentencia simple

```text
x := 5
```

Costo:
#### $O(1)$

---

## Secuencia

```text
a := 1
b := 2
c := 3
```

Se suman los costos.
#### $1+1+1=3=O(1)$

---

## If

```text
if condicion then
    A
else
    B
fi
```

Peor caso:
#### $O(\text{condición})+\max(O(A),O(B))$


Si ambas ramas son constantes:
#### $O(1)$

---

# Paso 3. Analizá los ciclos

## Ciclo simple

```text
for i:=1 to n do
    x:=x+1
od
```

Se ejecuta exactamente **n** veces.
#### $O(n)$

---

## Dos ciclos independientes

```text
for i:=1 to n do
    for j:=1 to n do
```

Cantidad de iteraciones
#### $n\cdot n=n^2$

Orden
#### $O(n^2)$

---

## Ciclo dependiente

```text
for i:=1 to n do
    for j:=1 to i do
```

Hay que sumar
#### $1+2+\cdots+n$

Usando
#### $\sum_{i=1}^{n} i=\frac{n(n+1)}2$

Resultado
#### $O(n^2)$

---

## Dependencia cuadrática

```text
for i:=1 to n do
    for j:=1 to i^2 do
```

Se calcula
#### $\sum_{i=1}^{n} i^2$

Usando
#### $\sum_{i=1}^{n} i^2=$ $\frac{n(n+1)(2n+1)}6$


$Resultado$
#### $O(n^3)$


---

## Límite superior variable

```text
for i:=1 to n do
    for j:=i to n do
```

Cantidad de iteraciones
#### $(n-i+1)$

$Entonces$
#### $\sum_{i=1}^{n}(n-i+1)$ = $\frac{n(n+1)}2$

Orden
#### $O(n^2)$

---

# Paso 4. Si la variable se divide o multiplica

## Divide por una constante

```text
i:=n

do i>1 ->
    i:=i div 2
od
```

Cantidad de iteraciones
#### $\log_2 n$


Orden
#### $O(\log n)$


---

## Multiplica por una constante

```text
i:=1

do i<n ->
    i:=2*i
od
```

También

#### $O(\log n)$

---

# Paso 5. Eliminá constantes

Siempre.

Ejemplos

#### $3n+5=O(n)$

#### $7n^2+100n=O(n^2)$

#### $1000=O(1)$

---

# Paso 6. Quedate con el término dominante

Ejemplos

#### $n^3+n^2+n+5$

#### $↓$

#### $O(n^3)$

---

#### $n\log n+n$

#### $↓$

#### $O(n\log n)$


---

#### $5n^5+100n^2$

#### $↓$

#### $O(n^5)$

---

# Paso 7. Si el algoritmo es recursivo

Escribí la recurrencia.

Ejemplo:

```text
mergeSort(n)

mergeSort(n/2)

mergeSort(n/2)

merge
```

Produce

#### $T(n)=2T(n/2)+n$    y   $O(n\log n)$

---

# Sumas que conviene memorizar

## Constante


#### $\sum_{i=1}^{n}1=n$


---

## Lineal

#### $\sum_{i=1}^{n}i$ = $\frac{n(n+1)}2$ = $O(n^2)$


---

## Cuadrática


 #### $\sum_{i=1}^{n}i^2 =  \frac{n(n+1)(2n+1)}6  = O(n^3)$ 


---

## Cúbica


#### $\sum_{i=1}^{n}i^3$ = $\left(\frac{n(n+1)}2\right)^2$ = $O(n^4)$


---

# Jerarquía de órdenes

| Orden          | Nombre             |
| -------------- | ------------------ |
| $(O(1))$       | Constante          |
| $(O(\log n))$  | Logarítmico        |
| $(O(n))$       | Lineal             |
| $(O(n\log n))$ | Lineal-logarítmico |
| $(O(n^2))$     | Cuadrático         |
| $(O(n^3))$     | Cúbico             |
| $(O(n^k))$     | Polinómico         |
| $(O(2^n))$     | Exponencial        |
| $(O(n!))$      | Factorial          |

---

# Checklist para cualquier ejercicio

1. ¿Qué operación voy a contar?
2. ¿Hay sentencias simples? → **\(O(1)\)**
3. ¿Hay ciclos? → Contá sus iteraciones.
4. ¿Los límites dependen de otra variable? → Escribí una sumatoria.
5. ¿La variable se divide o multiplica? → **\(O(\log n)\)**.
6. ¿Hay recursión? → Escribí la recurrencia.
7. Simplificá y quedate con el término dominante.

---

# Regla de oro

- **Secuencia → sumar**
- **Ciclos anidados → multiplicar o sumar (si dependen entre sí)**
- **If → máximo de las ramas**
- **Recursión → plantear recurrencia**
- **Al final → eliminar constantes y términos menores**

