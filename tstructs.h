/*BOBES Razvan - 315CB*/
typedef struct node {
    // Data pe care o consideram folositoare
    char *info;  // caracterul pe care il retinem
    int end; // daca este sfarsit de cuvant
    // char *compacted; // sirul de caractere compactat
    struct node *children[27]; // reprezentarea fiecarui fiu al nodului tata
} NODE, *TREE;

// structura care retine intr-o coada elementele din arbore
typedef struct coada {
    TREE *coada;
    int prim;
    int ultim;
    int size;
} COADA;


TREE init_TREE();

COADA *init_COADA();
void Adauga_coada(COADA *queue, TREE tree);
TREE Scoate_coada(COADA *queue);
void FREE_COADA(COADA *queue);

void drawTree(TREE tree, char *stream);
void drawTreeHelper(TREE tree, FILE *stream);

TREE ADD_WORD(TREE tree, char *word);

void Verificare_Nod_Frunza(TREE tree, int *nr);
void Numar_Sufixe_Ordin_K(TREE tree, int *nr, int k, int *count);
void Numar_Maxim_Descendenti(TREE tree, int *max);

int Gasire_Sufix_Arbore(TREE tree, char *suffix);

void freeTree(TREE tree);

void BFS(TREE tree, FILE *out);