#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>            /* Definition of bool      */
#include <assert.h>


#include "ugraph.h"

struct s_node {
    vertex elem;
    struct s_node *next;
    struct s_node *succ;

};

typedef struct s_node *node_t;

struct s_ugraph {
    unsigned int size;
    node_t first;
};


static bool invrep1(ugraph g){
	//about main structre consistency
	return g!=NULL;
}

static bool invrep2(ugraph g){
	//about graph size consistency
	node_t node = g->first;
	unsigned int n = 0;
    while (node!=NULL) {
        node = node->next;
        n++;
    }
    return n == g->size;
}

static bool invrep3(ugraph g){
	//about uniqueness of vertexes
	//completa por mi
	bool valid = true;

	node_t p = g->first;

	while (p != NULL && valid){
	    node_t q = p->next;

	    while(q!=NULL && valid){
	        if(p->elem == q->elem){
                valid = false;
	        }
	        q = q->next;
	     }
	     
	    p=p->next;
	}

	return valid;
}

static bool invrep(ugraph g){
	return invrep1(g) && invrep2(g) && invrep3(g);
}


static node_t create_node(vertex v){
    //completado por mi
	node_t node = malloc(sizeof(struct s_node));

    node->elem = v;
    node->next = NULL;
    node->succ = NULL;
    
	return node;
}


static node_t destroy_node(struct s_node *node){
    //completado por mi
	free(node);

	return NULL;
}

static node_t ugraph_get_node(ugraph g,vertex v){
	/*Returns the node of the vertex v*/
	assert(invrep(g) && ugraph_member(g,v));
	node_t node = g->first;
	while (node!=NULL && node->elem != v) {
		node = node->next;
	}
	assert(invrep(g));
	return node;
}


/****************** CONSTRUCTORS ******************/
ugraph ugraph_empty(void) {
	/* COMPLETAR!!! */
	ugraph g = malloc(sizeof(struct s_ugraph));

    g->size = 0;
    g->first = NULL;

    assert(invrep(g));
    
    return g;
}

ugraph ugraph_add_vertex(ugraph g, vertex v) {
	/* COMPLETAR!!! */
	assert(invrep(g));

    if(!ugraph_member(g, v)){
        node_t node = create_node(v);
        node->next = g->first;
        g->first = node;
        g->size = g->size+1;
    }
    assert(invrep(g));
    return g;   
}


ugraph ugraph_add_edge(ugraph g, vertex v1, vertex v2){
	/* COMPLETAR!!! */
	assert(invrep(g) && ugraph_member(g, v1) && ugraph_member(g, v2));

    node_t node1 = ugraph_get_node(g, v1);
    node_t node2 = ugraph_get_node(g, v2);

    node1->succ = node2;

    return g;
}


/******************* OPERATIONS   *******************/
unsigned int ugraph_size(ugraph g){
	assert(invrep(g));
    return g->size;
}

bool ugraph_is_empty(ugraph g){
	assert(invrep(g));
    return g->size==0;
}

bool ugraph_member(ugraph g, vertex v) {
	/* COMPLETAR!!! */
	bool res = false;
    node_t node = g->first;

    while(node !=NULL && !res){
        if(node->elem == v){
            res = true;
        }
        node = node->next;
    }

    assert(invrep(g));

    return res;
}


vertex ugraph_succ(ugraph g, vertex v){
	assert(invrep(g) && ugraph_get_node(g,v)->succ !=NULL);
	node_t node_v = ugraph_get_node(g,v);
	assert(invrep(g));
	return node_v->succ->elem;
}

ugraph ugraph_delete_incoming_edge(ugraph g, vertex v){
	assert(invrep(g));
	if (ugraph_member(g,v)){
		node_t node_v = ugraph_get_node(g,v);
		node_t node = g->first;
		while (node!=NULL){
			if (node->succ == node_v){
				node->succ = NULL;
			}
			node = node->next;
		}
	}
	assert(invrep(g));
	return g;		
}

ugraph ugraph_delete_outcoming_edge(ugraph g, vertex v){
	assert(invrep(g) && ugraph_member(g,v));
	node_t node_v = ugraph_get_node(g,v);
	node_v->succ = NULL;
	assert(invrep(g) && ugraph_get_node(g,v)->succ == NULL);
	return g;		
}


ugraph ugraph_delete_vertex(ugraph g, vertex v){
	/* COMPLETAR!!! */
	assert(invrep(g));
    g = ugraph_delete_outcoming_edge(g, v);
    g = ugraph_delete_incoming_edge(g, v);
    
    node_t actual = g->first;
    node_t anterior = NULL;

    while(actual->elem != v){
        anterior = actual;
        actual = actual->next;
    }

    if(anterior == NULL){
        g->first= actual->next;
    }
    else{
        anterior->next = actual->next;
    }

    destroy_node(actual);

    g->size = g->size-1;
	
	return g;
}



bool ugraph_path(ugraph g, vertex v1, vertex v2){
	/* COMPLETAR!!! */
	assert(invrep(g) && ugraph_member(g, v1) && ugraph_member(g, v2));
    bool b = false;
    node_t node1 = ugraph_get_node(g, v1);

    while(node1 != NULL  && !b){
        if(node1->elem == v2){
            b = true;
        }
        else{
        node1=node1->succ;
        }
    }

    assert(invrep(g));
    
	return b;
}



ugraph ugraph_destroy(ugraph g){
	/* COMPLETAR!!! */
	node_t node = g->first;

	while(node != NULL){
	    node_t node_next = node->next;
	    destroy_node(node);
	    node= node_next;
	}

    free(g);

    return NULL;
}



void ugraph_dump(ugraph g){
	assert(invrep(g));
    // prints the set of vertexes of the unary graph g
    node_t node = g->first;
    printf("Vertexes: ");
    while (node!=NULL ) {
	   printf("%d ", node->elem);
        node = node->next;
    }
    printf("\n");
    // prints the list of edges of the unary graph g
    printf("Edges: \n");
    node = g->first;
    while (node!=NULL ) {
    	if (node->succ != NULL) {
        	printf("\t%d --> %d\n", node->elem, node->succ->elem);
        }
        node = node->next;
    }
   	assert(invrep(g));
}


ugraph ugraph_from_file(const char *filepath){
    FILE *file = NULL;
    file = fopen(filepath, "r");
    if (file == NULL) {
        fprintf(stderr, "File does not exist.\n");
        exit(EXIT_FAILURE);
    }

	//read ugraph size
	int size;
    int res = fscanf(file,"%d", &size);
    if (res != 1) {
    	fprintf(stderr, "Invalid unary graph.\n");
        exit(EXIT_FAILURE);
    }
        
	//load ugraph vertexes
    ugraph g=ugraph_empty();
    int i = 1;
    while (i<=size){
        int elem;
        int res = fscanf(file,"%d", &elem);
        if (res != 1) {
            fprintf(stderr, "1-Invalid unary graph.\n");
            exit(EXIT_FAILURE);
        }
        g = ugraph_add_vertex(g, elem);
        i++;
	}
	//load ugraph edges
    while (!feof(file)){
        	/* COMPLETAR!!! */
        int v1, v2;

        while(fscanf(file, "%d --> %d", &v1, &v2) == 2){
            g = ugraph_add_edge(g, v1, v2);
        }
    }
   
    fclose(file);
   	assert(invrep(g));
    return g;
}


/*SOLO PARA ALUMNOS LIBRES!!!*/
bool ugraph_cycle(ugraph g) {
    assert(invrep(g));
    bool has_cycle = false;
    node_t current = g->first;

    // Probamos comenzar el recorrido desde cada vértice del grafo
    while (current != NULL && !has_cycle) {
        node_t walker = current;
        unsigned int steps = 0;

        // Caminamos por los sucesores. 
        // Si damos más pasos que el tamaño del grafo, seguro hay un ciclo.
        while (walker != NULL && steps <= g->size) {
            walker = walker->succ;
            steps++;
        }

        // Si el caminante terminó porque el contador superó al tamaño del grafo 
        // (y no porque encontró un NULL), es porque dio una vuelta en círculo.
        if (walker != NULL && steps > g->size) {
            has_cycle = true;
        }

        current = current->next;
    }

    assert(invrep(g));
    return has_cycle;
}




