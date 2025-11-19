/*BOBES Razvan - 315CB*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tstructs.h"

// #define la anumite valori constante ajutatoare
#define FIU 27
#define SIZE 100

// Functie care initializeaza nodul radacina + fiul "$", pentru cerintele de la 1 la 3
TREE init_TREE() {
	TREE tree = (TREE)malloc(sizeof(NODE));
	if(!tree) return NULL;

	tree->end = 0;
	tree->info = NULL;

	return tree;
}

COADA *init_COADA() {
	COADA *queue = (COADA *)malloc(sizeof(COADA));
	if (!queue) return NULL;

	queue->coada = (TREE *)malloc(sizeof(TREE) * 100);
	if (!queue->coada) return NULL;

	queue->prim = 0;
	queue->ultim = 0;
	queue->size = 100;

	return queue;
}

void Adauga_coada(COADA *queue, TREE tree) {
	if (queue->ultim == queue->size) {
		queue->size *= 2;
		queue->coada = (TREE *)realloc(queue->coada, sizeof(TREE) * queue->size);
		if (!queue->coada) return;
	}
	queue->coada[queue->ultim] = tree;	
	queue->ultim++;
}

TREE Scoate_coada(COADA *queue) {
	if (queue->prim == queue->ultim) {
		return NULL;
	}
	TREE tree = queue->coada[queue->prim];
	queue->prim++;
	return tree;
}

void FREE_COADA(COADA *queue) {
	free(queue->coada);
	free(queue);
}
// Cerinta 1 : Implementare arbore

// Functie care adauga un cuvant in arbore

TREE ADD_WORD(TREE tree, char *word) {
	TREE tmp;
	int i;
	int j;
	int k;
	int len_cuv;
	len_cuv = strlen(word);

	for (i = 0; i < len_cuv; i++) {
		tmp = tree;
		j = i;
		switch (j) {
			case 0 :
				if (word[j] == '$') {
					tmp->children[0] = (TREE)malloc(sizeof(NODE));
					tmp->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

					if(!tmp->children[0]) return NULL;
					tmp->children[0]->info[0] = word[j];

					for (k = 0; k < FIU; k++) {
						tmp->children[0]->children[k] = NULL;
					}
					tmp->children[0]->info[1] = '\0';
					tmp->children[0]->end = 1;
					continue;
				}

				if (word[j] == word[len_cuv - 2]) {
					tmp->children[0] = (TREE)malloc(sizeof(NODE));
					tmp->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

					if(!tmp->children[j]) return NULL;
					tmp->children[0]->info[0] = '$';
					tmp->children[0]->info[1] = '\0';
					tmp->children[0]->end = 1;
				}

				while(word[j] != '$') {
					if(tmp->children[word[j] - 'a' + 1] == NULL) {
					tmp->children[word[j] - 'a' + 1] = (TREE)malloc(sizeof(NODE));
					tmp->children[word[j] - 'a' + 1]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

					if(!tmp->children[word[j] - 'a' + 1]) return NULL;
					tmp->children[word[j] - 'a' + 1]->info[0] = word[j];

					for (k = 0; k < FIU; k++) {
						tmp->children[word[j] - 'a' + 1]->children[k] = NULL;
					}

					tmp->children[word[j] - 'a' + 1]->info[1] = '\0';

					if (word[j + 1] == '$') {
						tmp->children[word[j] - 'a' + 1]->children[0] = (TREE)malloc(sizeof(NODE));
						tmp->children[word[j] - 'a' + 1]->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

						if (!tmp->children[word[j] - 'a' + 1]->children[0]) return NULL;
						strcpy(tmp->children[word[j] - 'a' + 1]->children[0]->info, "$");
						tmp->children[word[j] - 'a' + 1]->children[0]->info[1] = '\0';
						tmp->children[word[j] - 'a' + 1]->children[0]->end = 1;
						tmp->children[word[j] - 'a' + 1]->children[0]->children[0] = NULL;
					}
				}
				tmp = tmp->children[word[j] - 'a' + 1];
				j++;
			}
			break;

		default:
				if (word[j] == '$') {
					tmp->children[0] = (TREE)malloc(sizeof(NODE));
					tmp->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

					if(!tmp->children[0]) return NULL;
					tmp->children[0]->info[0] = word[j];

					for (k = 0; k < FIU; k++) {
						tmp->children[0]->children[k] = NULL;
					}
					tmp->children[0]->info[1] = '\0';
					tmp->children[0]->end = 1;
					continue;
				}

				while(word[j] != '$') {
					if(tmp->children[word[j] - 'a' + 1] == NULL) {
					tmp->children[word[j] - 'a' + 1] = (TREE)malloc(sizeof(NODE));
					tmp->children[word[j] - 'a' + 1]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

					if(!tmp->children[word[j] - 'a' + 1]) return NULL;
					tmp->children[word[j] - 'a' + 1]->info[0] = word[j];

					for (k = 0; k < FIU; k++) {
						tmp->children[word[j] - 'a' + 1]->children[k] = NULL;
					}

					tmp->children[word[j] - 'a' + 1]->info[1] = '\0';

					if (word[j] == word[len_cuv - 2]) {
						tmp->children[word[j] - 'a' + 1]->children[0] = (TREE)malloc(sizeof(NODE));
						tmp->children[word[j] - 'a' + 1]->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

						if (!tmp->children[word[j] - 'a' + 1]->children[0]) return NULL;
						strcpy(tmp->children[word[j] - 'a' + 1]->children[0]->info, "$");
						tmp->children[word[j] - 'a' + 1]->children[0]->info[1] = '\0';
						tmp->children[word[j] - 'a' + 1]->children[0]->end = 1;
						tmp->children[word[j] - 'a' + 1]->children[0]->children[0] = NULL;
					}

					if (word[j + 1] == '$' && tree->children[word[j] - 'a' + 1] != NULL) {
						tree->children[word[j] - 'a' + 1]->children[0] = (TREE)malloc(sizeof(NODE));
						tree->children[word[j] - 'a' + 1]->children[0]->info = (char *)malloc(sizeof(char) * 2); // Allocate memory for info field

						if (!tree->children[word[j] - 'a' + 1]->children[0]) return NULL;
						strcpy(tree->children[word[j] - 'a' + 1]->children[0]->info, "$");
						tree->children[word[j] - 'a' + 1]->children[0]->info[1] = '\0';
						tree->children[word[j] - 'a' + 1]->children[0]->end = 1;
						tree->children[word[j] - 'a' + 1]->children[0]->children[0] = NULL;
					}
				}
				tmp = tmp->children[word[j] - 'a' + 1];
				j++;
			}
			break; 
		}
	}

	return tree;
}

// Functiile de creare a arborelui (imagine)

void drawTreeHelper(TREE tree, FILE* stream) {
	TREE tmp;
	if (tree == NULL) {
		return;
	}
	if (tree->end) {
		fprintf(stream, "    %ld[label=\"%s\", fillcolor=red]\n", (long int) tree, tree->info);
	} else {
		fprintf(stream, "    %ld[label=\"%s\", fillcolor=yellow]\n", (long int) tree, tree->info);
	}
	if (tree->children == NULL)
		return;
	int i;
	for (i = 0; i < 27; i++) {
		tmp = tree->children[i];
		if (tmp == NULL)
			continue;
		fprintf(stream, "    %ld -> %ld \n", (long int) tree, (long int) tmp);
		drawTreeHelper(tmp, stream);
	}
}

void drawTree(TREE tree, char *fileName) {
	FILE* stream = fopen("test.dot", "w");
	char buffer[SIZE];
	fprintf(stream, "digraph TRIE {\n");
	fprintf(stream, "    node [fontname=\"Arial\", shape=rectangle, style=filled, fillcolor=yellow];\n");
	if (!tree)
		fprintf(stream, "\n");
	else if (!tree->children)
		fprintf(stream, "    %ld [label=\"%s\"];\n", (long int) tree, tree->info);
	else
		drawTreeHelper(tree, stream);
	fprintf(stream, "}\n");
	fclose(stream);
	sprintf(buffer, "dot test.dot | neato -n -Tpng -o %s", fileName);
	system(buffer);
}

// Cerinta 2 : Determinare statistici arbore

// Functie care verifica daca un nod este frunza
void Verificare_Nod_Frunza(TREE tree, int *nr) {
	if (tree == NULL) {
		return ;
	}
	int n = 0;
	for (int i = 0; i < 27; i++) {
		if (tree->children[i] != NULL) {
			n++;
		}
	}
	if (n == 0) {
		(*nr)++;
	}
	int i;
	for (i = 0; i < 27; i++) {
		if (tree->children[i] != NULL) {
			Verificare_Nod_Frunza(tree->children[i], nr);
		}
	}
}

// Functia cauta numarul de sufixe de ordin k
void Numar_Sufixe_Ordin_K(TREE tree, int *nr, int k, int *count) {
	if(tree == NULL) {
		return ;
	}

	if (tree->end == 1) {
		if((*count) == k) {
			(*nr)++;
		}
		return ;
	}

	int i;
	for (i = 0; i < 27; i++) {
		(*count)++;
		Numar_Sufixe_Ordin_K(tree->children[i], nr, k, count);
	}
}

// Functie care cauta numarul maxim de descendenti
void Numar_Maxim_Descendenti(TREE tree, int *max) {
	int i;
	int nr; 
	nr = 0;
	for (i = 0; i < 27; i++) {
		if (tree->children[i] != NULL) {
			nr++;
		}
	}
	if (nr > (*max)) {
		(*max) = nr;
	}
	for (i = 0; i < FIU; i++) {
		if (tree->children[i] != NULL) {
			Numar_Maxim_Descendenti(tree->children[i], max);
		}
	}
}

// Cerinta 3 : gasire sufixe in arbore

int Gasire_Sufix_Arbore(TREE tree, char *suffix) {
	TREE tmp;
	int i;
	int j;
	int len_suf;
	len_suf = strlen(suffix);

	for (i = 0; i < len_suf; i++) {
		tmp = tree;
		j = i;
		switch (j) {
			case 0 :
				while(suffix[j] != '\0') {
					if(tmp->children[suffix[j] - 'a' + 1] == NULL) {
						return 0;
					}
					tmp = tmp->children[suffix[j] - 'a' + 1];
					j++;

					if (suffix[j] == '\0') {
						if (tmp->children[0] == NULL) {
							return 0;
						}
						return 1;
					}
				}
				break;

			default:
				while(suffix[j] != '\0') {
					if(tmp->children[suffix[j] - 'a' + 1] == NULL) {
						return 0;
					}
					tmp = tmp->children[suffix[j] - 'a' + 1];
					j++;

					if (suffix[j] == '\0') {
						if (tmp->children[0] == NULL) {
							return 0;
						}
						return 1;
					}
				}
				break;
		}
	}
	return 0;	
}

// Cerinta 4 : Crearea unui arbore compact pentru unul sau mai multe cuvinte
// Vom folosi un arbore deja existent pentru a crea un arbore compact

void Compact_TREE(TREE tree) {
	TREE tmp;
	int count;
	int i;
	int j;

	count = 0;

	for (i = 0; i < 27; i++) {
		count = 0;
		for (j = 0; j < FIU; j++) {
			if (tree->children[j] != NULL) {
				count++;
			}
		}

		switch (count)
		{
		case 1:
			if (tree->children[0]->end == 1) {
				break;
			}
			break;
		
		default:
			break;
		}
	}
}

// Functie care elibereaza memoria alocata pentru arbore
void freeTree(TREE tree) {
	if (tree == NULL) {
		return;
	}
	int i;
	for (i = 0; i < 27; i++) {
		freeTree(tree->children[i]);
	}
	free(tree->info);
	free(tree);
}

// Functia care parcurge arborele in latime si o afiseaza in tema2.out
void BFS(TREE tree, FILE *out) {
	if (tree == NULL) {
		return;
	}

	COADA *queue = init_COADA();
	if (!queue) return;

	TREE tmp;
	TREE Nivel_aux;
	Nivel_aux = (TREE)malloc(sizeof(NODE));
	Adauga_coada(queue, tree);
	Adauga_coada(queue, Nivel_aux);

	int prima_linie = 1;

	while (queue->prim != queue->ultim) {
		tmp = Scoate_coada(queue);
		if (tmp == Nivel_aux) {
			if (queue->prim != queue->ultim) {
				if (!prima_linie) {
					fprintf(out, "\n");
				}
				Adauga_coada(queue, Nivel_aux);
				prima_linie = 0;
			}
		} else {
			if (tmp->end) {
					fprintf(out, "%s ", tmp->info);
				} else if (tmp->info != NULL) {
					fprintf(out, "%s ", tmp->info);
				}
			int i;
			for (i = 0; i < 27; i++) {
				if (tmp->children[i] != NULL) {
					Adauga_coada(queue, tmp->children[i]);
				}
			}
		}
	}
	fprintf(out, "\n");
	FREE_COADA(queue);
	freeTree(Nivel_aux);
}