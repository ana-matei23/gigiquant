#include "diversificarea_portofoliului.h"

void citire_simboluri_piete_si_construire_radacina_arbore(FILE *fin, stock_tree_node_t **root, char stocks_sym[][MAX_SYM])
{
    char *line, *crt_sym;

    stock_tree_node_alloc(root);

    line = (char *)malloc((MAX_CHAR_PER_LINE + 1) * sizeof(char));
    fgets(line, MAX_CHAR_PER_LINE + 1, fin);
    line[strlen(line) - 1] = '\0';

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
    line[strlen(line) - 1] = '\0';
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
    for(int i=0; i<MAX_NR_STOCKS; i++)
        parent_node[i] = root;
    while (fgets(line, MAX_CHAR_PER_LINE + 1, fin))
    {
        line[strlen(line) - 1] = '\0';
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