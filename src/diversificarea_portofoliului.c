#include "diversificarea_portofoliului.h"

void citire_simboluri_piete_si_construire_radacina_arbore(FILE *fin, stock_tree_node_t **root, char stocks_sym[][MAX_SYM])
{
    char *line, *crt_sym;

    stock_tree_node_alloc(root);

    line = (char *)malloc((MAX_CHAR_PER_LINE + 1) * sizeof(char));
    fgets(line, MAX_CHAR_PER_LINE + 1, fin);
    /*varianta cu line[strlen(line)-1] = '\0' nu lua in considerare
    ca windows-ul salveaza \n ca \r\n, si ramanea un '\r' "gunoi";
    strcspn returneaza nr de caractere pe care a reusit sa le 
    citeasca pana a dat de oricare dintre caracterele specificate
    in lista ei*/
    line[strcspn(line, "\r\n")] = '\0';

    crt_sym = strtok(line, ",");
    for (int i = 0; i < MAX_NR_STOCKS; i++)
    {
        add_stockSymbol_to_treeNode_stockList(*root, crt_sym);
        strcpy(stocks_sym[i], crt_sym);
        crt_sym = strtok(NULL, ",");
    }

    free(line);
}

void citire_valori_si_construire_arbore(FILE *fin, stock_tree_node_t *root, char stocks_sym[][MAX_SYM])
{
    char *line;
    const char *crt_val_char;
    float prev_day_val[MAX_NR_STOCKS], crt_val_float;
    stock_tree_node_t *parent_node[MAX_NR_STOCKS];

    /*citirea celei de-a doua linii din fisier
    (valorile din prima zi, ziua 0, considerata "neutra")*/
    line = (char *)malloc((MAX_CHAR_PER_LINE + 1) * sizeof(char));
    fgets(line, MAX_CHAR_PER_LINE + 1, fin);
    line[strcspn(line, "\r\n")] = '\0';
    crt_val_char = strtok(line, ",");
    for (int i = 0; i < MAX_NR_STOCKS; i++)
    {
        prev_day_val[i] = atof(crt_val_char);
        crt_val_char = strtok(NULL, ",");
    }

    /*citirea valorilor din urmatoarele zile, compararea lor
    cu valorile din zilele anterioare si introducerea in arbore*/
    /*am folosit 3 vectori aditionali; prev_day_val retine valorile din ziua
    precedenta, stocks_sym retine codurile de 4 litere ale actiunilor
    (ne scuteste de parcurgerea constanta a listei de actiuni din radacina),
    iar parent_node[i] reprezinta nodul din nivelul (ziua) precedent(a)
    unde a fost memorata actiunea i*/
    for (int i = 0; i < MAX_NR_STOCKS; i++)
        parent_node[i] = root;
    while (fgets(line, MAX_CHAR_PER_LINE + 1, fin))
    {
        line[strcspn(line, "\r\n")] = '\0';
        crt_val_char = strtok(line, ",");
        for (int i = 0; i < MAX_NR_STOCKS; i++)
        {
            crt_val_float = atof(crt_val_char);
            insert_into_stock_tree(parent_node[i], prev_day_val[i], crt_val_float, stocks_sym[i], i, parent_node);
            prev_day_val[i] = crt_val_float;
            crt_val_char = strtok(NULL, ",");
        }
    }

    free(line);
}

void aflare_cai_si_determinare_cai_complementare(FILE *fout, stock_tree_node_t *root, int path[], char stocks_sym[][MAX_SYM])
{
    /*aflarea cailor prin care se ajunge din fiecare frunza din radacina:
    parcurg arborele, memorez 0 daca se merge in stanga si 1 daca se merge
    in dreapta, dar transform numarul binar rezultat astfel intr-un
    numar in baza 10 si il memorez in vectorul path*/
    /*avand in vedere ca traversarea este recursiva, iar convertirea din
    baza 2 in baza 10 se face de la dreapta la stanga (cea mai din dreapta
    cifra inmultita cu 2^0, apoi penultima cu 2^1 etc., apelam din main cu
    cea mai mare putere a lui 2, care va fi impartita la 2 in functia de
    traversare pe masura ce se avanseaza in arbore)*/
    /*acea "cea mai mare putere a lui 2" este de fapt 2^(tree_height-1)
    (pentru ca urmarim toate actiunile pe acelasi nr de zile si prima
    putere folosita e 2^0), pe care o obtinem prin shift-area la stanga cu
    tree_height - 1 pozitii a bitilor 00...01 (2^0 = 1)*/
    int height = tree_height(root);
    treeTraveral_and_findPathNumber(root, path, stocks_sym, 1 << (height - 1));
    /*odata construite caile, tot ce ramane de facut e sa le comparam unele cu
    altele; vom face asta folosind operatorul binar xor (exclusive or), care
    afiseaza 0 daca bitii sunt identici si 1 daca sunt diferiti; astfel, daca
    valorile noastre sunt in oglinda (complementare), rezultatul aplicarii xor
    pentru ele va fi 111...1, 1 de tree_height ori, care inseamna de fapt
    (2 ^ tree_height) - 1*/
    int comp = (1 << height) - 1;
    int first_line = 1; /*evitam sa punem \n dupa ultima linie*/
    for (int i = 0; i < MAX_NR_STOCKS - 1; i++)
        for (int j = i + 1; j < MAX_NR_STOCKS; j++)
            if ((path[i] ^ path[j]) == comp)
            {
                if (first_line == 1)
                {
                    fprintf(fout, "%s-%s", stocks_sym[i], stocks_sym[j]);
                    first_line = 0;
                }
                else
                    fprintf(fout, "\n%s-%s", stocks_sym[i], stocks_sym[j]);
            }
}