/*BOBES Razvan - 315CB*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tstructs.h" // header cu structurile de date necesare 

#define MAX 100         // Dimensiune posibila a unui sir de caractere

int main(int argc, char *argv[]) {

    // Initializare arbore + adaugare cuvinte in arbore
    if (argv[1][2] - '0' == 1) {
        // Rezolvare cerinta 1
        if(argc != 4) {
            printf("Numar incorect de argumente\n");
            return 1;
        }

        FILE *in;
        in = fopen(argv[2], "r");
        FILE *out;
        out = fopen(argv[3], "w");

    // Deschidere fisier output si input

        if(!out) {
            printf("Nu se deschide fisier de iesire\n");
            return 1;
        }

        if(!in) {
            printf("Nu se deschide fisier de intrare\n");
            fclose(out);
            return 1;
        }

        int N;
        TREE tree;
        tree = init_TREE();
        fscanf(in, "%d", &N);
        int i;
        for (i = 0; i < N; i++) {
            char word[MAX];
            fscanf(in, "%s", word);
            int len; 
            len = strlen(word);
            word[len] = '$';
            word[len + 1] = '\0';
            ADD_WORD(tree, word);
        }
        BFS(tree, out);
        drawTree(tree, "test.dot");
        freeTree(tree);
        fclose(in);
        fclose(out);
    } else if (argv[1][2] - '0' == 2){
        // rezolva cerinta 2

        FILE *out;
        out = fopen(argv[4], "w");
        FILE *in;
        in = fopen(argv[3], "r");

        // Deschidere fisier output si input

        if(!out) {
            printf("Nu se deschide fisier de iesire\n");
            return 1;
        }

        if(!in) {
            printf("Nu se deschide fisier de intrare\n");
            fclose(out);
            return 1;
        }

        int N;
        TREE tree;
        tree = init_TREE();
        fscanf(in, "%d", &N);

        int k;
        int nr_frunza;
        int max_desc;
        int nr_suf;
        int count;
        nr_frunza = 0;
        k = argv[2][0] - '0';
        max_desc = 0;
        nr_suf = 0;
        count = 0;
        int i;

        for (i = 0; i < N; i++) {
            char word[MAX];
            fscanf(in, "%s", word);
            int len; 
            len = strlen(word);
            word[len] = '$';
            word[len + 1] = '\0';
            ADD_WORD(tree, word);
        }

        Verificare_Nod_Frunza(tree, &nr_frunza);
        Numar_Maxim_Descendenti(tree, &max_desc);
        Numar_Sufixe_Ordin_K(tree, &nr_suf, k, &count);

        fprintf(out, "%d\n", nr_frunza);
        fprintf(out, "%d\n", nr_suf);
        fprintf(out, "%d\n", max_desc);
        drawTree(tree, "test.dot");
        freeTree(tree);
        fclose(in);
        fclose(out);
    } else if (argv[1][2] - '0' == 3) {
        // rezolva cerinta 3

        if (argc != 4) {
            printf("Numar incorect de argumente\n");
            return 1;
        }

        FILE *out;
        out = fopen(argv[3], "w");
        FILE *in;
        in = fopen(argv[2], "r");

    // Deschidere fisier output si input

        if(!out) {
            printf("Nu se deschide fisier de iesire\n");
            return 1;
        }

        if(!in) {
            printf("Nu se deschide fisier de intrare\n");
            fclose(out);
            return 1;
        }

        int N;
        int M;
        int i;
        TREE tree;

        fscanf(in, "%d %d", &N, &M);
        tree = init_TREE();

        for (i = 0; i < N; i++) {
            char word[MAX];
            fscanf(in, "%s", word);
            int len; 
            len = strlen(word);
            word[len] = '$';
            word[len + 1] = '\0';
            ADD_WORD(tree, word);
        }

        for (i = 0; i < M; i++) {
            char suffix[MAX];
            fscanf(in, "%s", suffix);
            int ok;
            ok = Gasire_Sufix_Arbore(tree, suffix);
            if (ok) {
                fprintf(out, "1\n");
            } else {
                fprintf(out, "0\n");
            }
        }
        drawTree(tree, "test.dot");
        freeTree(tree);
        fclose(in);
        fclose(out);
    } else if (argv[1][2] - '0' == 4) {
        // rezolva cerinta 4
    }
    return 0;
}