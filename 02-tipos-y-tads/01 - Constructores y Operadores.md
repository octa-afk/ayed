
### 1. TAD Pila (Stack)

Se basa en la estructura LIFO (el último en entrar es el primero en salir).

- **Constructores:**
    - `empty_stack()`: Crea una pila vacía.
    - `push(in e, in/out s)`: Agrega el elemento `e` al tope de la pila `s`.
- **Operaciones:**
    - `is_empty_stack(s)`: Devuelve verdadero si la pila está vacía.
    - `top(s)`: Devuelve el elemento en el tope.
    - `pop(in/out s)`: Elimina el elemento del tope.

### 2. TAD Cola (Queue)

Sigue la lógica FIFO (el primero en entrar es el primero en salir).

- **Constructores:**
    - `empty_queue()`: Crea una cola vacía.
    - `enqueue(in/out q, in e)`: Agrega el elemento `e` al final de la cola.
- **Operaciones:**
    - `is_empty_queue(q)`: Devuelve verdadero si la cola está vacía.
    - `first(q)`: Devuelve el primer elemento (el más viejo).
    - `dequeue(in/out q)`: Elimina el primer elemento de la cola.

### 3. TAD Conjunto (Set)

Representa una colección finita de elementos sin un orden necesariamente establecido.

- **Constructores:** `vacío` y `agregar_elemento`.
- **Operaciones:**
    - `pertenece(e, c)`: Chequea si un elemento está en el conjunto.
    - `es_vacio(c)`: Chequea si no tiene elementos.
    - `unir(c1, c2)`, `intersectar(c1, c2)` y `diferencia(c1, c2)` (generalmente como procedimientos que modifican el primer conjunto).

### 4. TAD Diccionario (Dict)

Colección de pares (Clave, Valor).

- **Constructores:** `crear_vacio` y `agregar(k, v)` (reemplaza el valor si la clave ya existe).
- **Operaciones:**
    - `es_vacio`, `pertenece_clave(k)`, `buscar_valor(k)` y `eliminar_par(k)`.
    - `obtener_claves`: Devuelve un conjunto con todas las claves.

### 5. TAD Tablero (Tanteador)

- **Constructores:** `comienzo_partido` (tanteador inicial), `nuevo_tanto_A` y `nuevo_tanto_B`.
- **Operaciones:**
    - `tanteador_en_cero`, `equipo_A_anoto`, `equipo_B_anoto`.
    - `A_va_ganando`, `B_va_ganando`, `empate`.
    - `anotar_n_tantos` y `castigar_restar_n_tantos`.

### 6. TAD Contador

Utilizado como introducción conceptual a los TADs.

- **Constructores:** `inicializar` e `incrementar`.
- **Operaciones:** `comprobar_si_valor_inicial` y `decrementar`.

¿Te gustaría que profundicemos en la implementación de alguno de estos TADs usando punteros o arreglos?