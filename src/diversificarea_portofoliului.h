#include "arbori.h"
#define MAX_CHAR_PER_LINE 500

void citire_simboluri_piete_si_construire_radacina_arbore(FILE *fin, stock_tree_node_t **root, char stocks_sym[][MAX_SYM]);
void citire_valori_si_construire_arbore(FILE *fin, stock_tree_node_t *root, char stocks_sym[][MAX_SYM]);
void aflare_cai_si_determinare_cai_complementare(FILE *fout, stock_tree_node_t *root, int path[], char stocks_sym[][MAX_SYM]);