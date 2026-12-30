
---

# 🛠️ Implementaciones de los TAD

> [!info]
> Un mismo TAD puede tener distintas implementaciones. La elección depende de qué operaciones sean más frecuentes y qué recursos sean importantes (tiempo, memoria o simplicidad).

---

# 📜 TAD Lista — Implementaciones

Una lista puede representarse principalmente de dos formas:

---

## Lista mediante arreglos

Representación:

```text
Lista = tuple

elementos : array[0..N-1]
tamaño : nat
```

### Funcionamiento

Los elementos se almacenan en posiciones consecutivas de memoria.

Ejemplo:

```text
[10][20][30][40]
```

---

### Ventajas

- Acceso directo por posición.

Ejemplo:

```text
elemento_at(lista,3)
```

tiene costo:

```text
O(1)
```

- Menor consumo de memoria.
- Mejor aprovechamiento de caché del procesador.

---

### Desventajas

- Tamaño máximo fijo.
- Insertar elementos en el medio requiere desplazar elementos.

Ejemplo:

Insertar `15`:

```text
Antes:

[10][20][30]

Después:

[10][15][20][30]
```

Hay que mover elementos.

Costo:

```text
O(n)
```

---

### Casos donde conviene

- Muchas consultas por posición.
- Cantidad de elementos conocida.
- Pocas inserciones o eliminaciones.

Ejemplos:

- Tablas.
- Vectores matemáticos.
- Datos ordenados que se consultan mucho.

---

## Lista mediante punteros

Representación:

```text
Nodo

elemento
siguiente
```

Ejemplo:

```text
[10|•] → [20|•] → [30|NIL]
```

---

### Ventajas

- Tamaño dinámico.
- Insertar o eliminar elementos es sencillo.

Ejemplo:

Agregar al inicio:

```text
nuevo → lista
```

Costo:

```text
O(1)
```

- No necesita reservar memoria máxima previamente.

---

### Desventajas

- Acceso secuencial.

Buscar el elemento número 100:

```text
inicio → nodo1 → nodo2 → ... → nodo100
```

Costo:

```text
O(n)
```

- Cada nodo necesita memoria adicional para almacenar el puntero.

---

### Casos donde conviene

- Muchas inserciones y eliminaciones.
- Tamaño variable.
- No se necesita acceso directo.

Ejemplos:

- Listas de tareas dinámicas.
- Implementación de pilas.
- Implementación de colas.

---

# 📚 TAD Pila — Implementaciones

Una pila puede implementarse usando una lista o un arreglo.

---

## Pila mediante arreglo

Representación:

```text
array

[10][20][30]
        ↑
       top
```

---

### Ventajas

- Acceso al tope muy rápido.

Operaciones:

```text
push → O(1)

pop → O(1)

top → O(1)
```

- Menor uso de memoria.

---

### Desventajas

- Tamaño limitado.
- Puede desperdiciar espacio si se reserva demasiado.

---

### Casos donde conviene

- Cantidad máxima conocida.
- Muchas operaciones sobre el tope.

Ejemplos:

- Pila de llamadas.
- Evaluación de expresiones.

---

## Pila mediante punteros

Representación:

```text
top

 ↓

[30|•]
[20|•]
[10|NIL]
```

---

### Ventajas

- Tamaño dinámico.
- No existe límite fijo.

---

### Desventajas

- Mayor uso de memoria.
- Gestión de memoria más compleja.

---

### Casos donde conviene

- Cantidad de elementos impredecible.
- Muchas inserciones.

---

# 🚶 TAD Cola — Implementaciones

---

## Cola mediante arreglo simple

Representación:

```text
[10][20][30]
 ↑       ↑
front   rear
```

---

### Problema

Eliminar el primer elemento obliga a desplazar:

```text
Antes:

[10][20][30]

Después:

[20][30]
```

Costo:

```text
O(n)
```

---

## Cola mediante arreglo circular

Representación:

```text
array circular

front → elementos → rear
```

Utiliza:

```text
(i+1) mod N
```

---

### Ventajas

- Aprovecha todo el espacio disponible.
- Todas las operaciones son:

```text
enqueue → O(1)

dequeue → O(1)
```

---

### Desventajas

- Implementación más compleja.
- Tamaño fijo.

---

### Casos donde conviene

- Buffers.
- Sistemas de comunicación.
- Productor-consumidor.

---

## Cola mediante punteros

Representación:

```text
front

 ↓

[10] → [20] → [30]

             ↑

            rear
```

---

### Ventajas

- Tamaño dinámico.
- Insertar y eliminar es eficiente.

---

### Desventajas

- Usa memoria adicional por punteros.

---

# 💰 TAD Conjunto — Implementaciones

---

## Conjunto mediante lista no ordenada

Ejemplo:

```text
[8,3,10,1]
```

---

### Ventajas

- Implementación sencilla.
- Agregar elementos es rápido.

---

### Desventajas

Buscar:

```text
belongs(x)
```

requiere recorrer toda la lista.

Costo:

```text
O(n)
```

---

### Casos donde conviene

- Conjuntos pequeños.
- Muchas inserciones.

---

## Conjunto mediante lista ordenada

Ejemplo:

```text
[1,3,8,10]
```

---

### Ventajas

Permite recorrer ordenadamente.

Operaciones como:

- unión.
- intersección.
- diferencia.

son más eficientes.

---

### Desventajas

Agregar un elemento puede requerir desplazar elementos.

---

### Casos donde conviene

- Muchas operaciones entre conjuntos.
- Necesidad de mantener orden.

---

## Conjunto mediante tabla hash

Representación:

```text
hash(elemento) → posición
```

---

### Ventajas

Búsqueda promedio:

```text
O(1)
```

---

### Desventajas

- No mantiene orden.
- Puede haber colisiones.

---

### Casos donde conviene

- Muchas búsquedas.
- Grandes cantidades de datos.

---

# 🌳 TAD Árbol Binario — Implementaciones

---

## Árbol mediante punteros

Representación clásica:

```text
Nodo

valor
izquierda
derecha
```

---

### Ventajas

- Representación natural.
- Tamaño dinámico.
- Fácil agregar o eliminar nodos.

---

### Desventajas

- Uso adicional de memoria.
- Puede desbalancearse.

---

### Casos donde conviene

- Árboles dinámicos.
- Sistemas jerárquicos.

Ejemplos:

- Directorios.
- Árboles de expresión.

---

## Árbol mediante arreglos

Ejemplo:

```text
       1
      / \
     2   3
```

Puede almacenarse:

```text
[1,2,3]
```

---

### Ventajas

- Acceso rápido.
- Buena utilización de memoria.

---

### Desventajas

- Difícil para árboles irregulares.
- Puede desperdiciar espacio.

---

### Casos donde conviene

- Árboles completos.
- Heaps.

---

# 📖 TAD Diccionario — Implementaciones

---

## Diccionario mediante lista

Representación:

```text
(clave,valor)

(nombre,Ana)
(edad,20)
```

---

### Ventajas

- Simple.
- Fácil de implementar.

---

### Desventajas

Buscar una clave cuesta:

```text
O(n)
```

---

## Diccionario mediante ABB

Representación:

```text
        8
       / \
      3   10
```

---

### Ventajas

Si está balanceado:

```text
buscar → O(log n)
```

Mantiene las claves ordenadas.

---

### Desventajas

Si se desbalancea:

```text
O(n)
```

---

## Diccionario mediante tabla hash

---

### Ventajas

Búsqueda promedio:

```text
O(1)
```

---

### Desventajas

- No mantiene orden.
- Manejo de colisiones.

---

### Casos donde conviene

- Bases de datos.
- Cachés.
- Tablas de símbolos.

---

# 🌐 TAD Grafo — Implementaciones

---

## Matriz de adyacencia

Representación:

```text
array[n][n]
```

Ejemplo:

```text
    A B C

A   0 1 0
B   1 0 1
C   0 1 0
```

---

### Ventajas

- Saber si existe una arista es O(1).
- Simple de implementar.

---

### Desventajas

- Consume mucha memoria:

```text
O(n²)
```

aunque haya pocas conexiones.

---

### Casos donde conviene

- Grafos pequeños.
- Grafos densos.

---

## Lista de adyacencia

Representación:

```text
A → B → C

B → A

C → A
```

---

### Ventajas

- Usa memoria proporcional a las conexiones.

Costo:

```text
O(n + m)
```

donde:

- n = vértices.
- m = aristas.

---

### Desventajas

- Consultar una arista puede ser más lento.

---

### Casos donde conviene

- Redes grandes.
- Grafos dispersos.

Ejemplos:

- GPS.
- Redes sociales.
- Internet.

---

# 🧠 Regla general para elegir implementación

> [!tip]
> La mejor implementación depende de las operaciones más frecuentes.

| Si necesitas... | Conviene usar... |
|-|-|
| Acceso rápido por posición | Arreglo |
| Muchas inserciones/eliminaciones | Punteros |
| Buscar rápidamente elementos | Hash |
| Mantener elementos ordenados | Árbol |
| Representar relaciones | Grafo |
| Estructuras jerárquicas | Árboles |

> [!summary]
> El TAD define el comportamiento, mientras que la implementación determina cómo se logra y qué costos tiene cada operación.

> [!example] 📜 Lista — Casos de uso
> Se utiliza para representar colecciones ordenadas donde importa la posición de los elementos.
>
> Ejemplos:
> - Playlist.
> - Lista de tareas.
> - Historial de navegación.
> - Carrito de compras.

---

> [!example] 📚 Pila (Stack) — Casos de uso
> Se utiliza cuando el último elemento agregado debe ser el primero en salir (**LIFO**).
>
> Ejemplos:
> - Deshacer acciones.
> - Historial del navegador.
> - Llamadas de funciones.
> - Evaluación de expresiones.

---

> [!example] 🚶 Cola (Queue) — Casos de uso
> Se utiliza cuando los elementos deben procesarse en orden de llegada (**FIFO**).
>
> Ejemplos:
> - Cola de impresión.
> - Atención de usuarios.
> - Servidores.
> - Buffers.
> - BFS en grafos.

---

> [!example] 💰 Conjunto (Set) — Casos de uso
> Se utiliza cuando importa la pertenencia de elementos y no su orden.
>
> Ejemplos:
> - Eliminar repetidos.
> - Usuarios registrados.
> - Permisos.
> - Palabras únicas.

---

> [!example] 🌳 Árbol Binario — Casos de uso
> Se utiliza para representar estructuras jerárquicas.
>
> Ejemplos:
> - Sistemas de archivos.
> - Árboles de expresión.
> - Árboles de búsqueda.
> - Estructuras de decisiones.

---

> [!example] 📖 Diccionario — Casos de uso
> Se utiliza para asociar una clave con un valor y realizar búsquedas rápidas.
>
> Ejemplos:
> - Agenda de contactos.
> - Bases de datos.
> - Cachés.
> - Tablas de símbolos.

---

> [!example] 🌐 Grafo — Casos de uso
> Se utiliza para representar objetos y las relaciones entre ellos.
>
> Ejemplos:
> - GPS.
> - Redes sociales.
> - Internet.
> - Redes informáticas.

---

> [!example] Contador — Casos de uso
> Se utiliza para almacenar y modificar una cantidad.
>
> Ejemplos:
> - Puntajes.
> - Usuarios conectados.
> - Conteo de elementos.

---

> [!example] Tablero — Casos de uso
> Se utiliza para representar un estado formado por varios valores relacionados.
>
> Ejemplos:
> - Marcadores deportivos.
> - Videojuegos.
> - Juegos de mesa.
> - Sistemas de puntuación.