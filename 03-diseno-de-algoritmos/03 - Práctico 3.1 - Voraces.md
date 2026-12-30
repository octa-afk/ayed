# 3. Viaje con carga de combustible

## Idea voraz

La estrategia voraz consiste en **postergar la carga de combustible lo máximo posible**, es decir, recorrer la mayor cantidad de kilómetros con un tanque lleno y **cargar únicamente cuando ya no sea posible llegar a la siguiente localidad**.

Como la distancia entre dos localidades consecutivas nunca supera la autonomía del vehículo (`di ≤ A`), siempre es posible continuar el viaje realizando una carga en la localidad actual cuando sea necesario.

### Criterio de selección

En cada localidad:

- Si el combustible alcanza para llegar a la siguiente localidad, continuar el viaje.
- Si no alcanza, cargar combustible en la localidad actual y luego continuar.

---

```text
type km = nat

type localidad = nat
```

---

```text
fun viaje_optimo(A: km, distancia: array[1..n] of km)
ret paradas: List of localidad

    var pos: localidad
    var autonomia: km

    autonomia := A
    pos := 0
    paradas := empty_list()

    cargar_combustible(autonomia, pos, paradas)

    while pos < n do

        if autonomia >= distancia[pos+1] then
            avanzar(pos, autonomia, distancia)
        else
            cargar_combustible(autonomia, pos, paradas)
        fi

    od

    ret paradas

end fun
```

---

```text
proc cargar_combustible(
        in/out autonomia: km,
        in pos: localidad,
        in/out paradas: List of localidad)

    autonomia := A

    addr(paradas, pos)

end proc
```

---

```text
proc avanzar(
        in/out pos: localidad,
        in/out autonomia: km,
        in distancia: array[1..n] of km)

    autonomia := autonomia - distancia[pos+1]

    pos := pos + 1

end proc
```

---

# 4. Rescate de ballenas

## Idea voraz

Cada rescate demora un tiempo constante `t`, por lo que conviene **rescatar primero a la ballena que posee el menor tiempo restante de supervivencia**.

Después de cada rescate se actualiza el tiempo transcurrido y se eliminan del conjunto las ballenas que ya no pueden ser salvadas.

### Criterio de selección

Seleccionar siempre la ballena con **menor tiempo de supervivencia**.

### Criterio de factibilidad

Una ballena es factible de rescatar si **aún sigue viva** cuando el equipo está disponible para comenzar su rescate.

---

```text
type Ballena tuple =
    id: nat
    tiempo: nat
end tuple
```

---

```text
fun salvar_ballenas(in B: Set of Ballena, in t: nat) ret ballenas_salvadas: List of Ballena

    var ballenas_vivas: Set of Ballena
    var ballena: Ballena
    var hora: nat

    ballenas_vivas := copy_set(B)
    ballenas_salvadas := empty_list()
    hora := 0

    while not is_empty(ballenas_vivas) do

        ballena := elegir_ballena(ballenas_vivas)

        addr(ballenas_salvadas, ballena)

        elim_set(ballenas_vivas, ballena)

        hora := hora + t

        quitar_muertas(ballenas_vivas, hora)

    od

    destroy_set(ballenas_vivas)

    ret ballenas_salvadas

end fun
```

---

```text
proc quitar_muertas(in/out B: Set of Ballena, in hora: nat)
    var copia: Set of Ballena
    var ballena: Ballena

    copia := copy_set(B)

    while not is_empty(copia) do

        ballena := get(copia)

        if ballena.tiempo < hora then
            elim_set(B, ballena)
        fi

        elim_set(copia, ballena)

    od

    destroy_set(copia)

end proc
```

---

```text
fun elegir_ballena(in B: Set of Ballena) ret b: Ballena
    var copia: Set of Ballena
    var ballena: Ballena
    var min_t: nat

    copia := copy_set(B)
    min_t := infinito

    while not is_empty(copia) do

        ballena := get(copia)

        if ballena.tiempo < min_t then
            min_t := ballena.tiempo
            b := ballena
        fi

        elim_set(copia, ballena)

    od

    destroy_set(copia)

    ret b

end fun
```

# 5. Teléfono

Sos el flamante dueño de un teléfono satelital, y se lo ofrecés a tus **n amigos** para que lo lleven con ellos cuando salgan de vacaciones el próximo verano. Lamentablemente cada uno de ellos irá a un lugar diferente y en algunos casos, los períodos de viaje se superponen. Por lo tanto es imposible prestarle el teléfono a todos, pero **quisieras prestárselo al mayor número de amigos posible**. 

Suponiendo que **conoces los días de partida y regreso ( $p_i$ y $r_i$ respectivamente) de cada uno de tus amigos**, ¿cuál es el criterio para determinar, en un momento dado, a quien conviene prestarle el equipo?

Tener en cuenta que **cuando alguien lo devuelve, recién a partir del día siguiente puede usarlo otro**. Escribir un algoritmo voraz que solucione el problema.

## Idea voraz
Para prestárselo a la mayor cantidad de amigos debemos elegir aquellos que tengan el día de regreso más pronto y que aun no hayan partido. con esto logramos que el teléfono esté disponible cuanto antes para aquellos amigos que aun pueden pedirlo prestado.

```text
type Amigo      tuple =
				id: nat
				partida: nat
				regreso: nat
			end tuple
```

```code
fun prestar_telefono(in A: Set of Amigo) ret amigos_para_prestar: List of amigos

var amigo: Amigo
var dia: nat
var amigos_por_partir: Set of Amigo

dia := 0
amigos_para_prestar := empty_list
{-creamos una copia para no modificar el conjunto A, original-}
amigos_por_partir := copy_set(A)

{-vamos a recorrer el conjunto de amigos hasta que ya se hayan ido todos-}
while not is_empty_set(amigos_por_partir) do
	amigo:= elegir_amigo(amigos_por_partir)
	
	{-agregamos este amigo a la solución-}
	addr(amigos_para_prestar, amigo)
	
	{- actualizamos el calendario -}
	dia := amigo.regreso + 1
	
	{- quitamos este amigo de la lista de los amigos por partir -}
	elim_set(amigos_por_partir, amigo)
	
	{- quitamos a los amigos que ya partieron de la lista de amigos por partir -}
	quitar_ya_partidos(amigos_por_partir, dia)
od

destroy_set(amigos_por_partir)

end fun
```

```text
proc quitar_ya_partidos(in/out A: Set of Amigos, dia: nat) 
	var a_aux: Set of Amigos
	var amigo: Amigo
	
	a_aux := copy_set(A)
	while not is_empty(a_aux) do
		amigo:= get(a_aux)
		
		if amigo.partida < dia then
			elim(A, amigo)
		fi
		
		elim(a_aux,amigo)
	od
	
	destroy_set(a_aux)
	
end proc
```

```
fun elegir_amigo(in A: Set of Amigo) ret a: Amigo

	var a_aux: Set of Amigo
	var amigo: Amigo
	var regreso_mas_proximo: Nat

	regreso_mas_proximo := infinito
	a_aux := copy_set(A)
	
	while not is_empty_set(a_aux) do
		amigo := get(a_aux)
		
		if amigo.regreso < regreso_mas_proximo then
			regreso_mas_proximo := amigo.regreso
			a := amigo
		fi
		
		elim_set(a_aux, amigo)
	od

	destroy_set(a_ux)

	ret a
end fun
```

# 8. Usar leña

Usted vive en la montaña, es invierno, y hace mucho frío. Son las 10 de la noche. Tiene una voraz estufa a leña y $n$ troncos de distintas clases de madera. Todos los troncos son del mismo tamaño y en la estufa entra solo uno por vez. Cada tronco $i$ es capaz de irradiar una temperatura $k_i$ mientras se quema, y dura una cantidad $t_i$ de minutos encendido dentro de la estufa. Se requiere encontrar el orden en que se utilizarán la menor cantidad posible de troncos a quemar entre las 22 y las 12 hs del día siguiente, asegurando que entre las 22 y las 6 la estufa irradie constantemente una temperatura no menor a $K_1$; y entre las 6 y las 12 am, una temperatura no menor a $K_2$.

```
aclaración: en las clases de youtube asumen que K1 > K2, pero de no saber cual es mayor simplemente deberiamos tener un algoritmo A y un algoritmo A', que son simetricos
```
## Idea voraz
- tenemos n troncos
- cada tronco tiene una temperatura $k_i$ y tiempo $t_i$

#### Criterio de selección
- la temperatura de cada tronco es constante
- no queremos maximizar la temperatura

Por lo cual elegimos entre las 22 y las 6 los troncos que mas duren y que superen la temperatura $K_1$ y entre las 6 y 12 elegimos los troncos que mas duren y superen $K_2$.

Como $K_1 > K_2$ si hay un tronco **factible** puesto antes de las 6 significa que cumple $k_i > K_1$ y por lo tanto tambien cumple que $k_i > K_2$

	{- identificamos cada tronco con un id, minutos que puede estar encendido y temperatura que irradia, para ello creamos la tupla Troncos -}
```
type Tronco tuple =
				id: nat
				tiempo: nat
				temperatura: nat
		    end tuple
```

```
fun quemar_troncos(in T: Set of Tronco, K1: nat, K2: nat) ret troncos_seleccionados: List of Tronco
	var troncos_disponibles: Set of Tronco 
	var troncos_seleccionados: List of Tronco
	var tronco: Tronco
	var temperatura_requerida: nat
	var hora: nat
	
	troncos_seleccionados := empty_list()
	
	{-la hora la vamos a contar en minutos 60 minutos, por lo tanto las 22 son 0     minutos y las 6 equivalen a 480 minutos y las 12 a 840-}
	hora := 0
	
	troncos_disponibles := copy_set(T)
	{- tenemos que recorrer el conjunto de troncos, eligiendo vorazmente el que      mas dura -}
	while hora < 840 do
		if hora < 480 then
			temperatura_requerida := k1
		else
			temperatura_requerida := k2
		fi
		
		tronco := seleccionar_tronco(troncos_disponibles, temperatura_requerida)
		
		addr(troncos_seleccionados, tronco)
		
		elim(troncos_disponibles, tronco)
		
		hora := hora + tronco.tiempo
	od

end fun	
```

```
fun seleccionar_tronco(in T: Set of Tronco, temperatura_requerida: nat)
ret mejor_tronco: Tronco

	var mejor_tronco, t: Tronco
	var copy_t: Set of Tronco
	var max_t: nat
	
	max_t := 0
	
	copy_t := copy_set(T)
	while not is_empty(copy_t) do
		t := get_set(copy_t)
		
		if t.temperatura > temperatura_requerida && t.tiempo > max_t then 
			max_t := t.tiempo
			mejor_tronco := t
		fi
		
		elim_set(copy_t, t)
	od
	
	destroy(copy_t)
	
	ret mejor_tronco
end fun
```

# Final 02/26/2025

Sos DJ y tenés una colección de N canciones de 15 artistas diferentes, cada una puntuada con un nivel de intensidad $v_i$ con $i$ entre 1 y N. Tenés que armar un set de 30 canciones para pasar en una fiesta, de manera que la intensidad vaya creciendo desde la canción 1 a la 30, con la condición de que no podés pasar más de 3 canciones de un mismo autor. Se pide seleccionar las 30 canciones que pasarás, de manera que la suma total de intensidad sea máxima.

### a)
Indicar de manera simple y concreta, cuál es el criterio de selección voraz para construir la solución?
### b)
Indicar qué estructuras de datos utilizarás para resolver el problema.
### c)
Explicar en palabras cómo resolverá el problema el algoritmo.
### d)
Implementar el algoritmo en ele lenguaje de la materia de manera precisa.

#### a)
El ejercicio pide expresamente que maximizar la intensidad de la lista de canciones. Por lo tanto vamos a elegir las canciones más intensas siempre y cuando no haya más de tres del mismo autor

#### b) 
- Para la colección de canciones vamos a utilizar un conjunto
	**colección: Set of Canciones.**
	
- Para el set de canciones vamos a usar una lista para poder ordenar de menor a mayor intensidad
	**playlist: List of Canciones**
	
- Cada canción la vamos a definir como una tupla con id, intensidad y autor.
	**type Canciones tuple =
						id: string
						intensidad: nat
						autor: string
				 end tuple**

-  Un arreglo de contadores para cada artista, llevará la cuenta de cuantas veces se repite un artista en la playlist final

#### c) 
vamos a recorrer el conjunto tomando la canciones mas intensa, luego la segunda mas intensa, luego la tercera y asi sucesivamente hasta llegar a las 30 canciones, se tendrá en cuenta que no haya más de 3 canciones del mismo artista, en caso de que el artista ya se encuentre 3 veces entonces se buscara la siguiente mas intensa sucesivamente hasta encontrar una que no corresponda a un artista ya seleccionado 3 veces y la agregará a la izquierda para formar una playlist creciente.

#### d)
```
type Cancion tuple =
						nombre: string
						intensidad: nat
						autor: nat
			   end tuple
```

```
fun armar_playlist(in C: Set of Cancion) 
ret playlist: List of Cancion

	var coleccion: Set of Cancion
	var playlist: List of Cancion
	{-este arreglo guardara la cantidad de canciones por autor que hay dentro de     la playlist final-}
	var canciones_por_autor: Array [1..15] of nat
	var cancion: Cancion
	var i: nat
	
	playlist := empty_list()

	i := 1
	
	for i to 15 do
		canciones_por_autor[i] := 0
	od
	
	coleccion := copy_set(C)
	while length_list(playlist) < 30 do
		{-seleccionamos una cancion de la coleccion siguiendo el criterio-}
		cancion := cancion_mas_intensa(coleccion)
		
		addl(playlist, cancion)
		canciones_por_autor[cancion.autor]++ 
		
		elim(coleccion, cancion)
		
		eliminar_artistas(coleccion, canciones_por_autor)
		
	od
	destroy(coleccion)
	
	ret playlist

end fun

```

```
proc eliminar_artistas(in/out C: Set of Cancion, in a: Array[1..15] of nat) 
ret C: Set of Cancion

	var copy_c: Set of Cancion
	var cancion: Cancion
	
	copy_c := copy_set(C)
	while not is_empty(copy_c) do
		cancion := get_set(copy_c)
			
		if a[cancion.autor] = 3 then
			elim(C, cancion)
		fi
		
		elim(copy_c, cancion)
	od
	
	destroy(copy_c)
	
end fun
```

```
fun cancion_mas_intensa(in C: Set of Cancion) ret mas_intensa: Cancion
	var copy_c: Set of Cancion
	var mayor_intensidad: nat
	var mas_intensa: Cancion
	var cancion: Cancion
	
	mayor_intensidad := 0
	
	copy_c := copy_set(C)
	while not is_empty(copy_c) do
		cancion := get_set(copy_c)
		
		if cancion.intensidad > mayor_intensidad then
			mayor_intensidad := cancion.intensidad
			mas_intensa := cancion
		fi
		
		elim(copy_c, cancion)
	od
	destroy(copy_c)
	ret mas_intensa
	
end fun
```

# Versión de chatgpt

```
 fun armar_playlist(in C: Set of Cancion)  
 ret playlist: List of Cancion  
  
     var coleccion: Set of Cancion  
     var playlist: List of Cancion  
     var cant_por_autor: Array[1..15] of nat  
     var cancion: Cancion  
     var i: nat  
  
     playlist := empty_list()  
     coleccion := copy_set(C)  
  
     for i := 1 to 15 do  
         cant_por_autor[i] := 0  
     od  
  
     while length_list(playlist) < 30 and not is_empty(coleccion) do  
         cancion := cancion_mas_intensa_habilitada(coleccion,  
                                                   cant_por_autor,  
                                                   playlist)  
  
         if cancion.autor <> 0 then  
             addl(playlist, cancion)  
             cant_por_autor[cancion.autor]++  
             elim(coleccion, cancion)  
         else  
             destroy(coleccion)  
             ret empty_list()   {- No existe solución de 30 canciones -}  
         fi  
     od  
  
     destroy(coleccion)  
     ret playlist  
 end fun  
  
 fun cancion_mas_intensa_habilitada(  
     in C: Set of Cancion,  
     in cant_por_autor: Array[1..15] of nat,  
     in playlist: List of Cancion  
 )  
 ret mejor: Cancion  
  
     var copia: Set of Cancion  
     var cancion: Cancion  
     var intensidad_anterior: nat  
     var mayor: nat  
  
     mejor.autor := 0  
     mayor := 0  
  
     if not is_empty(playlist) then  
         intensidad_anterior := head(playlist).intensidad  
     else  
         intensidad_anterior := 0  
     fi  
  
     copia := copy_set(C)  
  
     while not is_empty(copia) do  
         cancion := get_set(copia)  
  
         if cant_por_autor[cancion.autor] < 3 and  
            cancion.intensidad < intensidad_anterior and  
            cancion.intensidad > mayor then  
  
             mejor := cancion  
             mayor := cancion.intensidad  
         fi  
  
         elim(copia, cancion)  
     od  
  
     destroy(copia)  
     ret mejor  
 end fun
```