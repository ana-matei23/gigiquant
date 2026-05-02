#include "arbori.h"

void stock_tree_node_alloc(stock_tree_node_t **new_node)
{
    *new_node = (stock_tree_node_t *)malloc(sizeof(stock_tree_node_t));
    if (*new_node == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
    (*new_node)->left = NULL;
    (*new_node)->right = NULL;
    (*new_node)->stocks = NULL;
    (*new_node)->depth = 0;
}

void stock_list_node_alloc(stock_list_t **new_node)
{
    *new_node = (stock_list_t *)malloc(sizeof(stock_list_t));
    if (*new_node == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
    (*new_node)->next = NULL;
    strcpy((*new_node)->symbol, "");
}

void add_stockSymbol_to_treeNode_stockList(stock_tree_node_t *tree_node, const char sym[])
{
    stock_list_t *new_list_node, *p;
    stock_list_node_alloc(&new_list_node);
    strcpy(new_list_node->symbol, sym);
    /*adaugarea noului simbol la finalul listei retinute de nod*/
    if (tree_node->stocks == NULL)
        tree_node->stocks = new_list_node;
    else
    {
        p = tree_node->stocks;
        while (p->next != NULL)
            p = p->next;
        p->next = new_list_node;
    }
}

void insert_into_stock_tree(stock_tree_node_t *parent, float prev_value, float crt_value, char sym[], int stock_id, stock_tree_node_t *parent_node[])
{
    if (parent == NULL)
        return;
    if (crt_value < prev_value)
    {
        if (parent->left == NULL)
            stock_tree_node_alloc(&(parent->left));
        add_stockSymbol_to_treeNode_stockList(parent->left, sym);
        parent->left->depth = parent->depth + 1;
        parent_node[stock_id] = parent->left;
    }
    else
    {
        if (parent->right == NULL)
            stock_tree_node_alloc(&(parent->right));
        add_stockSymbol_to_treeNode_stockList(parent->right, sym);
        parent->right->depth = parent->depth + 1;
        parent_node[stock_id] = parent->right;
    }
}

void print_stock_tree(stock_tree_node_t *root)
{
    if (root == NULL)
        return;
    stock_list_t *p = root->stocks;
    while (p != NULL)
    {
        printf("%s; ", p->symbol);
        p = p->next;
    }
    printf("\n");
    print_stock_tree(root->left);
    print_stock_tree(root->right);
}

void free_tree_node(stock_tree_node_t **root)
{
    stock_list_t *next, *crt;
    if (root == NULL || *root == NULL)
        return;
    crt = (*root)->stocks;
    while (crt != NULL)
    {
        next = crt->next;
        free(crt);
        crt = next;
    }
    free(*root);
    *root = NULL;
}

void free_tree(stock_tree_node_t **root)
{
    if (root == NULL || *root == NULL)
        return;
    free_tree(&((*root)->left));
    free_tree(&((*root)->right));
    free_tree_node(root);
}

int return_stock_id(const char sym[], const char stocks_sym[][MAX_SYM])
{
    for (int i = 0; i < MAX_NR_STOCKS; i++)
        if (strcmp(sym, stocks_sym[i]) == 0)
            return i;
    return -1;
}

int max(int nr1, int nr2)
{
    if (nr1 > nr2)
        return nr1;
    else
        return nr2;
}

int tree_height(stock_tree_node_t *root)
{
    if (root == NULL)
        return -1;
    return max(tree_height(root->left) + 1, tree_height(root->right) + 1);
}

void treeTraveral_and_findPathNumber(stock_tree_node_t *root, int path[], char stocks_sym[][MAX_SYM], int pow2)
{
    if (root == NULL)
        return;
    if (root->left != NULL)
    {
        stock_list_t *p = root->left->stocks;
        while (p != NULL)
        {
            int id = return_stock_id(p->symbol, stocks_sym);
            if (id != -1)
                path[id] = path[id] + 0 * pow2;
            p = p->next;
        }
        treeTraveral_and_findPathNumber(root->left, path, stocks_sym, pow2 / 2);
    }
    if (root->right != NULL)
    {
        stock_list_t *p = root->right->stocks;
        while (p != NULL)
        {
            int id = return_stock_id(p->symbol, stocks_sym);
            if (id != -1)
                path[id] = path[id] + 1 * pow2;
            p = p->next;
        }
        treeTraveral_and_findPathNumber(root->right, path, stocks_sym, pow2 / 2);
    }
}
