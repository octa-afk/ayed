a) Especificá el TAD diccionario indicando constructores y operaciones.
**spec** Dict **of** (K,V) **where**

donde $K$ y $V$ pueden ser cualquier tipo, asegurando que $K$ tenga definida una función que chequea igualdad

```
spec Dict of (K,V) where

Constructors

fun empty_dict() ret d: 
{- crea un diccionario vacío -}

proc add_to_dict(in/out d: Dict, in k: K, v: V )
{- Agregar el par consistente de la clave k y el valor v. En caso que la clave ya se encuentre en el diccionario, se reemplaza el valor asociado por v. -}

fun is_empty(d: Dict) ret b: Bool
{- Chequear si un diccionario es vacío -}

fun belongs(d: Dict, k: K) ret b: Bool
{- Chequear si una clave se encuentra en el diccionario -}

fun get_value(d: Dict, k: K) ret v:  V 
{- Buscar el valor asociado a una clave k. Solo se puede aplicar si la misma se encuentra -}

proc elim_key(d: Dict, k: K)
{-Una operación que dada una clave k, elimina el par consistente de k y el valor asociado. Solo se puede aplicar si la clave se encuentra en el diccionario -}

fun dict_to_set(d: Dict, k: K) ret s: Set of K
{- Una operación que devuelve un conjunto con todas las claves contenidas en un diccionario -}
```

Como invariante de representación debemos asegurar que el árbol representado por la estructura sea binario de búsqueda de manera que la operación de buscar un valor tenga orden logarítmico.
Es decir, dado un nodo n, toda clave ubicada en el nodo de la derecha n.right, debe ser mayor o igual a n.key. Y toda clave ubicada en el nodo de la izquierda n.left, debe ser menor a n.key.
Debes tener especial cuidado en la operación que agrega pares al diccionario.

```
implement Dict of (K, V) where

type Node of (K, V) = tuple
						left: pointer to (Node of (K, V))
						key: K
						value: V
						right: pointer to (Node of (K, V))
					end tuple
```

```
type Dict of (K, V) = pointer to (Node of (K, V))
```

```
fun empty_dict() ret d: Dict{
	d := null
end fun
```

```
proc add_to_dict(in/out d: Dict, in k: K, v: V){
	p, p_aux: pointer to (Node of(K, V))
	new_node: pointer to (Node of(K, V))
	p:= d
	p_aux := NULL
	
	while p != NULL && p->key != k do
		p_aux := p
		
		if k < p.key then
			p := p->left
		fi
		if k > p.key then
			p := p->right
		fi
	od
	
	if p != NULL then
		p->value := v
	else
		alloc(new_node)
		new_node->key:=k
		new_node->value:=v
		new_node->right:=NULL
		new_node->left:=NULL
		
		if p_aux == NULL then
			d:= new_node
		else if k < p_aux->key
			p_aux->left := new_node
		else
			p_aux->right := new_node  
        fi

end proc
}
```

```
fun is_empty(d: Dict) ret b: Bool
	b := d == null
end fun
```

```
fun belongs(d: Dict, k: K) ret b: Bool
	var p: pointer to (Node of (K, V))
	var b := Bool
	
	p := d
	b := false
	
	while not is_empty(p) && b == false do
		if p.key == k then
			 b := true
		fi 
		p := p->right
	od
	
	ret b
end fun	
``` 

```
proc elim(in/out d: Dict of (K, V), k: K)
	if d->key = k then
	
	else if d->key > k then
		elim(d->left, k)
	else
		elim(d->right, k)
	fi