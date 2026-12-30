
> [!abstract]
> Un **algoritmo voraz (Greedy)** construye una solución **paso a paso**, eligiendo en cada etapa la opción que parece **mejor en ese momento** (óptimo local), sin reconsiderar decisiones anteriores. Su objetivo es resolver **problemas de optimización** de forma eficiente.

---

# 💰 Algoritmos Voraces (Greedy)

## 📖 Concepto

Los algoritmos voraces son una técnica de diseño utilizada para resolver **problemas de optimización**, es decir, aquellos en los que se busca:

- Minimizar un costo.
- Maximizar un beneficio.
- Encontrar el camino más corto.
- Utilizar la menor cantidad de recursos.

La idea fundamental consiste en construir la solución **incrementalmente**, tomando siempre la decisión que parece más conveniente en ese instante.

> [!info]
> La decisión tomada **es definitiva**: un algoritmo voraz **no vuelve atrás** para modificar elecciones anteriores.

---

## ⚙️ ¿Cómo funciona?

En cada paso el algoritmo:

1. Selecciona el candidato más prometedor.
2. Verifica que pueda incorporarse a la solución.
3. Lo agrega si es factible.
4. Repite hasta obtener una solución completa.

```text
Solución ← ∅

Mientras la solución no sea completa:

    elegir mejor candidato

    si es factible

        agregarlo

fin mientras
```

---

# 🧩 Componentes de un Algoritmo Voraz

Todo algoritmo voraz suele definir los siguientes elementos.

| Componente | Función |
|------------|----------|
| **Conjunto de candidatos** | Elementos que pueden formar parte de la solución. |
| **Función de selección** | Elige el mejor candidato disponible. |
| **Función de factibilidad** | Determina si agregar el candidato mantiene una solución válida. |
| **Función de solución** | Indica cuándo la solución está completa. |

> [!tip]
> El aspecto más importante de un algoritmo voraz es definir correctamente el **criterio de selección**, ya que de él depende obtener (o no) la solución óptima.

---

# ✅ Ventajas

- Muy sencillos de implementar.
- Generalmente rápidos.
- Consumen poca memoria.
- Suelen tener baja complejidad temporal.

---

# ⚠️ Desventajas

- **No siempre producen la solución óptima.**
- Una mala elección inicial puede impedir alcanzar el mejor resultado.
- Cada problema requiere demostrar que el criterio voraz es correcto.

> [!warning]
> Que un algoritmo sea voraz **no implica** que sea óptimo. Siempre debe justificarse que las decisiones locales conducen al óptimo global.

---

# 🎯 ¿Cuándo conviene usar un algoritmo voraz?

Un problema es buen candidato cuando cumple (o puede demostrarse que cumple) las siguientes propiedades:

- Existe una **elección local óptima**.
- Esa elección conduce al **óptimo global**.
- Las decisiones tomadas no necesitan modificarse posteriormente.

---

# 💵 Problema de las Monedas

## Objetivo

Pagar un monto utilizando **la menor cantidad de monedas posible**.

---

## Estrategia voraz

Elegir siempre la moneda de **mayor denominación** que no supere el monto restante.

Ejemplo:

```text
Monedas:
50 20 10 5 2 1

Monto:
87

Selección:

50
20
10
5
2
```

---

> [!warning]
> Este criterio **no siempre funciona**.

Ejemplo:

```text
Monedas:

4
3
1

Monto:

6
```

Voraz:

```text
4 + 1 + 1
```

Óptimo:

```text
3 + 3
```

---

> [!tip]
> En sistemas monetarios como el argentino o el estadounidense, este algoritmo suele funcionar porque las denominaciones fueron diseñadas para ello.

---

# 🎒 Problema de la Mochila

## Objetivo

Seleccionar objetos sin superar una capacidad máxima de peso, obteniendo el mayor valor posible.

---

## Mochila 0/1

Cada objeto:

- se toma completo,
- o no se toma.

> [!warning]
> No existe una estrategia voraz que garantice siempre la solución óptima.

---

## Mochila Fraccionaria

Los objetos pueden dividirse.

### Estrategia voraz

Elegir primero el objeto con mayor:

```text
valor / peso
```

Esta estrategia **sí garantiza** la solución óptima.

> [!example]
> Si dos objetos pesan lo mismo, conviene elegir primero el que tenga mayor valor.

---

# 🌐 Algoritmos Voraces sobre Grafos

## 🚗 Dijkstra

### Objetivo

Encontrar el **camino mínimo** desde un vértice origen hacia todos los demás.

### Idea voraz

Siempre seleccionar el vértice no visitado cuya distancia conocida sea mínima.

### Aplicaciones

- GPS.
- Redes de comunicación.
- Enrutamiento.

---

## 🌳 Prim

### Objetivo

Encontrar el **Árbol Generador Mínimo (MST)**.

### Idea voraz

Agregar siempre la arista de menor costo que conecte un nuevo vértice al árbol sin formar ciclos.

### Aplicaciones

- Redes eléctricas.
- Redes de fibra óptica.
- Diseño de carreteras.

---

# 🌍 Aplicaciones Clásicas

> [!example] Casos de uso

- 💰 Cambio de monedas.
- ⛽ Planificación de paradas para cargar combustible.
- 📅 Selección de actividades o turnos.
- 📞 Compartir recursos durante intervalos de tiempo.
- 🐋 Priorizar rescates según tiempo disponible.
- 🥖 Minimizar aperturas de un horno.
- 🚑 Maximizar rescates antes de que se agote un recurso.
- 🛰️ Cálculo de rutas y caminos mínimos.

---

# 🧠 ¿Cómo reconocer un problema voraz?

Preguntas útiles:

- ¿Puedo construir la solución paso a paso?
- ¿Cada decisión es independiente de las futuras?
- ¿Elegir siempre la mejor opción local produce la mejor solución final?

Si la respuesta es **sí**, probablemente exista un algoritmo voraz.

---

# 📌 Ideas Clave

> [!summary]
> - Un algoritmo voraz construye la solución **incrementalmente**.
> -  En cada paso elige la **mejor opción disponible**.
> - **Nunca deshace decisiones anteriores**.
> - Es muy eficiente y fácil de implementar.
> - **No garantiza** siempre la solución óptima.
> - Cuando puede demostrarse su correctitud, suele ser una de las mejores técnicas para 


