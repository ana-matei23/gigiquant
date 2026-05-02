#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYM 5
#define MAX_NR_STOCKS 10

typedef struct stock_list
{
    char symbol[MAX_SYM];
    struct stock_list *next;
} stock_list_t;

typedef struct stock_tree_node
{
    stock_list_t *stocks;      // toate actiunile care trec prin acest nod
    struct stock_tree_node *left;  // aici se duc actiunile care scad
    struct stock_tree_node *right; // aici se duc actiunile care cresc
    int depth;
} stock_tree_node_t;

void stock_tree_node_alloc(stock_tree_node_t **new_node);
void stock_list_node_alloc(stock_list_t **new_node);
void add_stockSymbol_to_treeNode_stockList(stock_tree_node_t *tree_node, const char sym[]);
void insert_into_stock_tree(stock_tree_node_t *parent, float prev_value, float crt_value, char sym[], int stock_id, stock_tree_node_t *parent_node[]);
void print_stock_tree(stock_tree_node_t *root);
void free_tree_node(stock_tree_node_t **root);
void free_tree(stock_tree_node_t **root);
int return_stock_id(const char sym[], const char stocks_sym[][MAX_SYM]);
int max(int nr1, int nr2);
int tree_height(stock_tree_node_t *root);
void treeTraveral_and_findPathNumber(stock_tree_node_t *root, int path[], char stocks_sym[][MAX_SYM], int pow2);