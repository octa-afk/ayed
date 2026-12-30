# 1. TADs
Una Liquidity Pool es una especie de alcancía comunitaria donde las personas ponen dos tipos de monedas distintas, por ejemplo dólares y pesos, o dólares y euros, o cualquier par de monedas. En una de sus variantes, existe una constante que define el valor relativo entre las dos monedas: por ejemplo 1 dólar equivale a 1000 pesos. A esta constante le podemos llamar tasa de cambio. En todo momento dado, la Liquidity Pool (abreviaremos LP) debe contener una cantidad de monedas que respeten la tasa. Por ejemplo, considerando la tasa dólar-peso igual a 1000, si hay 20 dólares, debe también haber exactamente 20000 pesos. Una persona puede agregar liquidez, que consiste en agregar las dos monedas respetando su tasa de cambio. En el ejemplo anterior, se podrían agregar 5 dólares y 5000 pesos. Además de agregar liquidez, la LP permite intercambiar monedas. Por ejemplo, si la LP en un momento dado contiene 500 dólares y 500000 pesos, alguien puede querer cambiar 5 dólares por pesos, para lo cual agrega esa cantidad de dólares, y recibe a cambio 5000 pesos. Al finalizar la operación la LP tendrá 505 dólares y 495000 pesos. **No podría** intercambiar 600 dólares, ya que no se dispone de los 600000 pesos que se necesitan para respetar la tasa de cambio.

(a) Se debe especificar el TAD LiquidityPool el cual tendrá un único constructor que recibe el nombre de la moneda 1 que contendrá (en el ejemplo anterior, "dólar"), el nombre de la moneda 2 (en el ejemplo anterior, "peso"), y un número racional indicando la tasa de cambio.
Sus operaciones serán:

* **Agregar liquidez**: que deberá recibir un racional indicando la cantidad de la moneda 1 que se está agregando, y otro racional indicando la cantidad de la moneda 2 que se está agregando. Esta operación modifica la LP (no devuelve nada). Solo podrá ejecutarse si las cantidades que se están agregando respetan la tasa de cambio (o sea hay pre-condición).
* **Consultar nombre de la moneda 1**: que dada una LP, devuelve un string indicando el nombre de la moneda 1.
* **Consultar nombre de la moneda 2**: que dada una LP, devuelve un string indicando el nombre de la moneda 2.
* **Consultar cuántas monedas 1 hay en la LP**: que dada una LP, devuelve un número racional indicando cuántas monedas 1 contiene en ese momento.
* **Consultar cuántas monedas 2 hay en la LP**: que dada una LP, devuelve un número racional indicando cuántas monedas 2 contiene en ese momento.
* **Consultar la tasa de cambio que hay en la LP**: que dada una LP, devuelve un número racional indicando la tasa de cambio entre las monedas.
* **Intercambiar moneda 1 por moneda 2**: que deberá recibir un número racional indicando la cantidad de la moneda 1 que se quiere agregar a la LP, y devolverá un número racional indicando la cantidad de la moneda 2 que se está obteniendo. Notar que esta operación debe ser un procedimiento que también devuelve un valor (o sea, hay un argumento que es solamente out).
* **Intercambiar moneda 2 por moneda 1**: Análoga a la anterior, solo que se agrega moneda 2, y se recibe moneda 1.

(b) Se debe implementar el TAD LiquidityPool utilizando una tupla con 2 strings que indican el nombre de la moneda 1 y la moneda 2 respectivamente, y 3 floats que indican cuántas monedas hay de cada una, y la tasa de cambio. NO se deben utilizar punteros.

```
spec LiquidityPool where

Constructors

fun empty_lp() ret lp: LiquidityPool
{- crea un liquiditypool con dolar, peso y tasa de cambio-}

Operations

proc add_liquidity(in/out lp: LiquidityPool, in d: float, p: float)
{- recibe un racional de moneda 1 y un racional de moneda para agregarlas a lp. PRE: la tasa de cambio debe ser respetada -}

fun name_currency_1(lp: LiquidityPool) ret s: string
{- dada una lp devuelve un string indicando el nombre de la moneda 1 -}

fun name_currency_2(lp: LiquidityPool) ret s: string
{- dada una lp devuelve un string indicando el nombre de la moneda 2 -}

fun amount_1(lp: LiquidityPool) ret f: float
{- devuelve la cantidad de moneda 1 dentro de lp-}

fun amount_2(lp: LiquidityPool) ret f: float
{- devuelve la cantidad de moneda 1 dentro de lp-}

fun exchange_currency(lp: LiquidityPool) ret f: float
{- devuelve la tasa de cambio entre ambas monedas -}

proc 1_to_2(in lp: LiquiddityPool, in m1: float) ret m2: float
{- ingresa una cantidad de m1 para recibir m2 a la tasa de cambio -}

proc 2_to_1(in/out lp: LiquidityPool, in m1: float, out m2: float)
{- ingresa una cantidad de m2 para recibir m1 a la tasa de cambio -}

```

```
implement LiquidityPool where

type LiquidityPool tuple =
						m1: string
						m2: string
						m1_amount: float
						m2_amount: float
						ec: float
					end tuple
					
fun
						
fun empty_lp(f: string, s: string, e: float) 
ret lp: LiquidityPool
	lp.m1 := f
	lp.m2 := s
	lp.ec := e
	m1_amount:=0
	m2_amount:=0
end fun

{- PRE: PRE: m1 > 0 ∧ m2 > 0 ∧ m2 = m1 * ec-}
proc add_liquidity(in/out lp: LiquidityPool, in m1: float, m2: float)
	lp.m1 := lp.m1 + m1
	lp.m2 := lp.m2 + m2
end proc

fun name_currency_1(lp: LiquidityPool) ret s: string
	ret s:=lp.m1
end fun

fun name_currency_2(lp: LiquidityPool) ret s: string
	ret s:=lp.m2
end fun

fun amount_1(lp: LiquidityPool) ret f: float
	ret f:=lp.m1_amount
end fun

fun amount_1(lp: LiquidityPool) ret f: float
	ret f:=lp.m2_amount
end fun

fun exchange_currency(lp: LiquidityPool) ret f: float
	ret f:= lp.ec
{- devuelve la tasa de cambio entre ambas monedas -}

proc 1_to_2(in lp: LiquiddityPool, in m1: float, out m2: float)
	lp.m2 := lp.m2 - m2
	lp.m1 := lp.m1 + m1	
	m2 := lp.m1 * ec
end proc

proc 2_to_1(in lp: LiquiddityPool, in m2: float, out m1: float) 
	lp.m2 := lp.m2 + m2
	lp.m1 := lp.m1 - m1
	m1 := lp.m2 / ec
end proc
```

```
{-PRE: lp1.m2 = lp2.m1 ∧ lp1.m1/lp.ec = lp2.m2/lp.ec-}
proc doble_intercambio(in/out lp1, lp2: LiquidityPool, in q1: float, out q2: float)
	var aux: float
	
	aux:= 1_to_2(lp1, q1)
	q2:= 2_to_1(lp2, aux)
	
end proc
	


```

# TADs Café
Acabás de aprobar la materia Algoritmos y Estructuras de Datos en FaMAF y te contrataron para que diseñes e implementes el software de una máquina expendedora de café. Esta máquina ofrece cuatro tipos de cafés: café negro, café cortado, café irlandés y capuccino. Cada tipo de café requiere distintos ingredientes, los cuales están predeterminados: El café negro requiere 10 gramos de café; el café cortado requiere 10 gramos de café y 50 mililitros de leche; el café irlandés requiere 10 gramos de café, 50 mililitros de whisky y 50 mililitros de crema de leche; finalmente el capuccino requiere 10 gramos de café, 100 mililitros de leche y 5 gramos de cacao.

Se requiere especificar un TAD que represente la máquina de café, la cual debe tener constructores para crear una máquina vacía y agregar $z$ cantidad (en gramos o mililitros según corresponda) de cada ingrediente (café, leche, whisky, crema de leche y cacao) a una máquina ya existente. Además debe tener operaciones para: obtener la cantidad de café, de leche, de whisky, de crema de leche y de cacao que posee la máquina en un momento dado; servir un café negro, servir un café cortado, servir un café irlandés y servir un capuccino, las cuales solo pueden ejecutarse si los ingredientes existentes son suficientes, y al ejecutarse disminuyen los ingredientes que le quedan a la máquina.

Se pide:

- **(a)** Especificar el TAD Máquina de café, indicando constructores y operaciones con sus tipos correspondientes en el lenguaje de especificación de la materia. Se deben utilizar procedimientos para las operaciones que modifiquen la máquina de café. Utilizar variables polimórficas cuando no es necesario afectará negativamente el puntaje del ejercicio.
    
- **(b)** Implementar el TAD Máquina de café en el lenguaje de la materia utilizando como representación una tupla con naturales indicando la cantidad de cada ingrediente. Utilizar punteros cuando no es necesario afectará negativamente el puntaje del ejercicio.
    
- **(c)** El dueño de la cafetería conoce cuántos cafés de cada tipo se consumen por día y necesita poder cargar la máquina con los ingredientes necesarios de manera que se puedan servir todos los cafés. Utilizando el tipo abstracto Máquina de café, se requiere implementar un procedimiento que reciba una máquina de café y la cantidad de cafés de cada tipo que se consumen en el día, y le agregue los ingredientes necesarios para poder servir todos los cafés sin que se agote ninguno de los ingredientes.

## Especificación (V1)
#### (alta paja)

**Spec** Maquina **where**

**Constructors**

fun empty_maquina () ret m: Maquina
{- crea una maquina vacía -}

proc add_coffee(in/out m: Maquina, in z: nat)
{- agrega una cantidad $z$ de café a la maquina -}

proc add_milk(in/out m: Maquina, in z: nat)
{- agrega una cantidad $z$ de leche a la maquina -}

proc add_whisky(in/out m: Maquina, in z: nat)
{- agrega una cantidad $z$ de whiskya la maquina -}

proc add_cream(in/out m: Maquina, in z: nat)
{- agrega una cantidad $z$ de crema de leche a la maquina -}

proc add_cacao(in/out m: Maquina, in z: nat)
{- agrega una cantidad $z$ de cacao a la maquina -}

**Operations**

fun get_coffee(m: Maquina) ret z: nat
{- devuelve la cantidad de café disponible en la máquina-}

fun get_milk(m: Maquina) ret z: nat
{- devuelve la cantidad de leche disponible en la máquina-}

fun get_whisky(m: Maquina) ret z: nat
{- devuelve la cantidad de whisky disponible en la máquina-}

fun get_cream(m: Maquina) ret z: nat
{- devuelve la cantidad de crema disponible en la máquina-}

fun get_cacao(m: Maquina) ret z: nat
{- devuelve la cantidad de cacao disponible en la máquina-}

proc serve_coffee(in/out m: Maquina)
{- sirve un cafe negro y resta la cantidad de ingredientes usados -}

proc serve_irish(in/out m: Maquina)
{- sirve un cafe irlandes y resta la cantidad de ingredientes usados -}

proc serve_latte(in/out m: Maquina)
{- sirve un cafe cortado  y resta la cantidad de ingredientes usados -}

proc serve_capuccino(in/out m: Maquina)
{- sirve un capuccino y resta la cantidad de ingredientes usados -}

# Implementación

implement Maquina where

type Maquina tuple =
					cafe: nat
					leche: nat
					crema: nat
					whisky: nat
					cacao: nat
				end tuple

fun maquina_vacia() ret m: Maquina
	m.cafe:=0
	m.leche:=0
	m.crema:=0
	m.whisky:=0
	m.cacao:=0
end fun

proc agregar_cafe(in/out m: Maquina, in z: nat)
	m.cafe:= m.cafe + z
end proc

proc agregar_leche(in/out m: Maquina, in z: nat)
	m.leche:= m.leche + z
end proc

proc agregar_whisky(in/out m: Maquina, in z: nat)
	m.whisky := m.whisky + z
end proc

proc agregar_crema(in/out m: Maquina, in z: nat)
	m.crema := m.crema + z
end proc

proc agregar_cacao(in/out m: Maquina, in z: nat)
	m.cacao := m.cacao + z
end proc

fun obtener_cafe(m: Maquina) ret z: nat
	z:=m.cafe
end fun

fun obtener_leche(m: Maquina) ret z: nat
	z:= m.leche
end fun

fun obtener_whisky(m: Maquina) ret z: nat
	z:=m.whisky
end fun

fun obtener_crema(m: Maquina) ret z: nat
	z:=m.crema
end fun
fun obtener_cacao(m: Maquina) ret z: nat
	z:=m.cacao
end fun

proc servir_cafe(in/out m: Maquina)
	m.cafe:= m.cafe - 10
end proc

proc servir_cortado(in/out m: Maquina)
	m.cafe:= m.cafe - 10
	m.leche:= m.leche - 50
end proc

proc servir_cafe_irlandes(in/out m: Maquina)
	m.cafe:=m.cafe-10
	m.crema:= m.crema - 50
	m.whisky:= m.wjisky - 50 
end proc

proc servir_capuccino(in/out m: Maquina)
	m.cafe:= m.cafe-10
	m.leche:= m.leche - 100
	m.cacao:= m.cacao - 5
end proc

proc llenar_maquina(in/out m: Maquina, in caf, irl, cor, cap: nat)
	agregar_cafe(m, (10 * (cafe + irl + cor + cap)))
	agregar_leche(m, (50 * cor + 100 * cap ))
	agregar_crema(m, (50 * irl))
	agregar_whisky(m, (50 * irl))
	agregar_cacao(m, (5 * cap))
end proc



### 1. (Algoritmos voraces)

Te vas $n$ días de vacaciones al medio de la montaña, lejos de toda civilización. Llevás con vos lo imprescindible: una carpa, ropa, una linterna, un buen libro y comida preparada para $m$ raciones diarias, con $m > n$. Cada ración $i$ tiene una fecha de vencimiento $v_i$, contada en días desde el momento en que llegás a la montaña. Por ejemplo, una vianda con fecha de vencimiento 4, significa que se puede comer hasta el día número 4 de vacaciones inclusive. Luego ya está fuera de estado y no puede comerse.

Tenés que encontrar la mejor manera de organizar las viandas diarias, de manera que la cantidad que se vencen sin ser comidas sea mínima. Deberás indicar para cada día $j$, $1 \le j \le n$, qué vianda es la que comerás, asegurando que nunca comas algo vencido.

- $n$ dias de vaciones
-  $m$ raciones diarias
-  $m > n$
-  $v_i$ vencimiento, pudiendo comerse ese mismo dia inclusive

**a)**
vamos a seleccionar aquellas viandas que no vencieron pero que esten mas proximas al dia j, siempre y cuando no se haya consumido y no haya vencido. $v_i >= j$

**b)**
type Vianda  tuple =
				id: nat
				vencimiento: nat
		    end tuple

**c)**
vamos a tomar un conjunto, crear una copia para poder tomar candidatos, una vez tomados eliminados para poder buscar al siguiente.
los candidatos que cumplan el criterio de seleccion, es decir, que no se encuentren vencidos $v_i >= j$ y que estén próximos a vencer

**d)**
```
fun dieta_voraz(V: Set of Vianda, in n: nat) ret viandas_guardadas : List of Vianda

{- para recorrer la vianda primero declaramos una variable que luego copiará el conjunto ingresado V-}

var viandas_buenas: Set of Vianda
var vianda: Vianda
var dia: nat

viandas_buenas := copy_set(V)
viandas_guardadas := empty_list()
dia := 1

while length(viandas_guardadas) < n do
	descartar_vencidas(viandas_buenas)
	
	vianda:= seleccionar_vianda(viandas_buenas)
	addr(viandas_guardadas, vianda )
	
	elim(viandas_buenas, vianda)
	
	dia:= dia + 1
od

destroy(viandas_buenas)

ret viandas_guardadas

end fun
```

```
proc descartar vencidas(in/out V: Set of Vianda, in d: nat)
	var v_aux: Set of Vianda
	var vianda: Vianda
	
	v_aux:= copy(V)
	while not is_empty(v_aux) do
		vianda:= get(v_aux)
		
		if v.vencimiento > dia then
			elim(V, vianda)
		fi
		
		elim(v_aux, vianda)
	od
	
	destroy(v_aux)
	
end proc
```

```
fun seleccionar_vianda(V: Set of Vianda, dia: nat) ret vianda_elegida: Vianda
	var v_aux: Set of Vianda
	var vianda: Vianda
	var vencimiento_pronto: nat
	
	v_aux:= copy(V)
	vencimiento_pronto:= infinito
	
	while not is_empty(v_aux) do
		vianda:= get(v_aux)
		
		if vianda.vencimiento < vencimiento_pronto && vianda.vencimiento >= dia then
			vencimiento_pronto := vianda.vencimiento
			vianda_elegida:= vianda
		fi
		
		if vianda.vencimiento < dia then
			elim(V, vianda)
		fi
		
		elim(v_aux, vianda)
	od
	
	destroy(v_aux)

ret vianda_elegida

end proc	
```


# TADs, Pila Reversible

El TAD `PilaReversible` tiene los mismos constructores y las mismas operaciones que el TAD Pila, pero además tiene la operación `revertir` que dada una pila, invierte el orden de sus elementos: por ejemplo, si se aplica la operación `revertir` a la pila que tiene los elementos `|3|8|2|` (donde 3 es el tope), se obtendrá la pila `|2|8|3|` (donde 2 es el tope).

Se pide:

- **(a)** Especificar el TAD `PilaReversible` indicando precisamente sus constructores y operaciones con sus respectivos prototipos de funciones/procedimientos.
    
- **(b)** Completar la implementación del TAD `PilaReversible` de manera tal que todos sus constructores y operaciones sean de orden constante. Para ello, se debe utilizar la siguiente representación conocida como "arreglos circulares":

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
