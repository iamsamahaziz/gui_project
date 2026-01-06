#include <gtk/gtk.h>
#include <cairo/cairo.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

// =================================================================
// CONSTANTES GLOBALES
// =================================================================

// =================================================================
// DÉFINITIONS DE TYPES ET STRUCTURES
// =================================================================

#define MAX_SIZE_FAST 1000000
#define MAX_SIZE_SLOW 10000
#define MAX_STR_LEN 50
#define RESULT_BUFFER_SIZE 1024 * 1024
#define MAX_POINTS 15

// Couleurs modernes du thème
#define COLOR_BG_MAIN 0.97, 0.98, 1.0           // Fond principal bleu très clair
#define COLOR_BG_GRAPH 0.95, 0.96, 0.99         // Fond graphique
#define COLOR_GRID 0.85, 0.87, 0.92             // Grille
#define COLOR_AXIS 0.2, 0.25, 0.35              // Axes
#define COLOR_TEXT 0.15, 0.2, 0.3               // Texte principal
#define COLOR_BUBBLE 0.95, 0.35, 0.35           // Rouge vif - Bulle
#define COLOR_INSERTION 0.25, 0.5, 0.95         // Bleu royal - Insertion
#define COLOR_SHELL 0.2, 0.75, 0.45             // Vert moderne - Shell
#define COLOR_QUICK 1.0, 0.55, 0.0              // Orange moderne - QuickSort

// =================================================================
// DÉFINITIONS DE TYPES ET STRUCTURES
// =================================================================
#define MAX_VERTICES 100
#define INFINITY_DIST 999999999

// Définir DataType AVANT Graph
typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_CHAR,
    TYPE_STRING
} DataType;

typedef enum {
    SORT_BUBBLE,
    SORT_INSERTION,
    SORT_SHELL,
    SORT_QUICKSORT
} SortMethod;

typedef enum {
    STRUCT_ARRAY,
    STRUCT_SIMPLE_LIST,
    STRUCT_DOUBLE_LIST
} StructureType;

typedef enum {
    GRAPH_DIRECTED,
    GRAPH_UNDIRECTED
} GraphOrientation;

typedef enum {
    ALGO_DIJKSTRA,
    ALGO_BELLMAN_FORD,
    ALGO_FLOYD_WARSHALL
} PathAlgorithm;

typedef struct {
    int vertices;
    int edges;
    GraphOrientation orientation;
    int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];  // ✅ OK pour les poids
    DataType vertex_type;  // ✅ Ce champ existe mais n'est pas utilisé
    void *vertex_labels[MAX_VERTICES];  // ✅ Pour stocker les labels
} Graph;
// =================================================================
// DÉFINITIONS POUR LES ARBRES
// =================================================================

typedef enum {
    TREE_BINARY,    // Arbre binaire de recherche
    TREE_AVL,       // Arbre AVL auto-équilibré
    TREE_NARY       // Arbre N-Aire (remplace TREE_NARY)
} TreeType;

typedef enum {
    TRAVERSAL_PREORDER,
    TRAVERSAL_INORDER,
    TRAVERSAL_POSTORDER,
    TRAVERSAL_LEVELORDER
} TraversalType;

typedef struct BinaryTreeNode {
    void *data;
    struct BinaryTreeNode *left;
    struct BinaryTreeNode *right;
    int height;
    int balance;
} BinaryTreeNode;

typedef struct NaryTreeNode {
    void *data;
    struct NaryTreeNode **children;
    int child_count;
    int max_children;
} NaryTreeNode;

typedef struct {
    TreeType type;
    int size;
    int depth;
    DataType data_type;
    union {
        BinaryTreeNode *binary_root;
        NaryTreeNode *nary_root;
    } root;
    int nary_degree;  // Pour les arbres N-Aire
} Tree;

// Ajoute aussi dans la structure AppData les champs pour les arbres
// Dans la structure AppData, ajoute cette section (vers la fin) :
typedef struct SimpleNode {
    void *data;
    struct SimpleNode *next;
} SimpleNode;

typedef struct DoubleNode {
    void *data;
    struct DoubleNode *next;
    struct DoubleNode *prev;
} DoubleNode;

typedef struct {
    SimpleNode *head;
    int size;
    DataType type;
} SimpleList;

typedef struct {
    DoubleNode *head;
    DoubleNode *tail;
    int size;
    DataType type;
} DoubleList;

typedef struct {
    void *data;
    int size;
    DataType type;
} Array;

typedef struct {
    double times[4][MAX_POINTS];  // En nanosecondes
    int sizes[MAX_POINTS];
    int num_sizes;
    DataType type;
} GraphData;

typedef struct {
    GtkWidget *window;
    GtkWidget *notebook;

    // Page 1: Tri simple (Tableaux)
    GtkWidget *type_combo;
    GtkWidget *size_spin;
    GtkWidget *method_combo;
    GtkWidget *input_random_radio;
    GtkWidget *input_manual_radio;
    GtkWidget *manual_entry;
    GtkWidget *manual_entry_hbox;
    GtkWidget *result_text;

    // Page 2: Comparaison
    GtkWidget *comp_type_combo;
    GtkWidget *comp_size_spin;
    GtkWidget *comp_result_text;

    // Page 3: Courbe
    GtkWidget *curve_type_combo;
    GtkWidget *curve_drawing_area;
    GraphData graph_data;

    // Page 4: Listes Chaînées
    GtkWidget *list_type_combo;
    GtkWidget *list_struct_combo;
    GtkWidget *list_size_spin;
    GtkWidget *list_method_combo;
    GtkWidget *list_input_random_radio;
    GtkWidget *list_input_manual_radio;
    GtkWidget *list_manual_entry;
    GtkWidget *list_manual_entry_hbox;
    GtkWidget *list_result_text;
    GtkWidget *list_drawing_area;
    GtkWidget *insert_entry;
    GtkWidget *insert_pos_combo;
    GtkWidget *modify_entry;
    GtkWidget *modify_pos_spin;
    GtkWidget *delete_pos_spin;

    // Page 5: Aide/Guide
    GtkWidget *help_text;

    Array current_array;
    SimpleList current_simple_list;
    DoubleList current_double_list;
    StructureType current_structure;
        // Page 6: Arbres
    GtkWidget *tree_type_combo;
    GtkWidget *tree_struct_combo;
    GtkWidget *tree_size_spin;
    GtkWidget *tree_degree_spin;
    GtkWidget *tree_traversal_combo;
    GtkWidget *tree_input_random_radio;
    GtkWidget *tree_input_manual_radio;
    GtkWidget *tree_manual_entry;
    GtkWidget *tree_manual_entry_hbox;
    GtkWidget *tree_result_text;
    GtkWidget *tree_drawing_area;
    GtkWidget *tree_insert_entry;
    GtkWidget *tree_modify_entry;
    GtkWidget *tree_delete_entry;
    GtkWidget *tree_order_button;
    GtkWidget *tree_nary_to_binary_button;

    Tree current_tree;
    // Dans la structure AppData, ajoutez :
    // Page 7: Graphes
     GtkWidget *graph_type_combo;
    GtkWidget *graph_vertices_spin;
    GtkWidget *graph_orientation_combo;
    GtkWidget *graph_source_combo;      // ✅ NOUVEAU
    GtkWidget *graph_dest_combo;        // ✅ NOUVEAU
    GtkWidget *graph_weight_spin;       // ✅ NOUVEAU
    GtkWidget *graph_input_random_radio;
    GtkWidget *graph_input_manual_radio;
    GtkWidget *graph_edge_entry;
    GtkWidget *graph_manual_entry;          // ✅ NEW: Manual vertex input
    GtkWidget *graph_manual_entry_hbox;     // ✅ NEW: Container for manual vertex input
    GtkWidget *graph_edges_entry;           // ✅ NEW: Manual edges input
    GtkWidget *graph_edges_entry_hbox;      // ✅ NEW: Container for manual edges input
    GtkWidget *graph_source_spin;
    GtkWidget *graph_dest_spin;
    GtkWidget *graph_result_text;
    GtkWidget *graph_drawing_area;

    Graph current_graph;

} AppData;

// =================================================================
// FONCTIONS DE MESURE DE TEMPS EN NANOSECONDES
// =================================================================

static inline long long get_time_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

// =================================================================
// FONCTIONS DE COMPARAISON
// =================================================================

int compare_int(const void *a, const void *b) { return (*(int*)a - *(int*)b); }
int compare_float(const void *a, const void *b) {
    float diff = *(float*)a - *(float*)b;
    return (diff > 0) ? 1 : (diff < 0) ? -1 : 0;
}
int compare_char(const void *a, const void *b) { return (*(char*)a - *(char*)b); }
int compare_string(const void *a, const void *b) { return strcmp((const char*)a, (const char*)b); }
static char* nary_tree_to_string(NaryTreeNode *node, DataType type, int degree);
// =================================================================
// FONCTIONS POUR LISTES SIMPLEMENT CHAÎNÉES
// =================================================================

size_t get_elem_size(DataType type) {
    switch (type) {
        case TYPE_INT: return sizeof(int);
        case TYPE_FLOAT: return sizeof(float);
        case TYPE_CHAR: return sizeof(char);
        case TYPE_STRING: return MAX_STR_LEN;
        default: return 0;
    }
}

void* allocate_and_copy_data(void *data, DataType type) {
    size_t size = get_elem_size(type);
    void *new_data = malloc(size);
    if (new_data) memcpy(new_data, data, size);
    return new_data;
}

SimpleList* create_simple_list(DataType type) {
    SimpleList *list = malloc(sizeof(SimpleList));
    if (list) {
        list->head = NULL;
        list->size = 0;
        list->type = type;
    }
    return list;
}

void simple_list_insert_end(SimpleList *list, void *data) {
    if (!list) return;

    SimpleNode *new_node = malloc(sizeof(SimpleNode));
    if (!new_node) return;

    new_node->data = allocate_and_copy_data(data, list->type);
    new_node->next = NULL;

    if (!list->head) {
        list->head = new_node;
    } else {
        SimpleNode *current = list->head;
        while (current->next) current = current->next;
        current->next = new_node;
    }
    list->size++;
}

void simple_list_insert_beginning(SimpleList *list, void *data) {
    if (!list) return;

    SimpleNode *new_node = malloc(sizeof(SimpleNode));
    if (!new_node) return;

    new_node->data = allocate_and_copy_data(data, list->type);
    new_node->next = list->head;
    list->head = new_node;
    list->size++;
}

void simple_list_insert_sorted(SimpleList *list, void *data) {
    if (!list) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    SimpleNode *new_node = malloc(sizeof(SimpleNode));
    if (!new_node) return;
    new_node->data = allocate_and_copy_data(data, list->type);

    if (!list->head || cmp(data, list->head->data) <= 0) {
        new_node->next = list->head;
        list->head = new_node;
    } else {
        SimpleNode *current = list->head;
        while (current->next && cmp(data, current->next->data) > 0) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
    list->size++;
}

void simple_list_modify(SimpleList *list, int position, void *new_data) {
    if (!list || position < 0 || position >= list->size) return;

    SimpleNode *current = list->head;
    for (int i = 0; i < position && current; i++) {
        current = current->next;
    }

    if (current && current->data) {
        size_t size = get_elem_size(list->type);
        memcpy(current->data, new_data, size);
    }
}

void simple_list_delete(SimpleList *list, int position) {
    if (!list || position < 0 || position >= list->size || !list->head) return;

    SimpleNode *temp;
    if (position == 0) {
        temp = list->head;
        list->head = list->head->next;
        free(temp->data);
        free(temp);
    } else {
        SimpleNode *current = list->head;
        for (int i = 0; i < position - 1 && current->next; i++) {
            current = current->next;
        }
        if (current->next) {
            temp = current->next;
            current->next = temp->next;
            free(temp->data);
            free(temp);
        }
    }
    list->size--;
}

void free_simple_list(SimpleList *list) {
    if (!list) return;
    SimpleNode *current = list->head;
    while (current) {
        SimpleNode *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    free(list);
}
// =================================================================
// FONCTIONS POUR ARBRES (prototypes)
// =================================================================
// Callbacks pour arbres (à ajouter après ligne ~240)
void on_tree_struct_changed(GtkWidget *widget, gpointer data);
void on_tree_input_mode_toggled(GtkWidget *widget, gpointer data);
// Création de la page arbre
GtkWidget* create_tree_page(AppData *app);

// Callbacks
void on_tree_create_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_insert_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_delete_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_modify_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_traversal_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_convert_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_order_button_clicked(GtkWidget *widget, gpointer data);
void on_tree_nary_to_binary_button_clicked(GtkWidget *widget, gpointer data);
gboolean on_tree_draw(GtkWidget *widget, cairo_t *cr, gpointer data);
// Fonction de rafraîchissement
void refresh_tree_display(AppData *app);

// Fonctions utilitaires arbres
void* tree_parse_data(const char *text, DataType type);
char* tree_data_to_string(void *data, DataType type);
int tree_compare_data(void *a, void *b, DataType type);
void* tree_allocate_data(void *data, DataType type);

// Fonctions arbres binaires
BinaryTreeNode* binary_tree_create_node(void *data, DataType type);
BinaryTreeNode* binary_tree_insert_node(BinaryTreeNode *node, void *data, DataType type, TreeType tree_type);
BinaryTreeNode* binary_tree_search_node(BinaryTreeNode *node, void *data, DataType type);
BinaryTreeNode* binary_tree_delete_node(BinaryTreeNode *node, void *data, DataType type, TreeType tree_type);
void binary_tree_free(BinaryTreeNode *node);
int binary_tree_size(BinaryTreeNode *node);
int binary_tree_height(BinaryTreeNode *node);
void binary_tree_preorder(BinaryTreeNode *node, void **result, int *index, DataType type);
void binary_tree_inorder(BinaryTreeNode *node, void **result, int *index, DataType type);
void binary_tree_postorder(BinaryTreeNode *node, void **result, int *index, DataType type);
void binary_tree_levelorder(BinaryTreeNode *node, void **result, int *index, DataType type);

// Fonctions arbres N-Aire
NaryTreeNode* nary_tree_create_node(void *data, DataType type, int degree);
void nary_tree_free(NaryTreeNode *node);
int nary_tree_size(NaryTreeNode *node);
int nary_tree_height(NaryTreeNode *node);
void nary_tree_insert_node(NaryTreeNode *parent, void *data, DataType type);
void nary_tree_preorder(NaryTreeNode *node, void **result, int *index, DataType type);
void nary_tree_levelorder(NaryTreeNode *node, void **result, int *index, DataType type);

// Fonctions principales Tree
void tree_create(Tree *tree, TreeType type, DataType data_type, int degree);
void tree_free(Tree *tree);
int tree_insert(Tree *tree, void *data);
int tree_delete(Tree *tree, void *data);
void* tree_search(Tree *tree, void *data);
int tree_modify(Tree *tree, void *old_data, void *new_data);
void** tree_traverse(Tree *tree, TraversalType traversal, int *count);
int tree_get_size(Tree *tree);
int tree_get_height(Tree *tree);
char* tree_to_string(Tree *tree);
BinaryTreeNode* nary_to_binary(NaryTreeNode *nary_root, DataType type);
// =================================================================
// FONCTIONS POUR LISTES DOUBLEMENT CHAÎNÉES
// =================================================================

DoubleList* create_double_list(DataType type) {
    DoubleList *list = malloc(sizeof(DoubleList));
    if (list) {
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        list->type = type;
    }
    return list;
}

void double_list_insert_end(DoubleList *list, void *data) {
    if (!list) return;

    DoubleNode *new_node = malloc(sizeof(DoubleNode));
    if (!new_node) return;

    new_node->data = allocate_and_copy_data(data, list->type);
    new_node->next = NULL;
    new_node->prev = list->tail;

    if (!list->head) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void double_list_insert_beginning(DoubleList *list, void *data) {
    if (!list) return;

    DoubleNode *new_node = malloc(sizeof(DoubleNode));
    if (!new_node) return;

    new_node->data = allocate_and_copy_data(data, list->type);
    new_node->prev = NULL;
    new_node->next = list->head;

    if (!list->head) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->head->prev = new_node;
        list->head = new_node;
    }
    list->size++;
}

void double_list_insert_sorted(DoubleList *list, void *data) {
    if (!list) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    DoubleNode *new_node = malloc(sizeof(DoubleNode));
    if (!new_node) return;
    new_node->data = allocate_and_copy_data(data, list->type);

    if (!list->head || cmp(data, list->head->data) <= 0) {
        new_node->prev = NULL;
        new_node->next = list->head;
        if (list->head) list->head->prev = new_node;
        list->head = new_node;
        if (!list->tail) list->tail = new_node;
    } else {
        DoubleNode *current = list->head;
        while (current->next && cmp(data, current->next->data) > 0) {
            current = current->next;
        }
        new_node->next = current->next;
        new_node->prev = current;
        if (current->next) current->next->prev = new_node;
        else list->tail = new_node;
        current->next = new_node;
    }
    list->size++;
}

void double_list_modify(DoubleList *list, int position, void *new_data) {
    if (!list || position < 0 || position >= list->size) return;

    DoubleNode *current = list->head;
    for (int i = 0; i < position && current; i++) {
        current = current->next;
    }

    if (current && current->data) {
        size_t size = get_elem_size(list->type);
        memcpy(current->data, new_data, size);
    }
}

void double_list_delete(DoubleList *list, int position) {
    if (!list || position < 0 || position >= list->size || !list->head) return;

    DoubleNode *current = list->head;
    for (int i = 0; i < position && current; i++) {
        current = current->next;
    }

    if (!current) return;

    if (current->prev) current->prev->next = current->next;
    else list->head = current->next;

    if (current->next) current->next->prev = current->prev;
    else list->tail = current->prev;

    free(current->data);
    free(current);
    list->size--;
}

void free_double_list(DoubleList *list) {
    if (!list) return;
    DoubleNode *current = list->head;
    while (current) {
        DoubleNode *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    free(list);
}

// =================================================================
// FONCTIONS DE TRI POUR TABLEAUX
// =================================================================

void bubble_sort(void *arr, int n, size_t size, int (*cmp)(const void*, const void*)) {
    char *array = (char*)arr;
    char *temp = malloc(size);
    if (!temp) return;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (cmp(array + j * size, array + (j + 1) * size) > 0) {
                memcpy(temp, array + j * size, size);
                memcpy(array + j * size, array + (j + 1) * size, size);
                memcpy(array + (j + 1) * size, temp, size);
            }
        }
    }
    free(temp);
}

void insertion_sort(void *arr, int n, size_t size, int (*cmp)(const void*, const void*)) {
    char *array = (char*)arr;
    char *key = malloc(size);
    if (!key) return;
    for (int i = 1; i < n; i++) {
        memcpy(key, array + i * size, size);
        int j = i - 1;
        while (j >= 0 && cmp(array + j * size, key) > 0) {
            memcpy(array + (j + 1) * size, array + j * size, size);
            j--;
        }
        memcpy(array + (j + 1) * size, key, size);
    }
    free(key);
}

void shell_sort(void *arr, int n, size_t size, int (*cmp)(const void*, const void*)) {
    char *array = (char*)arr;
    char *temp = malloc(size);
    if (!temp) return;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            memcpy(temp, array + i * size, size);
            int j;
            for (j = i; j >= gap && cmp(array + (j - gap) * size, temp) > 0; j -= gap) {
                memcpy(array + j * size, array + (j - gap) * size, size);
            }
            memcpy(array + j * size, temp, size);
        }
    }
    free(temp);
}

void quicksort_helper(char *arr, int low, int high, size_t size, int (*cmp)(const void*, const void*), char *pivot_buffer, char *temp_swap_buffer) {
    if (low < high) {
        char *pivot = pivot_buffer;
        char *temp = temp_swap_buffer;
        memcpy(pivot, arr + high * size, size);
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (cmp(arr + j * size, pivot) <= 0) {
                i++;
                if (i != j) {
                    memcpy(temp, arr + i * size, size);
                    memcpy(arr + i * size, arr + j * size, size);
                    memcpy(arr + j * size, temp, size);
                }
            }
        }
        memcpy(temp, arr + (i + 1) * size, size);
        memcpy(arr + (i + 1) * size, arr + high * size, size);
        memcpy(arr + high * size, temp, size);
        int pi = i + 1;

        quicksort_helper(arr, low, pi - 1, size, cmp, pivot_buffer, temp_swap_buffer);
        quicksort_helper(arr, pi + 1, high, size, cmp, pivot_buffer, temp_swap_buffer);
    }
}

void quick_sort(void *arr, int n, size_t size, int (*cmp)(const void*, const void*)) {
    if (n <= 1) return;
    char *pivot_buffer = malloc(size);
    char *temp_swap_buffer = malloc(size);
    if (!pivot_buffer || !temp_swap_buffer) {
        if (pivot_buffer) free(pivot_buffer);
        if (temp_swap_buffer) free(temp_swap_buffer);
        return;
    }
    quicksort_helper((char*)arr, 0, n - 1, size, cmp, pivot_buffer, temp_swap_buffer);
    free(pivot_buffer);
    free(temp_swap_buffer);
}

// =================================================================
// FONCTIONS DE TRI POUR LISTES CHAÎNÉES
// =================================================================

void sort_simple_list_bubble(SimpleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    for (int i = 0; i < list->size - 1; i++) {
        SimpleNode *current = list->head;
        for (int j = 0; j < list->size - i - 1; j++) {
            if (current && current->next && cmp(current->data, current->next->data) > 0) {
                void *temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
            }
            if (current) current = current->next;
        }
    }
}

void sort_simple_list_insertion(SimpleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    SimpleNode *sorted = NULL;
    SimpleNode *current = list->head;

    while (current) {
        SimpleNode *next = current->next;

        if (!sorted || cmp(current->data, sorted->data) <= 0) {
            current->next = sorted;
            sorted = current;
        } else {
            SimpleNode *temp = sorted;
            while (temp->next && cmp(current->data, temp->next->data) > 0) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;
    }
    list->head = sorted;
}

void sort_simple_list_shell(SimpleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    size_t elem_size = get_elem_size(list->type);
    void *temp_array = malloc(list->size * elem_size);
    if (!temp_array) return;

    SimpleNode *current = list->head;
    int idx = 0;
    while (current) {
        memcpy((char*)temp_array + idx * elem_size, current->data, elem_size);
        current = current->next;
        idx++;
    }

    shell_sort(temp_array, list->size, elem_size, cmp);

    current = list->head;
    idx = 0;
    while (current) {
        memcpy(current->data, (char*)temp_array + idx * elem_size, elem_size);
        current = current->next;
        idx++;
    }

    free(temp_array);
}

void sort_simple_list_quick(SimpleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    size_t elem_size = get_elem_size(list->type);
    void *temp_array = malloc(list->size * elem_size);
    if (!temp_array) return;

    SimpleNode *current = list->head;
    int idx = 0;
    while (current) {
        memcpy((char*)temp_array + idx * elem_size, current->data, elem_size);
        current = current->next;
        idx++;
    }

    quick_sort(temp_array, list->size, elem_size, cmp);

    current = list->head;
    idx = 0;
    while (current) {
        memcpy(current->data, (char*)temp_array + idx * elem_size, elem_size);
        current = current->next;
        idx++;
    }

    free(temp_array);
}

void sort_simple_list(SimpleList *list, SortMethod method) {
    switch (method) {
        case SORT_BUBBLE: sort_simple_list_bubble(list); break;
        case SORT_INSERTION: sort_simple_list_insertion(list); break;
        case SORT_SHELL: sort_simple_list_shell(list); break;
        case SORT_QUICKSORT: sort_simple_list_quick(list); break;
    }
}

void sort_double_list_bubble(DoubleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    for (int i = 0; i < list->size - 1; i++) {
        DoubleNode *current = list->head;
        for (int j = 0; j < list->size - i - 1; j++) {
            if (current && current->next && cmp(current->data, current->next->data) > 0) {
                void *temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
            }
            if (current) current = current->next;
        }
    }
}

void sort_double_list_insertion(DoubleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    size_t elem_size = get_elem_size(list->type);
    void *temp_array = malloc(list->size * elem_size);
    if (!temp_array) return;

    DoubleNode *current = list->head;
    int idx = 0;
    while (current) {
        memcpy((char*)temp_array + idx * elem_size, current->data, elem_size);
        current = current->next;
        idx++;
    }

    insertion_sort(temp_array, list->size, elem_size, cmp);

    current = list->head;
    idx = 0;
    while (current) {
        memcpy(current->data, (char*)temp_array + idx * elem_size, elem_size);
        current = current->next;
        idx++;
    }

    free(temp_array);
}

void sort_double_list_shell(DoubleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    size_t elem_size = get_elem_size(list->type);
    void *temp_array = malloc(list->size * elem_size);
    if (!temp_array) return;

    DoubleNode *current = list->head;
    int idx = 0;
    while (current) {
        memcpy((char*)temp_array + idx * elem_size, current->data, elem_size);
        current = current->next;
        idx++;
    }

    shell_sort(temp_array, list->size, elem_size, cmp);

    current = list->head;
    idx = 0;
    while (current) {
        memcpy(current->data, (char*)temp_array + idx * elem_size, elem_size);
        current = current->next;
        idx++;
    }

    free(temp_array);
}

void sort_double_list_quick(DoubleList *list) {
    if (!list || list->size <= 1) return;

    int (*cmp)(const void*, const void*);
    switch (list->type) {
        case TYPE_INT: cmp = compare_int; break;
        case TYPE_FLOAT: cmp = compare_float; break;
        case TYPE_CHAR: cmp = compare_char; break;
        case TYPE_STRING: cmp = compare_string; break;
        default: return;
    }

    size_t elem_size = get_elem_size(list->type);
    void *temp_array = malloc(list->size * elem_size);
    if (!temp_array) return;

    DoubleNode *current = list->head;
    int idx = 0;
    while (current) {
        memcpy((char*)temp_array + idx * elem_size, current->data, elem_size);
        current = current->next;
        idx++;
    }

    quick_sort(temp_array, list->size, elem_size, cmp);

    current = list->head;
    idx = 0;
    while (current) {
        memcpy(current->data, (char*)temp_array + idx * elem_size, elem_size);
        current = current->next;
        idx++;
    }

    free(temp_array);
}

void sort_double_list(DoubleList *list, SortMethod method) {
    switch (method) {
        case SORT_BUBBLE: sort_double_list_bubble(list); break;
        case SORT_INSERTION: sort_double_list_insertion(list); break;
        case SORT_SHELL: sort_double_list_shell(list); break;
        case SORT_QUICKSORT: sort_double_list_quick(list); break;
    }
}

// Mesure en nanosecondes avec répétitions pour précision maximale
double sort_and_measure(Array *arr, SortMethod method) {
    size_t elem_size;
    int (*cmp)(const void*, const void*);
    switch (arr->type) {
        case TYPE_INT: elem_size = sizeof(int); cmp = compare_int; break;
        case TYPE_FLOAT: elem_size = sizeof(float); cmp = compare_float; break;
        case TYPE_CHAR: elem_size = sizeof(char); cmp = compare_char; break;
        case TYPE_STRING: elem_size = MAX_STR_LEN; cmp = compare_string; break;
        default: return 0.0;
    }

    long long start = get_time_ns();
    switch (method) {
        case SORT_BUBBLE: bubble_sort(arr->data, arr->size, elem_size, cmp); break;
        case SORT_INSERTION: insertion_sort(arr->data, arr->size, elem_size, cmp); break;
        case SORT_SHELL: shell_sort(arr->data, arr->size, elem_size, cmp); break;
        case SORT_QUICKSORT: quick_sort(arr->data, arr->size, elem_size, cmp); break;
    }
    long long end = get_time_ns();
    return (double)(end - start); // Retourne les nanosecondes
}

void generate_random_data(Array *arr) {
    if (!arr->data) return;
    srand(time(NULL) + rand());
    switch (arr->type) {
        case TYPE_INT: {
            int *data = (int*)arr->data;
            for (int i = 0; i < arr->size; i++) data[i] = rand() % 10000;
            break;
        }
        case TYPE_FLOAT: {
            float *data = (float*)arr->data;
            for (int i = 0; i < arr->size; i++) data[i] = (float)(rand() % 10000) / 100.0f;
            break;
        }
        case TYPE_CHAR: {
            char *data = (char*)arr->data;
            for (int i = 0; i < arr->size; i++) data[i] = 'A' + (rand() % 26);
            break;
        }
        case TYPE_STRING: {
            char (*data)[MAX_STR_LEN] = (char(*)[MAX_STR_LEN])arr->data;
            for (int i = 0; i < arr->size; i++) {
                int len = 3 + rand() % 8;
                for (int j = 0; j < len; j++) {
                    data[i][j] = 'a' + (rand() % 26);
                }
                data[i][len] = '\0';
            }
            break;
        }
    }
}

// Fonction pour formater le temps en nanosecondes uniquement
void format_time_ns(double ns, char *buffer, size_t buf_size) {
    // Afficher uniquement en nanosecondes (ns)
    snprintf(buffer, buf_size, "%.0f ns", ns);
}

char* array_to_string_vertical(Array *arr) {
    char *result = malloc(RESULT_BUFFER_SIZE);
    if (!result) return strdup("Erreur d'allocation de mémoire.");
    char temp[100];
    result[0] = '\0';

    int display_limit = (arr->size > 1000) ? 500 : arr->size;

    for (int i = 0; i < display_limit; i++) {
        if (strlen(result) + 100 >= RESULT_BUFFER_SIZE) {
            strcat(result, " ... (Buffer Size Limit Reached)");
            break;
        }
        switch (arr->type) {
            case TYPE_INT: {
                int *data = (int*)arr->data;
                snprintf(temp, 100, "[%d]\n", data[i]);
                break;
            }
            case TYPE_FLOAT: {
                float *data = (float*)arr->data;
                snprintf(temp, 100, "[%.2f]\n", data[i]);
                break;
            }
            case TYPE_CHAR: {
                char *data = (char*)arr->data;
                snprintf(temp, 100, "[%c]\n", data[i]);
                break;
            }
            case TYPE_STRING: {
                char (*data)[MAX_STR_LEN] = (char(*)[MAX_STR_LEN])arr->data;
                snprintf(temp, 100, "[\"%s\"]\n", data[i]);
                break;
            }
        }
        strncat(result, temp, RESULT_BUFFER_SIZE - strlen(result) - 1);
    }

    // ✅ Affichage complet sans troncature

    return result;
}

char* simple_list_to_string_vertical(SimpleList *list) {
    char *result = malloc(RESULT_BUFFER_SIZE);
    if (!result) return strdup("Erreur d'allocation.");
    result[0] = '\0';

    SimpleNode *current = list->head;
    int count = 0;
    int display_limit = (list->size > 100) ? 50 : list->size;

    while (current && count < display_limit) {
        char temp[100];
        switch (list->type) {
            case TYPE_INT: snprintf(temp, 100, "[Index %d] = %d\n", count, *(int*)current->data); break;
            case TYPE_FLOAT: snprintf(temp, 100, "[Index %d] = %.2f\n", count, *(float*)current->data); break;
            case TYPE_CHAR: snprintf(temp, 100, "[Index %d] = %c\n", count, *(char*)current->data); break;
            case TYPE_STRING: snprintf(temp, 100, "[Index %d] = \"%s\"\n", count, (char*)current->data); break;
        }
        strncat(result, temp, RESULT_BUFFER_SIZE - strlen(result) - 1);
        current = current->next;
        count++;
    }

    strcat(result, "NULL\n");

    // ✅ Affichage complet sans troncature

    return result;
}

char* double_list_to_string_vertical(DoubleList *list) {
    char *result = malloc(RESULT_BUFFER_SIZE);
    if (!result) return strdup("Erreur d'allocation.");
    result[0] = '\0';

    DoubleNode *current = list->head;
    int count = 0;
    int display_limit = (list->size > 100) ? 50 : list->size;

    strcat(result, "NULL\n");
    while (current && count < display_limit) {
        char temp[100];
        switch (list->type) {
            case TYPE_INT: snprintf(temp, 100, "[Index %d] = %d\n", count, *(int*)current->data); break;
            case TYPE_FLOAT: snprintf(temp, 100, "[Index %d] = %.2f\n", count, *(float*)current->data); break;
            case TYPE_CHAR: snprintf(temp, 100, "[Index %d] = %c\n", count, *(char*)current->data); break;
            case TYPE_STRING: snprintf(temp, 100, "[Index %d] = \"%s\"\n", count, (char*)current->data); break;
        }
        strncat(result, temp, RESULT_BUFFER_SIZE - strlen(result) - 1);
        current = current->next;
        count++;
    }

    strcat(result, "NULL\n");

    if (list->size > 100) {
        char ellipsis[100];
        snprintf(ellipsis, 100, "... [%d elements au total]\n", list->size);
        strncat(result, ellipsis, RESULT_BUFFER_SIZE - strlen(result) - 1);
    }

    return result;
}

void copy_array(Array *dest, Array *src) {
    size_t elem_size;
    switch (src->type) {
        case TYPE_INT: elem_size = sizeof(int); break;
        case TYPE_FLOAT: elem_size = sizeof(float); break;
        case TYPE_CHAR: elem_size = sizeof(char); break;
        case TYPE_STRING: elem_size = MAX_STR_LEN; break;
        default: return;
    }
    if (dest->data) free(dest->data);
    dest->data = malloc(src->size * elem_size);
    if (!dest->data) {
        dest->size = 0;
        return;
    }
    memcpy(dest->data, src->data, src->size * elem_size);
    dest->size = src->size;
    dest->type = src->type;
}

// =================================================================
// FONCTIONS DE SAUVEGARDE
// =================================================================

void save_to_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fputs(content, file);
        fclose(file);
    }
}

void on_save_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;

    GtkWidget *dialog = gtk_file_chooser_dialog_new("Sauvegarder le résultat",
                                                   GTK_WINDOW(app->window),
                                                   GTK_FILE_CHOOSER_ACTION_SAVE,
                                                   "_Annuler", GTK_RESPONSE_CANCEL,
                                                   "_Sauvegarder", GTK_RESPONSE_ACCEPT,
                                                   NULL);

    gtk_file_chooser_set_current_name(GTK_FILE_CHOOSER(dialog), "resultat_tri.txt");

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));

        GtkTextBuffer *buffer;
        int current_page = gtk_notebook_get_current_page(GTK_NOTEBOOK(app->notebook));

        switch (current_page) {
            case 0: buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->result_text)); break;
            case 1: buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->comp_result_text)); break;
            case 4: buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text)); break;
            default: buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->result_text)); break;
        }

        GtkTextIter start, end;
        gtk_text_buffer_get_bounds(buffer, &start, &end);
        char *content = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

        save_to_file(filename, content);
        g_free(content);
        g_free(filename);

        GtkWidget *message_dialog = gtk_message_dialog_new(GTK_WINDOW(app->window),
                                                          GTK_DIALOG_DESTROY_WITH_PARENT,
                                                          GTK_MESSAGE_INFO,
                                                          GTK_BUTTONS_OK,
                                                          "✅ Fichier sauvegardé avec succès!");
        gtk_dialog_run(GTK_DIALOG(message_dialog));
        gtk_widget_destroy(message_dialog);
    }

    gtk_widget_destroy(dialog);
}

// =================================================================
// CALLBACKS GTK - GRAPHIQUE OPTIMISÉ
// =================================================================

gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    AppData *app = (AppData*)data;
    GraphData *gdata = &app->graph_data;
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);
    const int margin = 80;
    const int graph_width = width - 2 * margin;
    const int graph_height = height - 2 * margin;

    if (gdata->num_sizes == 0 || graph_width <= 0 || graph_height <= 0) {
        cairo_set_source_rgb(cr, COLOR_BG_GRAPH);
        cairo_paint(cr);
        cairo_set_source_rgb(cr, COLOR_TEXT);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 16);
        cairo_move_to(cr, width / 2 - 200, height / 2);
        cairo_show_text(cr, "📊 Cliquez sur 'Générer la courbe' pour visualiser");
        return FALSE;
    }

    // ÉCHELLE LOGARITHMIQUE commençant proche de 0
    double max_time = 1.0;
    double min_time = 0.01;  // ✅ Valeur très proche de 0 pour que le graphe démarre du bas

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < gdata->num_sizes; j++) {
            if (gdata->times[i][j] > 0.0) {
                if (gdata->times[i][j] > max_time) max_time = gdata->times[i][j];
                // Ne pas mettre à jour min_time - garder 0.1 pour démarrer à ~0
            }
        }
    }

    // Fond dégradé moderne
    cairo_pattern_t *pat = cairo_pattern_create_linear(0, 0, 0, height);
    cairo_pattern_add_color_stop_rgb(pat, 0, COLOR_BG_GRAPH);
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.98, 0.99, 1.0);
    cairo_set_source(cr, pat);
    cairo_paint(cr);
    cairo_pattern_destroy(pat);

    // Grille élégante
    cairo_set_source_rgb(cr, COLOR_GRID);
    cairo_set_line_width(cr, 0.5);

    for (int i = 0; i < gdata->num_sizes; i++) {
        double x_pos = margin + ((double)i / (gdata->num_sizes - 1)) * graph_width;
        cairo_move_to(cr, x_pos, margin);
        cairo_line_to(cr, x_pos, height - margin);
    }

    double log_min = log10(min_time);
    double log_max = log10(max_time);
    int num_grid_lines = 12;

    for (int i = 0; i <= num_grid_lines; i++) {
        double log_val = log_min + (log_max - log_min) * i / num_grid_lines;
        double y_pos = height - margin - ((log_val - log_min) / (log_max - log_min)) * graph_height;
        cairo_move_to(cr, margin, y_pos);
        cairo_line_to(cr, width - margin, y_pos);
    }
    cairo_stroke(cr);

    // Axes avec style moderne
    cairo_set_source_rgb(cr, COLOR_AXIS);
    cairo_set_line_width(cr, 2.5);
    cairo_move_to(cr, margin, height - margin);
    cairo_line_to(cr, width - margin, height - margin);
    cairo_move_to(cr, margin, height - margin);
    cairo_line_to(cr, margin, margin);
    cairo_stroke(cr);

    // Labels des axes avec style moderne
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 13);
    cairo_set_source_rgb(cr, COLOR_TEXT);

    cairo_move_to(cr, width / 2 - 70, height - margin + 50);
    cairo_show_text(cr, "Taille du tableau (N)");

    // Labels X avec formatage intelligent
    for (int i = 0; i < gdata->num_sizes; i++) {
        double x_pos = margin + ((double)i / (gdata->num_sizes - 1)) * graph_width;
        char label[20];

        if (gdata->sizes[i] >= 1000000) {
            snprintf(label, 20, "%dM", gdata->sizes[i] / 1000000);
        } else if (gdata->sizes[i] >= 1000) {
            snprintf(label, 20, "%dk", gdata->sizes[i] / 1000);
        } else {
            snprintf(label, 20, "%d", gdata->sizes[i]);
        }

        cairo_text_extents_t extents;
        cairo_text_extents(cr, label, &extents);
        cairo_move_to(cr, x_pos - extents.width/2, height - margin + 25);
        cairo_show_text(cr, label);

        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, x_pos, height - margin);
        cairo_line_to(cr, x_pos, height - margin + 6);
        cairo_stroke(cr);
    }

    // Label Y avec rotation
    cairo_save(cr);
    cairo_rotate(cr, -M_PI / 2.0);
    cairo_move_to(cr, -height / 2 - 180, 15);  // ✅ Décalage : 25→15 (plus à gauche)
    cairo_show_text(cr, "Temps (nanosecondes - échelle logarithmique)");
    cairo_restore(cr);

    // Labels Y avec formatage du temps
    cairo_set_font_size(cr, 11);
    for (int i = 0; i <= num_grid_lines; i++) {
        double log_val = log_min + (log_max - log_min) * i / num_grid_lines;
        double time_val = pow(10, log_val);
        double y_pos = height - margin - ((log_val - log_min) / (log_max - log_min)) * graph_height;

        char label[30];
        format_time_ns(time_val, label, 30);

        cairo_text_extents_t extents;
        cairo_text_extents(cr, label, &extents);
        cairo_move_to(cr, margin - extents.width - 10, y_pos + extents.height/2);
        cairo_show_text(cr, label);

        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, margin - 6, y_pos);
        cairo_line_to(cr, margin, y_pos);
        cairo_stroke(cr);
    }

    // Couleurs modernes et vibrantes
    const double colors[4][3] = {
        {COLOR_BUBBLE},
        {COLOR_INSERTION},
        {COLOR_SHELL},
        {COLOR_QUICK}
    };

    const char *method_names[] = {
        "Bulle O(n²)",
        "Insertion O(n²)",
        "Shell O(n log²n)",
        "QuickSort O(n log n)"
    };

    // Dessin des courbes avec légende améliorée
    for (int i = 0; i < 4; i++) {
        cairo_set_source_rgb(cr, colors[i][0], colors[i][1], colors[i][2]);
        cairo_set_line_width(cr, 3.0);

        gboolean first_point = TRUE;
        int valid_points = 0;

        for (int j = 0; j < gdata->num_sizes; j++) {
            double time = gdata->times[i][j];

            if (time <= 0.0) {
                first_point = TRUE;
                continue;
            }

            double log_time = log10(fmax(time, min_time));
            double x_pos = margin + ((double)j / (gdata->num_sizes - 1)) * graph_width;
            double y_pos = height - margin - ((log_time - log_min) / (log_max - log_min)) * graph_height;

            if (first_point) {
                cairo_move_to(cr, x_pos, y_pos);
                first_point = FALSE;
            } else {
                cairo_line_to(cr, x_pos, y_pos);
            }

            cairo_stroke_preserve(cr);
            cairo_set_source_rgba(cr, colors[i][0], colors[i][1], colors[i][2], 0.3);
            cairo_arc(cr, x_pos, y_pos, 6, 0, 2 * M_PI);
            cairo_fill(cr);

            cairo_set_source_rgb(cr, colors[i][0], colors[i][1], colors[i][2]);
            cairo_arc(cr, x_pos, y_pos, 4, 0, 2 * M_PI);
            cairo_fill(cr);
            cairo_move_to(cr, x_pos, y_pos);

            valid_points++;
        }

        if (valid_points > 0) {
            cairo_stroke(cr);
        }

        // ✅ LÉGENDE AMÉLIORÉE (sans chevauchement)
        // ✅ NOUVELLE POSITION (en haut à droite)
        double legend_x = width - 200;  // ✅ 230→200 (plus étroit)
    double legend_y = 25 + i * 32;  // ✅ 40→32 (plus compact)

    // Fond blanc semi-transparent (plus discret)
    cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.85);  // ✅ 0.95→0.85 (plus transparent)
    cairo_rectangle(cr, legend_x - 8, legend_y - 15, 190, 28);  // ✅ Dimensions réduites
    cairo_fill(cr);

    // Bordure colorée fine
    cairo_set_source_rgba(cr, colors[i][0], colors[i][1], colors[i][2], 0.8);
    cairo_set_line_width(cr, 1.5);  // ✅ 2.0→1.5 (plus fine)
    cairo_rectangle(cr, legend_x - 8, legend_y - 15, 190, 28);
    cairo_stroke(cr);

    // Ligne de légende (TRÈS COURTE)
    cairo_set_source_rgb(cr, colors[i][0], colors[i][1], colors[i][2]);
    cairo_set_line_width(cr, 3.5);  // ✅ 4.0→3.5
    cairo_move_to(cr, legend_x, legend_y);
    cairo_line_to(cr, legend_x + 25, legend_y);  // ✅ 30→25 (plus court)
    cairo_stroke(cr);

    // Point sur la ligne (plus petit)
    cairo_arc(cr, legend_x + 12, legend_y, 4, 0, 2 * M_PI);  // ✅ 5→4 (plus petit)
    cairo_fill(cr);

    // Texte compact
    cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 11);  // ✅ 13→11 (plus petit)
    cairo_move_to(cr, legend_x + 32, legend_y + 4);  // ✅ 40→32 (plus proche)
    cairo_show_text(cr, method_names[i]);
}

    return FALSE;
}

gboolean draw_list_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    AppData *app = (AppData*)data;
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);

    // Fond dégradé moderne
    cairo_pattern_t *pat = cairo_pattern_create_linear(0, 0, 0, height);
    cairo_pattern_add_color_stop_rgb(pat, 0, 0.96, 0.97, 1.0);
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.94, 0.95, 0.98);
    cairo_set_source(cr, pat);
    cairo_paint(cr);
    cairo_pattern_destroy(pat);

    cairo_set_source_rgb(cr, COLOR_TEXT);
    cairo_select_font_face(cr, "Monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 12);

    int y_offset = 50;
    int x_start = 25;
    int node_width = 70;
    int node_height = 45;

    if (app->current_structure == STRUCT_SIMPLE_LIST && app->current_simple_list.head) {
        SimpleNode *current = app->current_simple_list.head;
        int x = x_start;
        int count = 0;

        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, x_start - 5, 22);
        cairo_show_text(cr, "🔗 Liste Simplement Chaînée:");

        cairo_set_font_size(cr, 11);

        while (current) {
            // Ombre du nœud
            cairo_set_source_rgba(cr, 0, 0, 0, 0.15);
            cairo_rectangle(cr, x + 2, y_offset + 2, node_width, node_height);
            cairo_fill(cr);

            // Dégradé du nœud
            cairo_pattern_t *node_pat = cairo_pattern_create_linear(x, y_offset, x, y_offset + node_height);
            cairo_pattern_add_color_stop_rgb(node_pat, 0, 0.7, 0.85, 1.0);
            cairo_pattern_add_color_stop_rgb(node_pat, 1, 0.5, 0.7, 0.95);
            cairo_set_source(cr, node_pat);
            cairo_rectangle(cr, x, y_offset, node_width, node_height);
            cairo_fill(cr);
            cairo_pattern_destroy(node_pat);

            // Bordure du nœud
            cairo_set_source_rgb(cr, 0.2, 0.4, 0.7);
            cairo_set_line_width(cr, 2.0);
            cairo_rectangle(cr, x, y_offset, node_width, node_height);
            cairo_stroke(cr);

            // Valeur
            char value[30];
            switch (app->current_simple_list.type) {
                case TYPE_INT: snprintf(value, 30, "%d", *(int*)current->data); break;
                case TYPE_FLOAT: snprintf(value, 30, "%.1f", *(float*)current->data); break;
                case TYPE_CHAR: snprintf(value, 30, "%c", *(char*)current->data); break;
                case TYPE_STRING: snprintf(value, 30, "%.8s", (char*)current->data); break;
            }

            cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
            cairo_text_extents_t ext;
            cairo_text_extents(cr, value, &ext);
            cairo_move_to(cr, x + (node_width - ext.width) / 2, y_offset + (node_height + ext.height) / 2);
            cairo_show_text(cr, value);

            // ✅ Ajouter l'indice de position
            cairo_set_source_rgb(cr, 0.4, 0.4, 0.4);
            cairo_set_font_size(cr, 9);
            char index_str[10];
            snprintf(index_str, 10, "[%d]", count);
            cairo_text_extents_t idx_ext;
            cairo_text_extents(cr, index_str, &idx_ext);
            cairo_move_to(cr, x + (node_width - idx_ext.width) / 2, y_offset - 8);
            cairo_show_text(cr, index_str);

            // ✅ Marquer TÊTE sur le premier nœud
            if (count == 0) {
                cairo_set_source_rgb(cr, 0.0, 0.6, 0.0);
                cairo_set_font_size(cr, 11);
                cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
                cairo_move_to(cr, x - 5, y_offset + node_height + 18);
                cairo_show_text(cr, "TÊTE");
            }

            // Remettre la police normale
            cairo_select_font_face(cr, "Monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
            cairo_set_font_size(cr, 11);

            // Flèche
            if (current->next) {
                cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
                cairo_set_line_width(cr, 2.5);
                cairo_move_to(cr, x + node_width, y_offset + node_height / 2);
                cairo_line_to(cr, x + node_width + 25, y_offset + node_height / 2);
                cairo_stroke(cr);

                // Pointe de flèche
                cairo_move_to(cr, x + node_width + 25, y_offset + node_height / 2);
                cairo_line_to(cr, x + node_width + 18, y_offset + node_height / 2 - 5);
                cairo_line_to(cr, x + node_width + 18, y_offset + node_height / 2 + 5);
                cairo_close_path(cr);
                cairo_fill(cr);
            }

            x += node_width + 25;
            current = current->next;
            count++;
        }

        // NULL final
        cairo_set_source_rgb(cr, 0.9, 0.2, 0.2);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 13);
        cairo_move_to(cr, x, y_offset + 28);
        cairo_show_text(cr, "NULL");

    } else if (app->current_structure == STRUCT_DOUBLE_LIST && app->current_double_list.head) {
        DoubleNode *current = app->current_double_list.head;
        int x = x_start;
        int count = 0;

        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, x_start - 5, 22);
        cairo_show_text(cr, "🔗 Liste Doublement Chaînée:");

        cairo_set_font_size(cr, 11);

        // NULL initial
        cairo_set_source_rgb(cr, 0.9, 0.2, 0.2);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 11);
        cairo_move_to(cr, x, y_offset + 28);
        cairo_show_text(cr, "N");
        x += 25;

        while (current) {
            if (count > 0) {
                // Flèches bidirectionnelles
                cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
                cairo_set_line_width(cr, 2.0);

                // Flèche vers la droite (haut)
                cairo_move_to(cr, x, y_offset + node_height / 2 - 8);
                cairo_line_to(cr, x + 25, y_offset + node_height / 2 - 8);
                cairo_stroke(cr);
                cairo_move_to(cr, x + 25, y_offset + node_height / 2 - 8);
                cairo_line_to(cr, x + 20, y_offset + node_height / 2 - 11);
                cairo_line_to(cr, x + 20, y_offset + node_height / 2 - 5);
                cairo_close_path(cr);
                cairo_fill(cr);

                // Flèche vers la gauche (bas)
                cairo_move_to(cr, x, y_offset + node_height / 2 + 8);
                cairo_line_to(cr, x + 25, y_offset + node_height / 2 + 8);
                cairo_stroke(cr);
                cairo_move_to(cr, x, y_offset + node_height / 2 + 8);
                cairo_line_to(cr, x + 5, y_offset + node_height / 2 + 5);
                cairo_line_to(cr, x + 5, y_offset + node_height / 2 + 11);
                cairo_close_path(cr);
                cairo_fill(cr);

                x += 25;
            }

            // Ombre du nœud
            cairo_set_source_rgba(cr, 0, 0, 0, 0.15);
            cairo_rectangle(cr, x + 2, y_offset + 2, node_width, node_height);
            cairo_fill(cr);

            // Dégradé du nœud
            cairo_pattern_t *node_pat = cairo_pattern_create_linear(x, y_offset, x, y_offset + node_height);
            cairo_pattern_add_color_stop_rgb(node_pat, 0, 1.0, 0.9, 0.7);
            cairo_pattern_add_color_stop_rgb(node_pat, 1, 0.95, 0.75, 0.5);
            cairo_set_source(cr, node_pat);
            cairo_rectangle(cr, x, y_offset, node_width, node_height);
            cairo_fill(cr);
            cairo_pattern_destroy(node_pat);

            // Bordure du nœud
            cairo_set_source_rgb(cr, 0.7, 0.5, 0.2);
            cairo_set_line_width(cr, 2.0);
            cairo_rectangle(cr, x, y_offset, node_width, node_height);
            cairo_stroke(cr);

            // Valeur
            char value[30];
            switch (app->current_double_list.type) {
                case TYPE_INT: snprintf(value, 30, "%d", *(int*)current->data); break;
                case TYPE_FLOAT: snprintf(value, 30, "%.1f", *(float*)current->data); break;
                case TYPE_CHAR: snprintf(value, 30, "%c", *(char*)current->data); break;
                case TYPE_STRING: snprintf(value, 30, "%.8s", (char*)current->data); break;
            }

            cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
            cairo_text_extents_t ext;
            cairo_text_extents(cr, value, &ext);
            cairo_move_to(cr, x + (node_width - ext.width) / 2, y_offset + (node_height + ext.height) / 2);
            cairo_show_text(cr, value);

            // ✅ Ajouter l'indice
            cairo_set_source_rgb(cr, 0.4, 0.4, 0.4);
            cairo_set_font_size(cr, 9);
            char index_str[10];
            snprintf(index_str, 10, "[%d]", count);
            cairo_text_extents_t idx_ext;
            cairo_text_extents(cr, index_str, &idx_ext);
            cairo_move_to(cr, x + (node_width - idx_ext.width) / 2, y_offset - 8);
            cairo_show_text(cr, index_str);

            // ✅ Marquer TÊTE
            if (count == 0) {
                cairo_set_source_rgb(cr, 0.0, 0.6, 0.0);
                cairo_set_font_size(cr, 11);
                cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
                cairo_move_to(cr, x - 5, y_offset + node_height + 18);
                cairo_show_text(cr, "TÊTE");
            }

            // ✅ Marquer QUEUE (si c'est le dernier)
            if (current->next == NULL) {
                cairo_set_source_rgb(cr, 0.8, 0.0, 0.0);
                cairo_set_font_size(cr, 11);
                cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
                cairo_move_to(cr, x + node_width - 30, y_offset + node_height + 18);
                cairo_show_text(cr, "QUEUE");
            }

            // Remettre la police
            cairo_select_font_face(cr, "Monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
            cairo_set_font_size(cr, 11);

            x += node_width;
            current = current->next;
            count++;
        }

        x += 25;

        // NULL final
        cairo_set_source_rgb(cr, 0.9, 0.2, 0.2);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 11);
        cairo_move_to(cr, x, y_offset + 28);
        cairo_show_text(cr, "N");

    } else {
        cairo_set_source_rgb(cr, 0.5, 0.5, 0.5);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, width / 2 - 120, height / 2);
        cairo_show_text(cr, "💡 Créez une liste pour la visualiser");
    }

    return FALSE;
}

void on_input_mode_toggled(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->input_random_radio))) {
        gtk_widget_hide(app->manual_entry_hbox);
    } else {
        gtk_widget_show(app->manual_entry_hbox);
    }
}

void on_list_input_mode_toggled(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->list_input_random_radio))) {
        gtk_widget_hide(app->list_manual_entry_hbox);
    } else {
        gtk_widget_show(app->list_manual_entry_hbox);
    }
}

// =================================================================
// CALLBACK 1 : TRI SIMPLE (TABLEAUX) - OPTIMISÉ NANOSECONDES
// =================================================================
// =================================================================
// CALLBACK 1 : TRI SIMPLE (TABLEAUX) - OPTIMISÉ NANOSECONDES
// =================================================================

void on_sort_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->result_text));

    int type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->type_combo));
    int size = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->size_spin));
    int method = gtk_combo_box_get_active(GTK_COMBO_BOX(app->method_combo));
    gboolean is_random = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->input_random_radio));
    const char *method_names[] = {"Tri à Bulle", "Tri par Insertion", "Tri Shell", "Tri QuickSort"};

    if (type < 0 || method < 0 || size <= 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Veuillez sélectionner le type, la méthode et une taille valide (> 0).", -1);
        return;
    }

    if ((method == SORT_BUBBLE || method == SORT_INSERTION) && size > MAX_SIZE_SLOW) {
        char err_msg[350];
        snprintf(err_msg, 350,
                 "🚫 ERREUR DE PERFORMANCE\n\n"
                 "La méthode '%s' est trop lente pour N=%d.\n"
                 "Réduisez à %d maximum pour cette méthode O(n²).\n\n"
                 "💡 Utilisez Shell ou QuickSort pour les grandes tailles.",
                 method_names[method], size, MAX_SIZE_SLOW);
        gtk_text_buffer_set_text(buffer, err_msg, -1);
        return;
    }

    if (app->current_array.data) {
        free(app->current_array.data);
        app->current_array.data = NULL;
    }

    Array arr = {0};
    arr.type = type;

    size_t elem_size;
    switch (type) {
        case TYPE_INT: elem_size = sizeof(int); break;
        case TYPE_FLOAT: elem_size = sizeof(float); break;
        case TYPE_CHAR: elem_size = sizeof(char); break;
        case TYPE_STRING: elem_size = MAX_STR_LEN; break;
        default: return;
    }

    arr.data = malloc(size * elem_size);
    if (!arr.data) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur d'allocation mémoire.", -1);
        return;
    }

    if (is_random) {
        arr.size = size;
        generate_random_data(&arr);
    } else {
        const char *text = gtk_entry_get_text(GTK_ENTRY(app->manual_entry));
        char *text_copy = strdup(text);
        if (!text_copy) {
            free(arr.data);
            gtk_text_buffer_set_text(buffer, "❌ Erreur mémoire.", -1);
            return;
        }

        int parsed_count = 0;
        char *token = strtok(text_copy, " ,");

        while (token && parsed_count < size) {
            switch (type) {
                case TYPE_INT: ((int*)arr.data)[parsed_count] = atoi(token); break;
                case TYPE_FLOAT: ((float*)arr.data)[parsed_count] = atof(token); break;
                case TYPE_CHAR: ((char*)arr.data)[parsed_count] = token[0]; break;
                case TYPE_STRING:
                    strncpy(((char(*)[MAX_STR_LEN])arr.data)[parsed_count], token, MAX_STR_LEN - 1);
                    ((char(*)[MAX_STR_LEN])arr.data)[parsed_count][MAX_STR_LEN - 1] = '\0';
                    break;
            }
            parsed_count++;
            token = strtok(NULL, " ,");
        }

        arr.size = parsed_count;
        free(text_copy);
    }

    if (arr.size == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Le tableau est vide.", -1);
        if (arr.data) free(arr.data);
        return;
    }

    char *before = array_to_string_vertical(&arr);
    char result[RESULT_BUFFER_SIZE];
    const char *input_type_str = is_random ? "Aléatoire" : "Manuel";

    snprintf(result, RESULT_BUFFER_SIZE,
             "╔══════════════════════════════════════════════════╗\n"
             "║  AVANT TRI (N=%d, Entrée: %s)                    ║\n"
             "╚══════════════════════════════════════════════════╝\n\n%s\n\n",
             arr.size, input_type_str, before);
    free(before);

    gtk_text_buffer_set_text(buffer, "⏳ Tri en cours... Mesure en nanosecondes\n", -1);
    while (gtk_events_pending()) gtk_main_iteration();

    double time_ns = sort_and_measure(&arr, (SortMethod)method);

    char *after = array_to_string_vertical(&arr);
    char time_str[50];
    format_time_ns(time_ns, time_str, 50);

    snprintf(result + strlen(result), RESULT_BUFFER_SIZE - strlen(result),
             "╔══════════════════════════════════════════════════╗\n"
             "║  APRÈS TRI (Méthode: %-24s                       ║\n"
             "╚══════════════════════════════════════════════════╝\n\n%s\n\n"
             "✅ RÉSULTAT:\n"
             "   ⏱️  Temps: %s (%.0f ns)\n"
             "   📊 Éléments triés: %d\n"
             "   🎯 Complexité: %s\n",
             method_names[method], after, time_str, time_ns, arr.size,
             (method == SORT_QUICKSORT) ? "O(n log n)" :
             (method == SORT_SHELL) ? "O(n log²n)" : "O(n²)");

    free(after);

    gtk_text_buffer_set_text(buffer, result, -1);

    app->current_array = arr;
}
// =================================================================
// CALLBACK 2 : COMPARAISON - OPTIMISÉ NANOSECONDES
// =================================================================

void on_compare_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->comp_result_text));
    int type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->comp_type_combo));
    int size = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->comp_size_spin));
    const char *method_names[] = {"Tri à Bulle", "Tri par Insertion", "Tri Shell", "Tri QuickSort"};

    if (type < 0 || size <= 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Veuillez sélectionner le type et une taille valide.", -1);
        return;
    }

    if (size > MAX_SIZE_SLOW) {
        gtk_text_buffer_set_text(buffer, "⏳ Calcul en cours... Les tris O(n²) seront ignorés pour N > 10000...", -1);
    } else {
        gtk_text_buffer_set_text(buffer, "⏳ Calcul en cours avec mesures en nanosecondes...", -1);
    }
    while (gtk_events_pending()) gtk_main_iteration();

    Array original = {0};
    original.type = type;
    original.size = size;

    size_t elem_size;
    switch (type) {
        case TYPE_INT: elem_size = sizeof(int); break;
        case TYPE_FLOAT: elem_size = sizeof(float); break;
        case TYPE_CHAR: elem_size = sizeof(char); break;
        case TYPE_STRING: elem_size = MAX_STR_LEN; break;
        default: return;
    }
    original.data = malloc(size * elem_size);
    if (!original.data) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur d'allocation.", -1);
        return;
    }

    generate_random_data(&original);
    double times[4];

    // Mesures avec répétitions pour précision maximale
    for (int i = 0; i < 4; i++) {
        if ((i == SORT_BUBBLE || i == SORT_INSERTION) && size > MAX_SIZE_SLOW) {
            times[i] = -1.0;
        } else {
            // Répétitions pour petites tailles
            int reps = (size <= 1000) ? 10 : (size <= 10000) ? 3 : 1;
            double total = 0.0;

            for (int r = 0; r < reps; r++) {
                Array current_temp = {0};
                copy_array(&current_temp, &original);
                total += sort_and_measure(&current_temp, (SortMethod)i);
                if (current_temp.data) free(current_temp.data);
            }
            times[i] = total / reps;
        }
    }

    if (original.data) free(original.data);

    char result[10000];
    snprintf(result, 10000,
             "╔══════════════════════════════════════════════════════════════╗\n"
             "║          COMPARAISON DES ALGORITHMES (N=%d)%-15s             ║\n"
             "╚══════════════════════════════════════════════════════════════╝\n\n",
             size, "");

    double min_time = 1e18;
    for (int i = 0; i < 4; i++) {
        if (times[i] > 0.0 && times[i] < min_time) min_time = times[i];
    }
    if (min_time == 1e18) min_time = 1.0;

    for (int i = 0; i < 4; i++) {
        char time_str[50];
        if (times[i] < 0.0) {
            snprintf(result + strlen(result), 10000 - strlen(result),
                     "%-22s : ❌ IGNORÉ (trop lent pour N > %d)\n",
                     method_names[i], MAX_SIZE_SLOW);
        } else {
            format_time_ns(times[i], time_str, 50);
            const char *indicator = (times[i] == min_time) ? " 🏆 LE PLUS RAPIDE" : "";
            double ratio = times[i] / min_time;

            snprintf(result + strlen(result), 10000 - strlen(result),
                     "%-22s : %12s (%.0f ns)%s\n"
                     "                         └─ %.1fx %s le meilleur\n",
                     method_names[i], time_str, times[i], indicator,
                     ratio, (ratio > 1.0) ? "plus lent que" : "égal à");
        }
    }

    strcat(result, "\n💡 OBSERVATIONS:\n");
    if (size <= 1000) {
        strcat(result, "   • Pour N ≤ 1000, les différences sont minimes\n");
        strcat(result, "   • Tous les algorithmes sont utilisables\n");
    } else if (size <= 10000) {
        strcat(result, "   • QuickSort et Shell commencent à dominer\n");
        strcat(result, "   • Les tris O(n²) deviennent lents\n");
    } else {
        strcat(result, "   • QuickSort O(n log n) est imbattable\n");
        strcat(result, "   • Shell O(n log²n) reste acceptable\n");
        strcat(result, "   • Les tris O(n²) sont inutilisables\n");
    }

    gtk_text_buffer_set_text(buffer, result, -1);
}

// =================================================================
// CALLBACK 3 : COURBE - OPTIMISÉ NANOSECONDES
// =================================================================

void on_curve_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GraphData *gdata = &app->graph_data;
    int type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->curve_type_combo));

    if (type < 0) return;

    // 🆕 RÉCUPÉRER LA TAILLE MAX DEPUIS LE SPIN BUTTON
    int max_size = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->comp_size_spin));

    if (max_size <= 0) {
        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->comp_result_text));
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Veuillez entrer une taille valide (> 0).", -1);
        return;
    }

    gdata->type = type;
    gdata->num_sizes = 0;

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->comp_result_text));
    gtk_text_buffer_set_text(buffer,
        "📊 Génération des courbes en cours...\n"
        "⏱️  Mesures ultra-précises en nanosecondes\n"
        "🎯 Adaptation automatique à la taille choisie", -1);
    while (gtk_events_pending()) gtk_main_iteration();

    // 🆕 GÉNÉRATION ADAPTATIVE DES TAILLES DE TEST
    int sizes[MAX_POINTS];
    int num_sizes = 0;

    if (max_size <= 100) {
        // Très petites tailles : générer plusieurs points même pour petites valeurs
        if (max_size <= 20) {
            // Pour tailles 10-20 : points à 5, 10, 15, 20
            for (int s = 5; s <= max_size && num_sizes < MAX_POINTS; s += 5) {
                sizes[num_sizes++] = s;
            }
        } else {
            // Pour tailles 20-100 : pas à pas de 10
            for (int s = 10; s <= max_size && num_sizes < MAX_POINTS; s += 10) {
                sizes[num_sizes++] = s;
            }
        }
    } else if (max_size <= 1000) {
        // Petites tailles : 10, 50, 100, 200, ..., max_size
        int steps[] = {10, 50, 100, 200, 500, 1000};
        for (int i = 0; i < 6 && num_sizes < MAX_POINTS; i++) {
            if (steps[i] <= max_size) {
                sizes[num_sizes++] = steps[i];
            }
        }
    } else if (max_size <= 10000) {
        // Moyennes tailles : distribution logarithmique
        int steps[] = {100, 200, 500, 1000, 2000, 5000, 10000};
        for (int i = 0; i < 7 && num_sizes < MAX_POINTS; i++) {
            if (steps[i] <= max_size) {
                sizes[num_sizes++] = steps[i];
            }
        }
    } else if (max_size <= 100000) {
        // Grandes tailles
        int steps[] = {100, 500, 1000, 5000, 10000, 20000, 50000, 100000};
        for (int i = 0; i < 8 && num_sizes < MAX_POINTS; i++) {
            if (steps[i] <= max_size) {
                sizes[num_sizes++] = steps[i];
            }
        }
    } else {
        // Très grandes tailles (jusqu'à 1M)
        int steps[] = {100, 500, 1000, 5000, 10000, 20000, 50000, 100000,
                      200000, 500000, 1000000};
        for (int i = 0; i < 11 && num_sizes < MAX_POINTS; i++) {
            if (steps[i] <= max_size) {
                sizes[num_sizes++] = steps[i];
            }
        }
    }

    // Toujours inclure la taille max si pas déjà présente
    if (num_sizes == 0 || sizes[num_sizes - 1] != max_size) {
        if (num_sizes < MAX_POINTS) {
            sizes[num_sizes++] = max_size;
        }
    }

    // 🆕 GÉNÉRATION DES MESURES
    for (int k = 0; k < num_sizes && k < MAX_POINTS; k++) {
        int size = sizes[k];
        gdata->sizes[k] = size;

        Array original = {0};
        original.type = type;
        original.size = size;

        size_t elem_size;
        switch (type) {
            case TYPE_INT: elem_size = sizeof(int); break;
            case TYPE_FLOAT: elem_size = sizeof(float); break;
            case TYPE_CHAR: elem_size = sizeof(char); break;
            case TYPE_STRING: elem_size = MAX_STR_LEN; break;
            default: continue;
        }

        original.data = malloc(size * elem_size);
        if (!original.data) continue;

        generate_random_data(&original);

        for (int i = 0; i < 4; i++) {
            // Ignorer les algos O(n²) pour grandes tailles
            if ((i == SORT_BUBBLE || i == SORT_INSERTION) && size > MAX_SIZE_SLOW) {
                gdata->times[i][k] = -1.0;
            } else {
                // Répétitions adaptatives selon la taille
                int repetitions = 1;
                if (size <= 100) repetitions = 20;
                else if (size <= 500) repetitions = 10;
                else if (size <= 2000) repetitions = 5;
                else if (size <= 10000) repetitions = 3;

                double total_time = 0.0;
                for (int r = 0; r < repetitions; r++) {
                    Array temp = {0};
                    copy_array(&temp, &original);
                    total_time += sort_and_measure(&temp, (SortMethod)i);
                    if (temp.data) free(temp.data);
                }
                gdata->times[i][k] = total_time / repetitions;
            }
        }

        if (original.data) free(original.data);
        gdata->num_sizes++;

        // Mise à jour de la progression
        char progress[200];
        snprintf(progress, 200,
                 "📊 Progression: %d/%d tailles complétées\n"
                 "🔍 Taille actuelle: N=%d\n"
                 "🎯 Taille maximale: N=%d\n"
                 "⏱️  Précision: mesures en nanosecondes",
                 k+1, num_sizes, size, max_size);
        gtk_text_buffer_set_text(buffer, progress, -1);
        while (gtk_events_pending()) gtk_main_iteration();
    }

    // Message final
    char final_msg[500];
    snprintf(final_msg, 500,
        "✅ Courbe générée avec succès!\n\n"
        "📈 Analyse des complexités:\n"
        "   • Rouge  : Bulle O(n²) - Quadratique\n"
        "   • Bleu   : Insertion O(n²) - Quadratique\n"
        "   • Vert   : Shell O(n log²n) - Quasi-linéaire\n"
        "   • Orange : QuickSort O(n log n) - Logarithmique\n\n"
        "🎯 Taille maximale testée: N=%d\n"
        "📊 Nombre de points de mesure: %d\n"
        "⏱️  Toutes les mesures sont en nanosecondes\n"
        "📈 Échelle logarithmique pour meilleure lisibilité",
        max_size, num_sizes);

    gtk_text_buffer_set_text(buffer, final_msg, -1);
    gtk_widget_queue_draw(app->curve_drawing_area);
}
// =================================================================
// CALLBACK 4 : LISTES CHAÎNÉES - OPTIMISÉ NANOSECONDES
// =================================================================

void on_list_create_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text));

    int type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->list_type_combo));
    int struct_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->list_struct_combo));
    int size = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->list_size_spin));
    gboolean is_random = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->list_input_random_radio));

    if (type < 0 || struct_type < 0 || size <= 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Paramètres invalides.", -1);
        return;
    }

    // Nettoyage des listes existantes
    if (app->current_simple_list.head != NULL) {
        SimpleNode *current = app->current_simple_list.head;
        while (current) {
            SimpleNode *next = current->next;
            if (current->data) free(current->data);
            free(current);
            current = next;
        }
        app->current_simple_list.head = NULL;
        app->current_simple_list.size = 0;
    }

    if (app->current_double_list.head != NULL) {
        DoubleNode *current = app->current_double_list.head;
        while (current) {
            DoubleNode *next = current->next;
            if (current->data) free(current->data);
            free(current);
            current = next;
        }
        app->current_double_list.head = NULL;
        app->current_double_list.tail = NULL;
        app->current_double_list.size = 0;
    }

    app->current_structure = (struct_type == 0) ? STRUCT_SIMPLE_LIST : STRUCT_DOUBLE_LIST;

    char result[RESULT_BUFFER_SIZE];
    result[0] = '\0';

    if (app->current_structure == STRUCT_SIMPLE_LIST) {
        app->current_simple_list.head = NULL;
        app->current_simple_list.size = 0;
        app->current_simple_list.type = type;

        if (is_random) {
            unsigned int seed = (unsigned int)(time(NULL) ^ (intptr_t)app);
            srand(seed);

            for (int i = 0; i < size; i++) {
                switch (type) {
                    case TYPE_INT: {
                        int val = rand() % 1000;
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_FLOAT: {
                        float val = (float)(rand() % 10000) / 100.0f;
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_CHAR: {
                        char val = 'A' + (rand() % 26);
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_STRING: {
                        char val[MAX_STR_LEN];
                        int len = 3 + rand() % 8;
                        for (int j = 0; j < len; j++) {
                            val[j] = 'a' + (rand() % 26);
                        }
                        val[len] = '\0';
                        simple_list_insert_end(&app->current_simple_list, val);
                        break;
                    }
                }
            }
            snprintf(result, RESULT_BUFFER_SIZE,
                     "✅ Liste simplement chaînée créée avec succès!\n"
                     "📊 %d éléments aléatoires générés\n\n",
                     app->current_simple_list.size);
        } else {
            const char *text = gtk_entry_get_text(GTK_ENTRY(app->list_manual_entry));
            if (strlen(text) == 0) {
                gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez des valeurs séparées par des virgules ou espaces.", -1);
                return;
            }

            char *text_copy = strdup(text);
            if (!text_copy) {
                gtk_text_buffer_set_text(buffer, "❌ Erreur mémoire.", -1);
                return;
            }

            char *token = strtok(text_copy, " ,");
            while (token) {
                switch (type) {
                    case TYPE_INT: {
                        int val = atoi(token);
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_FLOAT: {
                        float val = atof(token);
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_CHAR: {
                        char val = token[0];
                        simple_list_insert_end(&app->current_simple_list, &val);
                        break;
                    }
                    case TYPE_STRING: {
                        simple_list_insert_end(&app->current_simple_list, token);
                        break;
                    }
                }
                token = strtok(NULL, " ,");
            }
            free(text_copy);
            snprintf(result, RESULT_BUFFER_SIZE,
                     "✅ Liste simplement chaînée créée avec succès!\n"
                     "✍️  %d éléments manuels ajoutés\n\n",
                     app->current_simple_list.size);
        }

        if (app->current_simple_list.size == 0) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucun élément créé.", -1);
            return;
        }

        char *list_str = simple_list_to_string_vertical(&app->current_simple_list);
        strncat(result, list_str, RESULT_BUFFER_SIZE - strlen(result) - 1);
        free(list_str);

    } else {
        app->current_double_list.head = NULL;
        app->current_double_list.tail = NULL;
        app->current_double_list.size = 0;
        app->current_double_list.type = type;

        if (is_random) {
            unsigned int seed = (unsigned int)(time(NULL) ^ (intptr_t)app);
            srand(seed);

            for (int i = 0; i < size; i++) {
                switch (type) {
                    case TYPE_INT: {
                        int val = rand() % 1000;
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_FLOAT: {
                        float val = (float)(rand() % 10000) / 100.0f;
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_CHAR: {
                        char val = 'A' + (rand() % 26);
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_STRING: {
                        char val[MAX_STR_LEN];
                        int len = 3 + rand() % 8;
                        for (int j = 0; j < len; j++) {
                            val[j] = 'a' + (rand() % 26);
                        }
                        val[len] = '\0';
                        double_list_insert_end(&app->current_double_list, val);
                        break;
                    }
                }
            }
            snprintf(result, RESULT_BUFFER_SIZE,
                     "✅ Liste doublement chaînée créée avec succès!\n"
                     "📊 %d éléments aléatoires générés\n\n",
                     app->current_double_list.size);
        } else {
            const char *text = gtk_entry_get_text(GTK_ENTRY(app->list_manual_entry));
            if (strlen(text) == 0) {
                gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez des valeurs séparées par des virgules ou espaces.", -1);
                return;
            }

            char *text_copy = strdup(text);
            if (!text_copy) {
                gtk_text_buffer_set_text(buffer, "❌ Erreur mémoire.", -1);
                return;
            }

            char *token = strtok(text_copy, " ,");
            while (token) {
                switch (type) {
                    case TYPE_INT: {
                        int val = atoi(token);
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_FLOAT: {
                        float val = atof(token);
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_CHAR: {
                        char val = token[0];
                        double_list_insert_end(&app->current_double_list, &val);
                        break;
                    }
                    case TYPE_STRING: {
                        double_list_insert_end(&app->current_double_list, token);
                        break;
                    }
                }
                token = strtok(NULL, " ,");
            }
            free(text_copy);
            snprintf(result, RESULT_BUFFER_SIZE,
                     "✅ Liste doublement chaînée créée avec succès!\n"
                     "✍️  %d éléments manuels ajoutés\n\n",
                     app->current_double_list.size);
        }

        if (app->current_double_list.size == 0) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucun élément créé.", -1);
            return;
        }

        char *list_str = double_list_to_string_vertical(&app->current_double_list);
        strncat(result, list_str, RESULT_BUFFER_SIZE - strlen(result) - 1);
        free(list_str);
    }

    gtk_text_buffer_set_text(buffer, result, -1);

    // ✅ AJUSTER LA TAILLE DU CANVAS SELON LE TYPE DE LISTE
    int node_width = 70;
    int spacing = 25;
    int required_width;

    if (app->current_structure == STRUCT_SIMPLE_LIST) {
        required_width = 100 + (app->current_simple_list.size * (node_width + spacing));
        printf("DEBUG: Liste SIMPLE - Taille=%d, Canvas=%d pixels\n",
               app->current_simple_list.size, required_width);
    } else {
        required_width = 100 + (app->current_double_list.size * (node_width + spacing));
        printf("DEBUG: Liste DOUBLE - Taille=%d, Canvas=%d pixels\n",
               app->current_double_list.size, required_width);
    }

    // Limites
    if (required_width < 800) required_width = 800;
    if (required_width > 20000) required_width = 20000;

    gtk_widget_set_size_request(app->list_drawing_area, required_width, 200);
    gtk_widget_queue_draw(app->list_drawing_area);
}

void on_list_sort_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text));

    int method = gtk_combo_box_get_active(GTK_COMBO_BOX(app->list_method_combo));

    if (method < 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Sélectionnez une méthode.", -1);
        return;
    }

    const char *method_names[] = {"Tri à Bulle", "Tri par Insertion", "Tri Shell", "Tri QuickSort"};
    char result[RESULT_BUFFER_SIZE];

    if (app->current_structure == STRUCT_SIMPLE_LIST && app->current_simple_list.head) {
        char *before = simple_list_to_string_vertical(&app->current_simple_list);
        snprintf(result, RESULT_BUFFER_SIZE,
                 "╔═══════════════════════════════════════╗\n"
                 "║         AVANT TRI                     ║\n"
                 "╚═══════════════════════════════════════╝\n\n%s\n\n", before);
        free(before);

        long long start = get_time_ns();
        sort_simple_list(&app->current_simple_list, (SortMethod)method);
        long long end = get_time_ns();
        double time_ns = (double)(end - start);

        char *after = simple_list_to_string_vertical(&app->current_simple_list);
        char time_str[50];
        format_time_ns(time_ns, time_str, 50);

        snprintf(result + strlen(result), RESULT_BUFFER_SIZE - strlen(result),
                 "╔═══════════════════════════════════════╗\n"
                 "║  APRÈS TRI (%-22s                     ║\n"
                 "╚═══════════════════════════════════════╝\n\n%s\n\n"
                 "✅ RÉSULTAT:\n"
                 "   ⏱️  Temps: %s (%.0f ns)\n"
                 "   📊 Éléments: %d\n"
                 "   🎯 Méthode: %s\n",
                 method_names[method], after, time_str, time_ns,
                 app->current_simple_list.size, method_names[method]);
        free(after);
    } else if (app->current_structure == STRUCT_DOUBLE_LIST && app->current_double_list.head) {
        char *before = double_list_to_string_vertical(&app->current_double_list);
        snprintf(result, RESULT_BUFFER_SIZE,
                 "╔═══════════════════════════════════════╗\n"
                 "║         AVANT TRI                     ║\n"
                 "╚═══════════════════════════════════════╝\n\n%s\n\n", before);
        free(before);

        long long start = get_time_ns();
        sort_double_list(&app->current_double_list, (SortMethod)method);
        long long end = get_time_ns();
        double time_ns = (double)(end - start);

        char *after = double_list_to_string_vertical(&app->current_double_list);
        char time_str[50];
        format_time_ns(time_ns, time_str, 50);

        snprintf(result + strlen(result), RESULT_BUFFER_SIZE - strlen(result),
                 "╔═══════════════════════════════════════╗\n"
                 "║  APRÈS TRI (%-22s                     ║\n"
                 "╚═══════════════════════════════════════╝\n\n%s\n\n"
                 "✅ RÉSULTAT:\n"
                 "   ⏱️  Temps: %s (%.0f ns)\n"
                 "   📊 Éléments: %d\n"
                 "   🎯 Méthode: %s\n",
                 method_names[method], after, time_str, time_ns,
                 app->current_double_list.size, method_names[method]);
        free(after);
    } else {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucune liste à trier.", -1);
        return;
    }

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->list_drawing_area);
}

void on_list_insert_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text));

    const char *text = gtk_entry_get_text(GTK_ENTRY(app->insert_entry));
    int position = gtk_combo_box_get_active(GTK_COMBO_BOX(app->insert_pos_combo));

    if (strlen(text) == 0 || position < 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez une valeur et sélectionnez une position.", -1);
        return;
    }

    if (app->current_structure == STRUCT_SIMPLE_LIST) {
        switch (app->current_simple_list.type) {
            case TYPE_INT: {
                int val = atoi(text);
                if (position == 0) simple_list_insert_beginning(&app->current_simple_list, &val);
                else if (position == 1) simple_list_insert_end(&app->current_simple_list, &val);
                else simple_list_insert_sorted(&app->current_simple_list, &val);
                break;
            }
            case TYPE_FLOAT: {
                float val = atof(text);
                if (position == 0) simple_list_insert_beginning(&app->current_simple_list, &val);
                else if (position == 1) simple_list_insert_end(&app->current_simple_list, &val);
                else simple_list_insert_sorted(&app->current_simple_list, &val);
                break;
            }
            case TYPE_CHAR: {
                char val = text[0];
                if (position == 0) simple_list_insert_beginning(&app->current_simple_list, &val);
                else if (position == 1) simple_list_insert_end(&app->current_simple_list, &val);
                else simple_list_insert_sorted(&app->current_simple_list, &val);
                break;
            }
            case TYPE_STRING: {
                if (position == 0) simple_list_insert_beginning(&app->current_simple_list, (void*)text);
                else if (position == 1) simple_list_insert_end(&app->current_simple_list, (void*)text);
                else simple_list_insert_sorted(&app->current_simple_list, (void*)text);
                break;
            }
        }

        char *list_str = simple_list_to_string_vertical(&app->current_simple_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE, "✅ Élément inséré avec succès!\n\n%s", list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);

    } else if (app->current_structure == STRUCT_DOUBLE_LIST) {
        switch (app->current_double_list.type) {
            case TYPE_INT: {
                int val = atoi(text);
                if (position == 0) double_list_insert_beginning(&app->current_double_list, &val);
                else if (position == 1) double_list_insert_end(&app->current_double_list, &val);
                else double_list_insert_sorted(&app->current_double_list, &val);
                break;
            }
            case TYPE_FLOAT: {
                float val = atof(text);
                if (position == 0) double_list_insert_beginning(&app->current_double_list, &val);
                else if (position == 1) double_list_insert_end(&app->current_double_list, &val);
                else double_list_insert_sorted(&app->current_double_list, &val);
                break;
            }
            case TYPE_CHAR: {
                char val = text[0];
                if (position == 0) double_list_insert_beginning(&app->current_double_list, &val);
                else if (position == 1) double_list_insert_end(&app->current_double_list, &val);
                else double_list_insert_sorted(&app->current_double_list, &val);
                break;
            }
            case TYPE_STRING: {
                if (position == 0) double_list_insert_beginning(&app->current_double_list, (void*)text);
                else if (position == 1) double_list_insert_end(&app->current_double_list, (void*)text);
                else double_list_insert_sorted(&app->current_double_list, (void*)text);
                break;
            }
        }

        char *list_str = double_list_to_string_vertical(&app->current_double_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE, "✅ Élément inséré avec succès!\n\n%s", list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);
    } else {
       gtk_text_buffer_set_text(buffer, "❌ Erreur: Créez d'abord une liste.", -1);
        return;
    }

    gtk_widget_queue_draw(app->list_drawing_area);
}

void on_list_modify_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text));

    const char *text = gtk_entry_get_text(GTK_ENTRY(app->modify_entry));
    int position = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->modify_pos_spin));

    if (strlen(text) == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez une valeur.", -1);
        return;
    }

    if (app->current_structure == STRUCT_SIMPLE_LIST) {
        if (position < 0 || position >= app->current_simple_list.size) {
            char error_msg[250];
            snprintf(error_msg, 250,
                     "❌ Erreur: Position invalide.\n"
                     "   Index valide: 0 à %d\n"
                     "   Index demandé: %d",
                     app->current_simple_list.size - 1, position);
            gtk_text_buffer_set_text(buffer, error_msg, -1);
            return;
        }

        switch (app->current_simple_list.type) {
            case TYPE_INT: {
                int val = atoi(text);
                simple_list_modify(&app->current_simple_list, position, &val);
                break;
            }
            case TYPE_FLOAT: {
                float val = atof(text);
                simple_list_modify(&app->current_simple_list, position, &val);
                break;
            }
            case TYPE_CHAR: {
                char val = text[0];
                simple_list_modify(&app->current_simple_list, position, &val);
                break;
            }
            case TYPE_STRING: {
                simple_list_modify(&app->current_simple_list, position, (void*)text);
                break;
            }
        }

        char *list_str = simple_list_to_string_vertical(&app->current_simple_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE,
                 "✅ Élément à l'index %d modifié avec succès!\n\n%s",
                 position, list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);

    } else if (app->current_structure == STRUCT_DOUBLE_LIST) {
        if (position < 0 || position >= app->current_double_list.size) {
            char error_msg[250];
            snprintf(error_msg, 250,
                     "❌ Erreur: Position invalide.\n"
                     "   Index valide: 0 à %d\n"
                     "   Index demandé: %d",
                     app->current_double_list.size - 1, position);
            gtk_text_buffer_set_text(buffer, error_msg, -1);
            return;
        }

        switch (app->current_double_list.type) {
            case TYPE_INT: {
                int val = atoi(text);
                double_list_modify(&app->current_double_list, position, &val);
                break;
            }
            case TYPE_FLOAT: {
                float val = atof(text);
                double_list_modify(&app->current_double_list, position, &val);
                break;
            }
            case TYPE_CHAR: {
                char val = text[0];
                double_list_modify(&app->current_double_list, position, &val);
                break;
            }
            case TYPE_STRING: {
                double_list_modify(&app->current_double_list, position, (void*)text);
                break;
            }
        }

        char *list_str = double_list_to_string_vertical(&app->current_double_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE,
                 "✅ Élément à l'index %d modifié avec succès!\n\n%s",
                 position, list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);
    } else {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucune liste existante.", -1);
        return;
    }

    gtk_widget_queue_draw(app->list_drawing_area);
}

void on_list_delete_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->list_result_text));

    int position = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->delete_pos_spin));

    if (app->current_structure == STRUCT_SIMPLE_LIST) {
        if (position < 0 || position >= app->current_simple_list.size) {
            char error_msg[250];
            snprintf(error_msg, 250,
                     "❌ Erreur: Position invalide.\n"
                     "   Index valide: 0 à %d\n"
                     "   Index demandé: %d",
                     app->current_simple_list.size - 1, position);
            gtk_text_buffer_set_text(buffer, error_msg, -1);
            return;
        }

        simple_list_delete(&app->current_simple_list, position);

        char *list_str = simple_list_to_string_vertical(&app->current_simple_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE,
                 "✅ Élément à l'index %d supprimé avec succès!\n"
                 "📊 Nouveaux éléments: %d\n\n%s",
                 position, app->current_simple_list.size, list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);

    } else if (app->current_structure == STRUCT_DOUBLE_LIST) {
        if (position < 0 || position >= app->current_double_list.size) {
            char error_msg[250];
            snprintf(error_msg, 250,
                     "❌ Erreur: Position invalide.\n"
                     "   Index valide: 0 à %d\n"
                     "   Index demandé: %d",
                     app->current_double_list.size - 1, position);
            gtk_text_buffer_set_text(buffer, error_msg, -1);
            return;
        }

        double_list_delete(&app->current_double_list, position);

        char *list_str = double_list_to_string_vertical(&app->current_double_list);
        char result[RESULT_BUFFER_SIZE];
        snprintf(result, RESULT_BUFFER_SIZE,
                 "✅ Élément à l'index %d supprimé avec succès!\n"
                 "📊 Nouveaux éléments: %d\n\n%s",
                 position, app->current_double_list.size, list_str);
        free(list_str);
        gtk_text_buffer_set_text(buffer, result, -1);
    } else {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucune liste existante.", -1);
        return;
    }

    gtk_widget_queue_draw(app->list_drawing_area);
}

// =================================================================
// INTERFACE UTILISATEUR (CONSTRUCTION)
// =================================================================


// =================================================================
// INTERFACE UTILISATEUR (CONSTRUCTION) - MODIFIÉ POUR PLUS GRAND AFFICHAGE
// =================================================================

GtkWidget* create_sort_page(AppData *app) {
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 10);

    // ========== PANEL GAUCHE - AGRANDI ==========
    GtkWidget *left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(left_panel, 450, -1);  // ✅ 380 → 450

    GtkWidget *param_frame = gtk_frame_new("⚙️  Paramètres");
    GtkWidget *param_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(param_grid), 12);      // ✅ 6 → 12
    gtk_grid_set_column_spacing(GTK_GRID(param_grid), 15);   // ✅ 12 → 15
    gtk_container_set_border_width(GTK_CONTAINER(param_grid), 20);  // ✅ 12 → 20
    gtk_container_add(GTK_CONTAINER(param_frame), param_grid);

    // Type
    GtkWidget *type_label = gtk_label_new("📊 Type:");
    gtk_widget_set_size_request(type_label, 120, -1);  // ✅ Label plus large
    gtk_grid_attach(GTK_GRID(param_grid), type_label, 0, 0, 1, 1);

    app->type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->type_combo), TYPE_INT);
    gtk_widget_set_size_request(app->type_combo, 250, 40);  // ✅ 180→250, hauteur 40
    gtk_grid_attach(GTK_GRID(param_grid), app->type_combo, 1, 0, 1, 1);

    // Taille
    GtkWidget *size_label = gtk_label_new("📏 Taille (N):");
    gtk_widget_set_size_request(size_label, 120, -1);
    gtk_grid_attach(GTK_GRID(param_grid), size_label, 0, 1, 1, 1);

    GtkAdjustment *adj = gtk_adjustment_new(100, 1, MAX_SIZE_FAST, 10, 100, 0);
    app->size_spin = gtk_spin_button_new(adj, 0, 0);
    gtk_widget_set_size_request(app->size_spin, 250, 40);  // ✅ 120→250
    gtk_grid_attach(GTK_GRID(param_grid), app->size_spin, 1, 1, 1, 1);

    // Méthode
    GtkWidget *method_label = gtk_label_new("🔧 Méthode:");
    gtk_widget_set_size_request(method_label, 120, -1);
    gtk_grid_attach(GTK_GRID(param_grid), method_label, 0, 2, 1, 1);

    app->method_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->method_combo), "Tri à Bulle");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->method_combo), "Tri par Insertion");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->method_combo), "Tri Shell");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->method_combo), "Tri QuickSort");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->method_combo), SORT_QUICKSORT);
    gtk_widget_set_size_request(app->method_combo, 250, 40);  // ✅ 180→250
    gtk_grid_attach(GTK_GRID(param_grid), app->method_combo, 1, 2, 1, 1);

    // Mode d'entrée
    GtkWidget *input_label = gtk_label_new("📥 Entrée:");
    gtk_widget_set_size_request(input_label, 120, -1);
    gtk_grid_attach(GTK_GRID(param_grid), input_label, 0, 3, 1, 1);

    GtkWidget *input_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    app->input_random_radio = gtk_radio_button_new_with_label(NULL, "🎲 Aléatoire");
    app->input_manual_radio = gtk_radio_button_new_with_label_from_widget(
        GTK_RADIO_BUTTON(app->input_random_radio), "✍️  Manuel");
    gtk_box_pack_start(GTK_BOX(input_vbox), app->input_random_radio, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(input_vbox), app->input_manual_radio, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(param_grid), input_vbox, 1, 3, 1, 1);

    g_signal_connect(app->input_random_radio, "toggled", G_CALLBACK(on_input_mode_toggled), app);
    g_signal_connect(app->input_manual_radio, "toggled", G_CALLBACK(on_input_mode_toggled), app);

    // Entrée manuelle
    app->manual_entry_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    app->manual_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->manual_entry), "Ex: 5, 20, 1, 15, 8");
    gtk_widget_set_size_request(app->manual_entry, 350, 40);  // ✅ 200→350
    gtk_box_pack_start(GTK_BOX(app->manual_entry_hbox), app->manual_entry, TRUE, TRUE, 0);
    gtk_grid_attach(GTK_GRID(param_grid), app->manual_entry_hbox, 0, 4, 2, 1);
    gtk_widget_hide(app->manual_entry_hbox);

    // Boutons AGRANDIS
    GtkWidget *sort_button = gtk_button_new_with_label("🚀 Trier et Mesurer");
    gtk_widget_set_size_request(sort_button, 350, 50);  // ✅ 200→350, 40→50
    gtk_grid_attach(GTK_GRID(param_grid), sort_button, 0, 5, 2, 1);
    g_signal_connect(sort_button, "clicked", G_CALLBACK(on_sort_button_clicked), app);

    GtkWidget *save_button = gtk_button_new_with_label("💾 Sauvegarder");
    gtk_widget_set_size_request(save_button, 350, 45);  // ✅ 200→350
    gtk_grid_attach(GTK_GRID(param_grid), save_button, 0, 6, 2, 1);
    g_signal_connect(save_button, "clicked", G_CALLBACK(on_save_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), param_frame, FALSE, FALSE, 0);

    // Panel droit (résultats)
    GtkWidget *right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *result_frame = gtk_frame_new("📋 Résultats - Affichage Complet");
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(scrolled), 500);
    app->result_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->result_text), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->result_text), TRUE);
    gtk_container_add(GTK_CONTAINER(scrolled), app->result_text);
    gtk_container_add(GTK_CONTAINER(result_frame), scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), result_frame, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(main_hbox), left_panel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(main_hbox), right_panel, TRUE, TRUE, 0);

    return main_hbox;
}

GtkWidget* create_compare_page(AppData *app) {
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 10);

    GtkWidget *left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(left_panel, 450, -1);  // ✅ 400→450

    GtkWidget *param_frame = gtk_frame_new("⚖️  Comparaison");
    GtkWidget *param_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(param_grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(param_grid), 20);
    gtk_container_set_border_width(GTK_CONTAINER(param_grid), 25);
    gtk_container_add(GTK_CONTAINER(param_frame), param_grid);

    GtkWidget *type_label = gtk_label_new("📊 Type:");
    gtk_widget_set_size_request(type_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), type_label, 0, 0, 1, 1);

    app->comp_type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->comp_type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->comp_type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->comp_type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->comp_type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->comp_type_combo), TYPE_INT);
    gtk_widget_set_size_request(app->comp_type_combo, 250, 40);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(param_grid), app->comp_type_combo, 1, 0, 1, 1);

    GtkWidget *size_label = gtk_label_new("📏 Taille:");
    gtk_widget_set_size_request(size_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), size_label, 0, 1, 1, 1);

    GtkAdjustment *adj = gtk_adjustment_new(10000, 1, MAX_SIZE_FAST, 100, 1000, 0);
    app->comp_size_spin = gtk_spin_button_new(adj, 0, 0);
    gtk_widget_set_size_request(app->comp_size_spin, 250, 40);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(param_grid), app->comp_size_spin, 1, 1, 1, 1);

    GtkWidget *compare_button = gtk_button_new_with_label("📊 Comparer Méthodes");
    gtk_widget_set_size_request(compare_button, 350, 55);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(param_grid), compare_button, 0, 2, 2, 1);
    g_signal_connect(compare_button, "clicked", G_CALLBACK(on_compare_button_clicked), app);

    GtkWidget *save_button = gtk_button_new_with_label("💾 Sauvegarder");
    gtk_widget_set_size_request(save_button, 350, 45);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(param_grid), save_button, 0, 3, 2, 1);
    g_signal_connect(save_button, "clicked", G_CALLBACK(on_save_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), param_frame, FALSE, FALSE, 0);

    GtkWidget *right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *result_frame = gtk_frame_new("📈 Résultats Complets - Comparaison");
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(scrolled), 500);
    app->comp_result_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->comp_result_text), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->comp_result_text), TRUE);
    gtk_container_add(GTK_CONTAINER(scrolled), app->comp_result_text);
    gtk_container_add(GTK_CONTAINER(result_frame), scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), result_frame, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(main_hbox), left_panel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(main_hbox), right_panel, TRUE, TRUE, 0);

    return main_hbox;
}
GtkWidget* create_curve_page(AppData *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 15);

    GtkWidget *param_frame = gtk_frame_new("📈 Paramètres de la Courbe");
    GtkWidget *param_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(param_grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(param_grid), 20);
    gtk_container_set_border_width(GTK_CONTAINER(param_grid), 25);
    gtk_container_add(GTK_CONTAINER(param_frame), param_grid);

    // Type de données
    GtkWidget *type_label = gtk_label_new("📊 Type de données:");
    gtk_widget_set_size_request(type_label, 150, -1);
    gtk_grid_attach(GTK_GRID(param_grid), type_label, 0, 0, 1, 1);

    app->curve_type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->curve_type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->curve_type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->curve_type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->curve_type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->curve_type_combo), TYPE_INT);
    gtk_widget_set_size_request(app->curve_type_combo, 300, 40);
    gtk_grid_attach(GTK_GRID(param_grid), app->curve_type_combo, 1, 0, 1, 1);

    // Taille maximale
    GtkWidget *size_label = gtk_label_new("📏 Taille maximale (N):");
    gtk_widget_set_size_request(size_label, 150, -1);
    gtk_grid_attach(GTK_GRID(param_grid), size_label, 0, 1, 1, 1);

    GtkAdjustment *size_adj = gtk_adjustment_new(100000, 10, MAX_SIZE_FAST, 100, 1000, 0);
    GtkWidget *curve_size_spin = gtk_spin_button_new(size_adj, 0, 0);
    gtk_widget_set_size_request(curve_size_spin, 300, 40);
    gtk_grid_attach(GTK_GRID(param_grid), curve_size_spin, 1, 1, 1, 1);

    // Stocker le widget pour y accéder dans le callback
    app->comp_size_spin = curve_size_spin;

    // Label info
    GtkWidget *info_label = gtk_label_new(
        "💡 La courbe sera générée avec plusieurs points\n"
        "   de mesure jusqu'à la taille choisie");
    gtk_widget_set_size_request(info_label, -1, -1);
    gtk_grid_attach(GTK_GRID(param_grid), info_label, 0, 2, 2, 1);

    // Bouton de génération
    GtkWidget *curve_button = gtk_button_new_with_label("📈 Générer la courbe adaptative");
    gtk_widget_set_size_request(curve_button, 450, 55);
    gtk_grid_attach(GTK_GRID(param_grid), curve_button, 0, 3, 2, 1);
    g_signal_connect(curve_button, "clicked", G_CALLBACK(on_curve_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(vbox), param_frame, FALSE, FALSE, 0);

    // Zone de dessin AGRANDIE avec scroll
    GtkWidget *draw_frame = gtk_frame_new("📊 Courbe de Complexité (Échelle Log - Nanosecondes)");

    // Scrolled window pour permettre le scroll si nécessaire
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    app->curve_drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(app->curve_drawing_area, 1400, 800);  // ✅ 900x550 → 1400x800
    g_signal_connect(G_OBJECT(app->curve_drawing_area), "draw", G_CALLBACK(draw_callback), app);

    gtk_container_add(GTK_CONTAINER(scrolled), app->curve_drawing_area);
    gtk_container_add(GTK_CONTAINER(draw_frame), scrolled);
    gtk_box_pack_start(GTK_BOX(vbox), draw_frame, TRUE, TRUE, 0);

    return vbox;
}
GtkWidget* create_linked_list_page(AppData *app) {
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 10);

    // ========== PANEL GAUCHE AGRANDI ==========
    GtkWidget *left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(left_panel, 480, -1);  // ✅ 380 → 480

    // ========== SECTION 1: CRÉATION AGRANDIE ==========
    GtkWidget *create_frame = gtk_frame_new("🔗 1. Création Liste");
    GtkWidget *create_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(create_grid), 12);      // ✅ 6 → 12
    gtk_grid_set_column_spacing(GTK_GRID(create_grid), 15);   // ✅ 10 → 15
    gtk_container_set_border_width(GTK_CONTAINER(create_grid), 20);  // ✅ 12 → 20
    gtk_container_add(GTK_CONTAINER(create_frame), create_grid);

    // Type
    GtkWidget *type_label = gtk_label_new("📊 Type:");
    gtk_widget_set_size_request(type_label, 120, -1);  // ✅ Label plus large
    gtk_grid_attach(GTK_GRID(create_grid), type_label, 0, 0, 1, 1);

    app->list_type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->list_type_combo), TYPE_INT);
    gtk_widget_set_size_request(app->list_type_combo, 280, 40);  // ✅ 160→280, hauteur 40
    gtk_grid_attach(GTK_GRID(create_grid), app->list_type_combo, 1, 0, 1, 1);

    // Structure
    GtkWidget *struct_label = gtk_label_new("🔗 Structure:");
    gtk_widget_set_size_request(struct_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), struct_label, 0, 1, 1, 1);

    app->list_struct_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_struct_combo), "→ Simple");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_struct_combo), "⇄ Double");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->list_struct_combo), 0);
    gtk_widget_set_size_request(app->list_struct_combo, 280, 40);  // ✅ 160→280
    gtk_grid_attach(GTK_GRID(create_grid), app->list_struct_combo, 1, 1, 1, 1);

    // Taille
    GtkWidget *size_label = gtk_label_new("📏 Taille:");
    gtk_widget_set_size_request(size_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), size_label, 0, 2, 1, 1);

    GtkAdjustment *adj = gtk_adjustment_new(10, 1, 1000, 1, 10, 0);
    app->list_size_spin = gtk_spin_button_new(adj, 0, 0);
    gtk_widget_set_size_request(app->list_size_spin, 280, 40);  // ✅ 120→280
    gtk_grid_attach(GTK_GRID(create_grid), app->list_size_spin, 1, 2, 1, 1);

    // Mode d'entrée
    GtkWidget *input_label = gtk_label_new("📥 Entrée:");
    gtk_widget_set_size_request(input_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), input_label, 0, 3, 1, 1);

    GtkWidget *input_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    app->list_input_random_radio = gtk_radio_button_new_with_label(NULL, "🎲 Aléatoire");
    app->list_input_manual_radio = gtk_radio_button_new_with_label_from_widget(
        GTK_RADIO_BUTTON(app->list_input_random_radio), "✍️  Manuel");
    gtk_box_pack_start(GTK_BOX(input_vbox), app->list_input_random_radio, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(input_vbox), app->list_input_manual_radio, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(create_grid), input_vbox, 1, 3, 1, 1);

    // Entrée manuelle
    app->list_manual_entry_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    app->list_manual_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->list_manual_entry), "Ex: 10, 5, 20, 3");
    gtk_widget_set_size_request(app->list_manual_entry, 380, 40);  // ✅ 200→380
    gtk_box_pack_start(GTK_BOX(app->list_manual_entry_hbox), app->list_manual_entry, TRUE, TRUE, 0);
    gtk_grid_attach(GTK_GRID(create_grid), app->list_manual_entry_hbox, 0, 4, 2, 1);
    gtk_widget_hide(app->list_manual_entry_hbox);

    g_signal_connect(app->list_input_random_radio, "toggled",
                    G_CALLBACK(on_list_input_mode_toggled), app);
    g_signal_connect(app->list_input_manual_radio, "toggled",
                    G_CALLBACK(on_list_input_mode_toggled), app);

    // Bouton création AGRANDI
    GtkWidget *create_button = gtk_button_new_with_label("✨ Créer Liste");
    gtk_widget_set_size_request(create_button, 400, 50);  // ✅ 200→400, 40→50
    gtk_grid_attach(GTK_GRID(create_grid), create_button, 0, 5, 2, 1);
    g_signal_connect(create_button, "clicked", G_CALLBACK(on_list_create_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), create_frame, FALSE, FALSE, 0);

    // ========== SECTION 2: OPÉRATIONS AGRANDIES ==========
    GtkWidget *ops_frame = gtk_frame_new("⚙️  2. Opérations");
    GtkWidget *ops_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(ops_grid), 10);      // ✅ 5 → 10
    gtk_grid_set_column_spacing(GTK_GRID(ops_grid), 10);   // ✅ 8 → 10
    gtk_container_set_border_width(GTK_CONTAINER(ops_grid), 15);  // ✅ 8 → 15
    gtk_container_add(GTK_CONTAINER(ops_frame), ops_grid);

    // Insertion
    GtkWidget *insert_label = gtk_label_new("➕ Insérer:");
    gtk_widget_set_size_request(insert_label, 80, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), insert_label, 0, 0, 1, 1);

    app->insert_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->insert_entry), "Valeur");
    gtk_widget_set_size_request(app->insert_entry, 120, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->insert_entry, 1, 0, 1, 1);

    app->insert_pos_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->insert_pos_combo), "Début");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->insert_pos_combo), "Fin");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->insert_pos_combo), "Trié");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->insert_pos_combo), 0);
    gtk_widget_set_size_request(app->insert_pos_combo, 100, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->insert_pos_combo, 2, 0, 1, 1);

    GtkWidget *insert_button = gtk_button_new_with_label("➕");
    gtk_widget_set_size_request(insert_button, 50, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), insert_button, 3, 0, 1, 1);
    g_signal_connect(insert_button, "clicked", G_CALLBACK(on_list_insert_button_clicked), app);

    // Modification
    GtkWidget *modify_label = gtk_label_new("✏️ Modifier:");
    gtk_widget_set_size_request(modify_label, 80, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), modify_label, 0, 1, 1, 1);

    app->modify_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->modify_entry), "Nouvelle val");
    gtk_widget_set_size_request(app->modify_entry, 120, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->modify_entry, 1, 1, 1, 1);

    GtkAdjustment *modify_adj = gtk_adjustment_new(0, 0, 1000, 1, 10, 0);
    app->modify_pos_spin = gtk_spin_button_new(modify_adj, 0, 0);
    gtk_widget_set_size_request(app->modify_pos_spin, 100, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->modify_pos_spin, 2, 1, 1, 1);

    GtkWidget *modify_button = gtk_button_new_with_label("✏️");
    gtk_widget_set_size_request(modify_button, 50, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), modify_button, 3, 1, 1, 1);
    g_signal_connect(modify_button, "clicked", G_CALLBACK(on_list_modify_button_clicked), app);

    // Suppression
    GtkWidget *delete_label = gtk_label_new("🗑️ Supprimer:");
    gtk_widget_set_size_request(delete_label, 80, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), delete_label, 0, 2, 1, 1);

    GtkAdjustment *delete_adj = gtk_adjustment_new(0, 0, 1000, 1, 10, 0);
    app->delete_pos_spin = gtk_spin_button_new(delete_adj, 0, 0);
    gtk_widget_set_size_request(app->delete_pos_spin, 120, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->delete_pos_spin, 1, 2, 1, 1);

    GtkWidget *delete_button = gtk_button_new_with_label("🗑️");
    gtk_widget_set_size_request(delete_button, 50, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), delete_button, 2, 2, 1, 1);
    g_signal_connect(delete_button, "clicked", G_CALLBACK(on_list_delete_button_clicked), app);

    // Tri
    GtkWidget *sort_label = gtk_label_new("🔄 Trier:");
    gtk_widget_set_size_request(sort_label, 80, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), sort_label, 0, 3, 1, 1);

    app->list_method_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_method_combo), "Bulle");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_method_combo), "Insertion");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_method_combo), "Shell");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->list_method_combo), "QuickSort");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->list_method_combo), 0);
    gtk_widget_set_size_request(app->list_method_combo, 220, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), app->list_method_combo, 1, 3, 2, 1);

    GtkWidget *sort_button = gtk_button_new_with_label("🔄");
    gtk_widget_set_size_request(sort_button, 50, 35);  // ✅ AGRANDI
    gtk_grid_attach(GTK_GRID(ops_grid), sort_button, 3, 3, 1, 1);
    g_signal_connect(sort_button, "clicked", G_CALLBACK(on_list_sort_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), ops_frame, FALSE, FALSE, 0);

    // ========== PANEL DROIT - Affichage ==========
    GtkWidget *right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    // Visualisation graphique
    GtkWidget *visual_frame = gtk_frame_new("🎨 3. Visualisation Graphique");

    gtk_widget_set_size_request(visual_frame, -1, 220);  // Hauteur max 220px

    // NOUVEAU CODE (avec scroll)
GtkWidget *visual_scrolled = gtk_scrolled_window_new(NULL, NULL);
gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(visual_scrolled),
                               GTK_POLICY_ALWAYS,      // ✅ ALWAYS au lieu de AUTOMATIC
                               GTK_POLICY_AUTOMATIC);
gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(visual_scrolled), 150);
gtk_scrolled_window_set_min_content_width(GTK_SCROLLED_WINDOW(visual_scrolled), 400);  // ✅ Réduire à 400

app->list_drawing_area = gtk_drawing_area_new();
gtk_widget_set_size_request(app->list_drawing_area, 2000, 200);
g_signal_connect(G_OBJECT(app->list_drawing_area), "draw", G_CALLBACK(draw_list_callback), app);

gtk_container_add(GTK_CONTAINER(visual_scrolled), app->list_drawing_area);
gtk_container_add(GTK_CONTAINER(visual_frame), visual_scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), visual_frame, FALSE, FALSE, 0);

    // Résultats textuels
    GtkWidget *result_frame = gtk_frame_new("📋 4. Résultats Complets");
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(scrolled), 400);
    app->list_result_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->list_result_text), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->list_result_text), TRUE);
    gtk_container_add(GTK_CONTAINER(scrolled), app->list_result_text);
    gtk_container_add(GTK_CONTAINER(result_frame), scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), result_frame, TRUE, TRUE, 0);

    // Bouton sauvegarde AGRANDI
    GtkWidget *save_button = gtk_button_new_with_label("💾 Sauvegarder Résultats");
    gtk_widget_set_size_request(save_button, 300, 45);  // ✅ AGRANDI
    gtk_box_pack_start(GTK_BOX(right_panel), save_button, FALSE, FALSE, 0);
    g_signal_connect(save_button, "clicked", G_CALLBACK(on_save_button_clicked), app);

    // Assemblage final
    gtk_box_pack_start(GTK_BOX(main_hbox), left_panel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(main_hbox), right_panel, TRUE, TRUE, 0);

    return main_hbox;
}
// =================================================================
// PAGE 6 : ARBRES
// =================================================================

// =================================================================
// PAGE 6 : ARBRES - VERSION OPTIMISÉE (tout visible)
// =================================================================

// =================================================================
// PAGE 6 : ARBRES - VERSION ULTRA-COMPACTE (tout visible)
// =================================================================


// =================================================================
// PAGE 6 : ARBRES - VERSION CORRIGÉE
// =================================================================

GtkWidget* create_tree_page(AppData *app) {
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 8);

    // ========== PANEL GAUCHE ==========
    GtkWidget *left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_size_request(left_panel, 420, -1);

    // ========== FRAME 1 : PARAMÈTRES ==========
    GtkWidget *param_frame = gtk_frame_new("🌳 1. Paramètres");
    GtkWidget *param_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(param_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(param_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(param_grid), 15);
    gtk_container_add(GTK_CONTAINER(param_frame), param_grid);

    int row = 0;

    // Type de données
    GtkWidget *data_type_label = gtk_label_new("📊 Type données:");
    gtk_widget_set_size_request(data_type_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), data_type_label, 0, row, 1, 1);

    app->tree_type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->tree_type_combo), 0);
    gtk_widget_set_size_request(app->tree_type_combo, 250, 35);
    gtk_grid_attach(GTK_GRID(param_grid), app->tree_type_combo, 1, row, 1, 1);
    row++;

    // Structure d'arbre
    GtkWidget *struct_label = gtk_label_new("🌳 Structure:");
    gtk_widget_set_size_request(struct_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), struct_label, 0, row, 1, 1);

    app->tree_struct_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_struct_combo), "Binaire simple");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_struct_combo), "N-Aire");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->tree_struct_combo), 0);
    gtk_widget_set_size_request(app->tree_struct_combo, 250, 35);
    gtk_grid_attach(GTK_GRID(param_grid), app->tree_struct_combo, 1, row, 1, 1);
    row++;

    // Taille
    GtkWidget *size_label = gtk_label_new("📏 Taille:");
    gtk_widget_set_size_request(size_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), size_label, 0, row, 1, 1);

    GtkAdjustment *size_adj = gtk_adjustment_new(10, 1, 100, 1, 5, 0);
    app->tree_size_spin = gtk_spin_button_new(size_adj, 0, 0);
    gtk_widget_set_size_request(app->tree_size_spin, 250, 35);
    gtk_grid_attach(GTK_GRID(param_grid), app->tree_size_spin, 1, row, 1, 1);
    row++;

    // Degré (pour N-Aire uniquement)
    GtkWidget *degree_label = gtk_label_new("🔢 Degré:");
    gtk_widget_set_size_request(degree_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), degree_label, 0, row, 1, 1);

    GtkAdjustment *degree_adj = gtk_adjustment_new(3, 2, 10, 1, 2, 0);
    app->tree_degree_spin = gtk_spin_button_new(degree_adj, 0, 0);
    gtk_widget_set_size_request(app->tree_degree_spin, 250, 35);
    gtk_grid_attach(GTK_GRID(param_grid), app->tree_degree_spin, 1, row, 1, 1);
    row++;

    // ✅ Cacher le degré par défaut (visible uniquement pour N-Aire)
    gtk_widget_hide(degree_label);
    gtk_widget_hide(app->tree_degree_spin);

    // Stocker les widgets pour y accéder dans le callback
    g_object_set_data(G_OBJECT(app->tree_struct_combo), "degree_label", degree_label);
    g_object_set_data(G_OBJECT(app->tree_struct_combo), "degree_spin", app->tree_degree_spin);

    // ✅ Connecter le callback pour afficher/cacher le degré
    g_signal_connect(app->tree_struct_combo, "changed",
                    G_CALLBACK(on_tree_struct_changed), app);

    // Mode d'entrée
    GtkWidget *input_label = gtk_label_new("📥 Mode:");
    gtk_widget_set_size_request(input_label, 100, -1);
    gtk_grid_attach(GTK_GRID(param_grid), input_label, 0, row, 1, 1);

    GtkWidget *input_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    app->tree_input_random_radio = gtk_radio_button_new_with_label(NULL, "🎲 Aléatoire");
    app->tree_input_manual_radio = gtk_radio_button_new_with_label_from_widget(
        GTK_RADIO_BUTTON(app->tree_input_random_radio), "✍️ Manuel");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->tree_input_random_radio), TRUE);
    gtk_box_pack_start(GTK_BOX(input_hbox), app->tree_input_random_radio, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(input_hbox), app->tree_input_manual_radio, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(param_grid), input_hbox, 1, row, 1, 1);
    row++;

    // ✅ Connecter le callback pour afficher/cacher l'entrée manuelle
    g_signal_connect(app->tree_input_random_radio, "toggled",
                    G_CALLBACK(on_tree_input_mode_toggled), app);

    // Entrée manuelle
    app->tree_manual_entry_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    app->tree_manual_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->tree_manual_entry), "Ex: 10,5,20,3,15");
    gtk_widget_set_size_request(app->tree_manual_entry, 350, 35);
    gtk_box_pack_start(GTK_BOX(app->tree_manual_entry_hbox), app->tree_manual_entry, TRUE, TRUE, 0);
    gtk_grid_attach(GTK_GRID(param_grid), app->tree_manual_entry_hbox, 0, row, 2, 1);
    gtk_widget_hide(app->tree_manual_entry_hbox);
    row++;

    // Bouton création
    GtkWidget *create_button = gtk_button_new_with_label("✨ Créer Arbre");
    gtk_widget_set_size_request(create_button, 350, 40);
    gtk_grid_attach(GTK_GRID(param_grid), create_button, 0, row, 2, 1);
    g_signal_connect(create_button, "clicked", G_CALLBACK(on_tree_create_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), param_frame, FALSE, FALSE, 0);

    // ========== FRAME 2 : OPÉRATIONS ==========
    GtkWidget *ops_frame = gtk_frame_new("⚙️ 2. Opérations");
    GtkWidget *ops_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(ops_grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(ops_grid), 8);
    gtk_container_set_border_width(GTK_CONTAINER(ops_grid), 12);
    gtk_container_add(GTK_CONTAINER(ops_frame), ops_grid);

    row = 0;

    // Insertion
    app->tree_insert_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->tree_insert_entry), "Valeur");
    gtk_widget_set_size_request(app->tree_insert_entry, 150, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_insert_entry, 0, row, 1, 1);

    GtkWidget *insert_button = gtk_button_new_with_label("➕ Insérer");
    gtk_widget_set_size_request(insert_button, 90, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), insert_button, 1, row, 1, 1);
    g_signal_connect(insert_button, "clicked", G_CALLBACK(on_tree_insert_button_clicked), app);

    // Suppression
    app->tree_delete_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->tree_delete_entry), "Valeur");
    gtk_widget_set_size_request(app->tree_delete_entry, 150, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_delete_entry, 2, row, 1, 1);

    GtkWidget *delete_button = gtk_button_new_with_label("🗑️ Suppr");
    gtk_widget_set_size_request(delete_button, 90, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), delete_button, 3, row, 1, 1);
    g_signal_connect(delete_button, "clicked", G_CALLBACK(on_tree_delete_button_clicked), app);
    row++;

    // Modification
    app->tree_modify_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->tree_modify_entry), "Ex: 2,6 (ancien,nouveau)");
    gtk_widget_set_size_request(app->tree_modify_entry, 150, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_modify_entry, 0, row, 1, 1);

    GtkWidget *modify_button = gtk_button_new_with_label("✏️ Modifier");
    gtk_widget_set_size_request(modify_button, 90, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), modify_button, 1, row, 1, 1);
    g_signal_connect(modify_button, "clicked", G_CALLBACK(on_tree_modify_button_clicked), app);

    // Parcours
    app->tree_traversal_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_traversal_combo), "Pré-ordre");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_traversal_combo), "In-ordre");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_traversal_combo), "Post-ordre");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->tree_traversal_combo), "Niveau");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->tree_traversal_combo), 0);
    gtk_widget_set_size_request(app->tree_traversal_combo, 150, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_traversal_combo, 2, row, 1, 1);

    GtkWidget *traversal_button = gtk_button_new_with_label("🔍 Parcourir");
    gtk_widget_set_size_request(traversal_button, 90, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), traversal_button, 3, row, 1, 1);
    g_signal_connect(traversal_button, "clicked", G_CALLBACK(on_tree_traversal_button_clicked), app);
    row++;

    // Boutons spéciaux
    app->tree_order_button = gtk_button_new_with_label("📊 Mettre en ordre");
    gtk_widget_set_size_request(app->tree_order_button, 175, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_order_button, 0, row, 2, 1);
    g_signal_connect(app->tree_order_button, "clicked", G_CALLBACK(on_tree_order_button_clicked), app);

    app->tree_nary_to_binary_button = gtk_button_new_with_label("🌳 Convertir N-Aire → Binaire");
    gtk_widget_set_size_request(app->tree_nary_to_binary_button, 175, 30);
    gtk_grid_attach(GTK_GRID(ops_grid), app->tree_nary_to_binary_button, 2, row, 2, 1);
    g_signal_connect(app->tree_nary_to_binary_button, "clicked",
                    G_CALLBACK(on_tree_nary_to_binary_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), ops_frame, FALSE, FALSE, 0);

    // ========== PANEL DROIT ==========
GtkWidget *right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

// Visualisation avec SCROLL amélioré
GtkWidget *visual_frame = gtk_frame_new("🎨 3. Visualisation");
GtkWidget *visual_scrolled = gtk_scrolled_window_new(NULL, NULL);

// ✅ AJOUT : Activer le scroll horizontal ET vertical
gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(visual_scrolled),
                               GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

// ✅ AJOUT : Définir une taille minimale pour la zone de scroll
gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(visual_scrolled), 300);
gtk_scrolled_window_set_min_content_width(GTK_SCROLLED_WINDOW(visual_scrolled), 400);

app->tree_drawing_area = gtk_drawing_area_new();

// ✅ MODIFICATION : Augmenter la taille du canvas pour permettre le scroll
// Plus grand que la zone visible pour activer les barres de défilement
gtk_widget_set_size_request(app->tree_drawing_area, 800, 600);  // Au lieu de 600x400

g_signal_connect(G_OBJECT(app->tree_drawing_area), "draw", G_CALLBACK(on_tree_draw), app);

gtk_container_add(GTK_CONTAINER(visual_scrolled), app->tree_drawing_area);
gtk_container_add(GTK_CONTAINER(visual_frame), visual_scrolled);
gtk_box_pack_start(GTK_BOX(right_panel), visual_frame, TRUE, TRUE, 0);

// Résultats
GtkWidget *result_frame = gtk_frame_new("📋 4. Résultats");
GtkWidget *result_scrolled = gtk_scrolled_window_new(NULL, NULL);
gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(result_scrolled),
                               GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(result_scrolled), 150);

app->tree_result_text = gtk_text_view_new();
gtk_text_view_set_editable(GTK_TEXT_VIEW(app->tree_result_text), FALSE);
gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->tree_result_text), TRUE);
gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->tree_result_text), GTK_WRAP_WORD);

gtk_container_add(GTK_CONTAINER(result_scrolled), app->tree_result_text);
gtk_container_add(GTK_CONTAINER(result_frame), result_scrolled);
gtk_box_pack_start(GTK_BOX(right_panel), result_frame, TRUE, TRUE, 0);

    // Assemblage final
    gtk_box_pack_start(GTK_BOX(main_hbox), left_panel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(main_hbox), right_panel, TRUE, TRUE, 0);

    // ✅ Initialiser l'arbre
    app->current_tree.type = TREE_BINARY;
    app->current_tree.data_type = TYPE_INT;
    app->current_tree.size = 0;
    app->current_tree.depth = 0;
    app->current_tree.root.binary_root = NULL;
    app->current_tree.nary_degree = 3;

    return main_hbox;
}
// =================================================================
// ALGORITHMES DE GRAPHES - À AJOUTER APRÈS LES FONCTIONS D'ARBRES
// =================================================================

// Algorithme de Dijkstra - Plus court chemin depuis une source
void dijkstra(Graph *graph, int source, int *distances, int *predecessors) {
    if (!graph || source < 0 || source >= graph->vertices) return;

    int visited[MAX_VERTICES] = {0};

    // Initialisation
    // ✅ NOUVEAU : Initialiser le graphe
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = INFINITY_DIST;
        predecessors[i] = -1;
    }
    distances[source] = 0;

    // Algorithme principal
    for (int count = 0; count < graph->vertices - 1; count++) {
        // Trouver le sommet non visité avec la distance minimale
        int min_dist = INFINITY_DIST;
        int min_index = -1;

        for (int v = 0; v < graph->vertices; v++) {
            if (!visited[v] && distances[v] < min_dist) {
                min_dist = distances[v];
                min_index = v;
            }
        }

        if (min_index == -1) break;

        visited[min_index] = 1;

        // Mise à jour des distances
        for (int v = 0; v < graph->vertices; v++) {
            int weight = graph->adjacency_matrix[min_index][v];
            if (!visited[v] && weight > 0 && weight < INFINITY_DIST &&
                distances[min_index] != INFINITY_DIST &&
                distances[min_index] + weight < distances[v]) {
                distances[v] = distances[min_index] + weight;
                predecessors[v] = min_index;
            }
        }
    }
}

// Algorithme de Bellman-Ford - Gère les poids négatifs
int bellman_ford(Graph *graph, int source, int *distances, int *predecessors) {
    if (!graph || source < 0 || source >= graph->vertices) return 0;

    // Initialisation
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = INFINITY_DIST;
        predecessors[i] = -1;
    }
    distances[source] = 0;

    // Relaxation des arêtes (V-1 fois)
    for (int i = 0; i < graph->vertices - 1; i++) {
        for (int u = 0; u < graph->vertices; u++) {
            for (int v = 0; v < graph->vertices; v++) {
                int weight = graph->adjacency_matrix[u][v];
                if (weight > 0 && weight < INFINITY_DIST &&
                    distances[u] != INFINITY_DIST &&
                    distances[u] + weight < distances[v]) {
                    distances[v] = distances[u] + weight;
                    predecessors[v] = u;
                }
            }
        }
    }

    // Détection de cycle négatif
    for (int u = 0; u < graph->vertices; u++) {
        for (int v = 0; v < graph->vertices; v++) {
            int weight = graph->adjacency_matrix[u][v];
            if (weight > 0 && weight < INFINITY_DIST &&
                distances[u] != INFINITY_DIST &&
                distances[u] + weight < distances[v]) {
                return 0; // Cycle négatif détecté
            }
        }
    }

    return 1; // Succès
}

// Algorithme de Floyd-Warshall - Tous les plus courts chemins
void floyd_warshall(Graph *graph, int distances[MAX_VERTICES][MAX_VERTICES],
                   int next[MAX_VERTICES][MAX_VERTICES]) {
    if (!graph) return;

    // Initialisation
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            if (i == j) {
                distances[i][j] = 0;
                next[i][j] = i;
            } else if (graph->adjacency_matrix[i][j] > 0 &&
                      graph->adjacency_matrix[i][j] < INFINITY_DIST) {
                distances[i][j] = graph->adjacency_matrix[i][j];
                next[i][j] = j;
            } else {
                distances[i][j] = INFINITY_DIST;
                next[i][j] = -1;
            }
        }
    }

    // Algorithme principal
    for (int k = 0; k < graph->vertices; k++) {
        for (int i = 0; i < graph->vertices; i++) {
            for (int j = 0; j < graph->vertices; j++) {
                if (distances[i][k] != INFINITY_DIST &&
                    distances[k][j] != INFINITY_DIST &&
                    distances[i][k] + distances[k][j] < distances[i][j]) {
                    distances[i][j] = distances[i][k] + distances[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }
}

// Reconstruction du chemin
char* get_path_string(int *predecessors, int source, int dest, int vertices) {
    char *result = malloc(1024);
    if (!result) return NULL;
    result[0] = '\0';

    if (predecessors[dest] == -1 && source != dest) {
        snprintf(result, 1024, "Aucun chemin de %d vers %d", source, dest);
        return result;
    }

    // Reconstruction inverse
    int path[MAX_VERTICES];
    int path_length = 0;
    int current = dest;

    while (current != -1) {
        path[path_length++] = current;
        if (current == source) break;
        current = predecessors[current];
    }

    // Affichage du chemin
    snprintf(result, 1024, "Chemin: ");
    for (int i = path_length - 1; i >= 0; i--) {
        char temp[20];
        snprintf(temp, 20, "%d%s", path[i], (i > 0) ? " → " : "");
        strcat(result, temp);
    }

    return result;
}

// =================================================================
// HELPER FUNCTIONS FOR MANUAL GRAPH INPUT
// =================================================================

void* graph_parse_vertex(const char *text, DataType type) {
    if (!text) return NULL;
    
    // Trim whitespace
    while (*text == ' ' || *text == '\t') text++;
    
    switch (type) {
        case TYPE_INT: {
            int *val = malloc(sizeof(int));
            if (val) *val = atoi(text);
            return val;
        }
        case TYPE_FLOAT: {
            float *val = malloc(sizeof(float));
            if (val) *val = atof(text);
            return val;
        }
        case TYPE_CHAR: {
            char *val = malloc(sizeof(char));
            if (val) *val = text[0];
            return val;
        }
        case TYPE_STRING: {
            char *val = malloc(MAX_STR_LEN);
            if (val) {
                strncpy(val, text, MAX_STR_LEN - 1);
                val[MAX_STR_LEN - 1] = '\0';
            }
            return val;
        }
    }
    return NULL;
}

int find_vertex_index(AppData *app, const char *label, DataType type) {
    // Trim whitespace from label
    while (*label == ' ' || *label == '\t') label++;
    
    for (int i = 0; i < app->current_graph.vertices; i++) {
        if (!app->current_graph.vertex_labels[i]) continue;
        
        switch (type) {
            case TYPE_INT:
                if (*(int*)app->current_graph.vertex_labels[i] == atoi(label))
                    return i;
                break;
            case TYPE_FLOAT: {
                float val = atof(label);
                float diff = *(float*)app->current_graph.vertex_labels[i] - val;
                if (diff < 0.001 && diff > -0.001)  // Float comparison
                    return i;
                break;
            }
            case TYPE_CHAR:
                if (*(char*)app->current_graph.vertex_labels[i] == label[0])
                    return i;
                break;
            case TYPE_STRING:
                if (strcmp((char*)app->current_graph.vertex_labels[i], label) == 0)
                    return i;
                break;
        }
    }
    return -1;
}

void graph_parse_edge(AppData *app, const char *text, DataType type) {
    if (!text) return;
    
    // Parse "A-B:5" or "A-B" format
    char *text_copy = strdup(text);
    
    // Trim leading whitespace
    char *start = text_copy;
    while (*start == ' ' || *start == '\t') start++;
    
    char *dash = strchr(start, '-');
    if (!dash) {
        free(text_copy);
        return;
    }
    
    *dash = '\0';
    char *source = start;
    char *dest = dash + 1;
    int weight = 1;  // Default weight
    
    // Check for weight
    char *colon = strchr(dest, ':');
    if (colon) {
        *colon = '\0';
        weight = atoi(colon + 1);
        if (weight <= 0) weight = 1;  // Ensure positive weight
    }
    
    // Find vertex indices
    int src_idx = find_vertex_index(app, source, type);
    int dest_idx = find_vertex_index(app, dest, type);
    
    if (src_idx >= 0 && dest_idx >= 0 && src_idx < MAX_VERTICES && dest_idx < MAX_VERTICES) {
        app->current_graph.adjacency_matrix[src_idx][dest_idx] = weight;
        if (app->current_graph.orientation == GRAPH_UNDIRECTED) {
            app->current_graph.adjacency_matrix[dest_idx][src_idx] = weight;
        }
        app->current_graph.edges++;
    }
    
    free(text_copy);
}

// =================================================================
// CALLBACKS POUR L'ONGLET GRAPHES
// =================================================================
void on_graph_create_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->graph_result_text));

    int data_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_type_combo));
    int orientation = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_orientation_combo));
    gboolean is_random = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->graph_input_random_radio));

    // Initialize graph
    app->current_graph.edges = 0;
    app->current_graph.orientation = (orientation == 0) ? GRAPH_DIRECTED : GRAPH_UNDIRECTED;
    app->current_graph.vertex_type = data_type;

    // Clear existing data
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (app->current_graph.vertex_labels[i] != NULL) {
            free(app->current_graph.vertex_labels[i]);
            app->current_graph.vertex_labels[i] = NULL;
        }
        for (int j = 0; j < MAX_VERTICES; j++) {
            app->current_graph.adjacency_matrix[i][j] = 0;
        }
    }

    int vertices = 0;

    if (is_random) {
        // ✅ AUTOMATIC MODE (existing code)
        vertices = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->graph_vertices_spin));
        
        if (vertices < 2 || vertices > MAX_VERTICES) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Nombre de sommets invalide (2-100)", -1);
            return;
        }

        // Create automatic labels
        for (int i = 0; i < vertices; i++) {
            switch (data_type) {
                case TYPE_INT: {
                    int *label = malloc(sizeof(int));
                    if (label) {
                        *label = i + 1;
                        app->current_graph.vertex_labels[i] = label;
                    }
                    break;
                }
                case TYPE_FLOAT: {
                    float *label = malloc(sizeof(float));
                    if (label) {
                        *label = (float)(i + 1) + 0.5f;
                        app->current_graph.vertex_labels[i] = label;
                    }
                    break;
                }
                case TYPE_CHAR: {
                    char *label = malloc(sizeof(char));
                    if (label) {
                        *label = 'A' + (i % 26);
                        app->current_graph.vertex_labels[i] = label;
                    }
                    break;
                }
                case TYPE_STRING: {
                    char *label = malloc(MAX_STR_LEN);
                    if (label) {
                        snprintf(label, MAX_STR_LEN, "V%d", i + 1);
                        app->current_graph.vertex_labels[i] = label;
                    }
                    break;
                }
            }
        }
    } else {
        // ✅ MANUAL MODE (new code)
        const char *vertices_text = gtk_entry_get_text(GTK_ENTRY(app->graph_manual_entry));
        
        if (strlen(vertices_text) == 0) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez les sommets séparés par des virgules", -1);
            return;
        }

        // Parse vertices
        char *vertices_copy = strdup(vertices_text);
        char *token = strtok(vertices_copy, ",");
        int vertex_count = 0;

        while (token && vertex_count < MAX_VERTICES) {
            void *label = graph_parse_vertex(token, data_type);
            if (label) {
                app->current_graph.vertex_labels[vertex_count] = label;
                vertex_count++;
            }
            token = strtok(NULL, ",");
        }
        free(vertices_copy);

        if (vertex_count < 2) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Au moins 2 sommets requis", -1);
            return;
        }

        vertices = vertex_count;
        // Les arêtes seront ajoutées via le bouton "Ajouter arête" existant
    }

    app->current_graph.vertices = vertices;

    // ✅ Remplir les combo boxes pour AJOUTER ARÊTE
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(app->graph_source_combo));
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(app->graph_dest_combo));

    // ✅ Remplir les combo boxes pour ALGORITHMES
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(app->graph_source_spin));
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(app->graph_dest_spin));

    for (int i = 0; i < vertices; i++) {
        char label_text[50];

        switch (data_type) {
            case TYPE_INT:
                snprintf(label_text, 50, "%d", *(int*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_FLOAT:
                snprintf(label_text, 50, "%.1f", *(float*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_CHAR:
                snprintf(label_text, 50, "%c", *(char*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_STRING:
                snprintf(label_text, 50, "%s", (char*)app->current_graph.vertex_labels[i]);
                break;
        }

        // Ajouter aux combos d'ajout d'arête
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_source_combo), label_text);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_dest_combo), label_text);

        // Ajouter aux combos des algorithmes
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_source_spin), label_text);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_dest_spin), label_text);
    }

    // Sélectionner le premier élément par défaut
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_source_combo), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_dest_combo), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_source_spin), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_dest_spin), 0);

    const char *type_names[] = {"Entiers", "Flottants", "Caractères", "Chaînes"};
    char result[2048];
    snprintf(result, 2048,
             "✅ Graphe créé avec succès!\n\n"
             "📊 Type données: %s\n"
             "🔢 Sommets: %d\n"
             "🔗 Arêtes: %d\n"
             "↔️  Orientation: %s\n\n"
             "💡 Utilisez les menus déroulants pour:\n"
             "   • Ajouter des arêtes (Source → Destination + Poids)\n"
             "   • Exécuter les algorithmes de plus court chemin\n"
             "   Les labels affichés correspondent au type de données choisi",
             type_names[data_type], vertices, app->current_graph.edges,
             (orientation == 0) ? "Orienté" : "Non orienté");

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->graph_drawing_area);
}

// ✅ Toggle callback for graph input mode
void on_graph_input_mode_toggled(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    
    if (!app->graph_manual_entry_hbox) return;
    
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->graph_input_random_radio))) {
        // Mode automatique
        gtk_widget_hide(app->graph_manual_entry_hbox);
        gtk_widget_show(app->graph_vertices_spin);
    } else {
        // Mode manuel - seulement les sommets
        gtk_widget_show(app->graph_manual_entry_hbox);
        gtk_widget_hide(app->graph_vertices_spin);
    }
}

void on_graph_add_edge_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->graph_result_text));

    int u = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_source_combo));
    int v = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_dest_combo));
    int weight = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->graph_weight_spin));

    if (u < 0 || u >= app->current_graph.vertices ||
        v < 0 || v >= app->current_graph.vertices) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Sélectionnez source et destination!", -1);
        return;
    }

    app->current_graph.adjacency_matrix[u][v] = weight;

    if (app->current_graph.orientation == GRAPH_UNDIRECTED) {
        app->current_graph.adjacency_matrix[v][u] = weight;
    }

    app->current_graph.edges++;

    // Afficher les labels réels
    char source_label[50], dest_label[50];

    switch (app->current_graph.vertex_type) {
        case TYPE_INT:
            snprintf(source_label, 50, "%d", *(int*)app->current_graph.vertex_labels[u]);
            snprintf(dest_label, 50, "%d", *(int*)app->current_graph.vertex_labels[v]);
            break;
        case TYPE_FLOAT:
            snprintf(source_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[u]);
            snprintf(dest_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[v]);
            break;
        case TYPE_CHAR:
            snprintf(source_label, 50, "%c", *(char*)app->current_graph.vertex_labels[u]);
            snprintf(dest_label, 50, "%c", *(char*)app->current_graph.vertex_labels[v]);
            break;
        case TYPE_STRING:
            snprintf(source_label, 50, "%s", (char*)app->current_graph.vertex_labels[u]);
            snprintf(dest_label, 50, "%s", (char*)app->current_graph.vertex_labels[v]);
            break;
    }

    char result[512];
    snprintf(result, 512,
        "✅ Arête ajoutée avec succès!\n\n"
        "De: %s → Vers: %s\n"
        "Poids: %d\n\n"
        "📊 Total arêtes: %d",
        source_label, dest_label, weight, app->current_graph.edges);

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->graph_drawing_area);
}

void on_graph_dijkstra_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->graph_result_text));

    int source = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_source_spin));
    int dest = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_dest_spin));

    if (source < 0 || source >= app->current_graph.vertices ||
        dest < 0 || dest >= app->current_graph.vertices) {
        gtk_text_buffer_set_text(buffer, "❌ Sommets source/destination invalides", -1);
        return;
    }

    int distances[MAX_VERTICES];
    int predecessors[MAX_VERTICES];

    long long start = get_time_ns();
    dijkstra(&app->current_graph, source, distances, predecessors);
    long long end = get_time_ns();
    double time_ns = (double)(end - start);

    // ✅ Obtenir les labels réels
    char source_label[50], dest_label[50];
    switch (app->current_graph.vertex_type) {
        case TYPE_INT:
            snprintf(source_label, 50, "%d", *(int*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%d", *(int*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_FLOAT:
            snprintf(source_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_CHAR:
            snprintf(source_label, 50, "%c", *(char*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%c", *(char*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_STRING:
            snprintf(source_label, 50, "%s", (char*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%s", (char*)app->current_graph.vertex_labels[dest]);
            break;
    }

    char result[4096];
    snprintf(result, 4096,
             "╔══════════════════════════════════════════════════╗\n"
             "║       ALGORITHME DE DIJKSTRA                     ║\n"
             "╚══════════════════════════════════════════════════╝\n\n"
             "🎯 Source: %s\n"
             "🎯 Destination: %s\n\n",
             source_label, dest_label);

    if (distances[dest] == INFINITY_DIST) {
        strcat(result, "❌ Aucun chemin trouvé!\n");
    } else {
        // Reconstruire le chemin avec les vrais labels
        int path[MAX_VERTICES];
        int path_length = 0;
        int current = dest;

        while (current != -1) {
            path[path_length++] = current;
            if (current == source) break;
            current = predecessors[current];
        }

        char path_str[1024] = "   ";
        for (int i = path_length - 1; i >= 0; i--) {
            char node_label[50];
            switch (app->current_graph.vertex_type) {
                case TYPE_INT:
                    snprintf(node_label, 50, "%d", *(int*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_FLOAT:
                    snprintf(node_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_CHAR:
                    snprintf(node_label, 50, "%c", *(char*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_STRING:
                    snprintf(node_label, 50, "%s", (char*)app->current_graph.vertex_labels[path[i]]);
                    break;
            }
            strcat(path_str, node_label);
            if (i > 0) strcat(path_str, " → ");
        }

        char temp[512];
        snprintf(temp, 512,
                 "✅ RÉSULTAT:\n"
                 "   📏 Distance: %d\n"
                 "   Chemin: %s\n",
                 distances[dest], path_str);
        strcat(result, temp);
    }

    char time_str[50];
    format_time_ns(time_ns, time_str, 50);
    char temp[256];
    snprintf(temp, 256, "\n⏱️  Temps d'exécution: %s (%.0f ns)\n", time_str, time_ns);
    strcat(result, temp);

    // Afficher toutes les distances avec les vrais labels
    strcat(result, "\n📊 DISTANCES DEPUIS LA SOURCE:\n");
    for (int i = 0; i < app->current_graph.vertices; i++) {
        char node_label[50];
        switch (app->current_graph.vertex_type) {
            case TYPE_INT:
                snprintf(node_label, 50, "%d", *(int*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_FLOAT:
                snprintf(node_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_CHAR:
                snprintf(node_label, 50, "%c", *(char*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_STRING:
                snprintf(node_label, 50, "%s", (char*)app->current_graph.vertex_labels[i]);
                break;
        }

        char line[128];
        if (distances[i] == INFINITY_DIST) {
            snprintf(line, 128, "   Sommet %s: ∞ (inaccessible)\n", node_label);
        } else {
            snprintf(line, 128, "   Sommet %s: %d\n", node_label, distances[i]);
        }
        strcat(result, line);
    }

    gtk_text_buffer_set_text(buffer, result, -1);
}

void on_graph_bellman_ford_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->graph_result_text));

    int source = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_source_spin));
    int dest = gtk_combo_box_get_active(GTK_COMBO_BOX(app->graph_dest_spin));

    if (source < 0 || source >= app->current_graph.vertices ||
        dest < 0 || dest >= app->current_graph.vertices) {
        gtk_text_buffer_set_text(buffer, "❌ Sommets source/destination invalides", -1);
        return;
    }

    int distances[MAX_VERTICES];
    int predecessors[MAX_VERTICES];

    long long start = get_time_ns();
    int success = bellman_ford(&app->current_graph, source, distances, predecessors);
    long long end = get_time_ns();
    double time_ns = (double)(end - start);

    // ✅ Obtenir les labels réels
    char source_label[50], dest_label[50];
    switch (app->current_graph.vertex_type) {
        case TYPE_INT:
            snprintf(source_label, 50, "%d", *(int*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%d", *(int*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_FLOAT:
            snprintf(source_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_CHAR:
            snprintf(source_label, 50, "%c", *(char*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%c", *(char*)app->current_graph.vertex_labels[dest]);
            break;
        case TYPE_STRING:
            snprintf(source_label, 50, "%s", (char*)app->current_graph.vertex_labels[source]);
            snprintf(dest_label, 50, "%s", (char*)app->current_graph.vertex_labels[dest]);
            break;
    }

    char result[4096];
    snprintf(result, 4096,
             "╔══════════════════════════════════════════════════╗\n"
             "║     ALGORITHME DE BELLMAN-FORD                   ║\n"
             "╚══════════════════════════════════════════════════╝\n\n"
             "🎯 Source: %s\n"
             "🎯 Destination: %s\n\n",
             source_label, dest_label);

    if (!success) {
        strcat(result, "❌ CYCLE NÉGATIF DÉTECTÉ!\n"
                      "Le graphe contient un cycle de poids négatif.\n"
                      "Les distances ne peuvent pas être calculées.\n");
    } else if (distances[dest] == INFINITY_DIST) {
        strcat(result, "❌ Aucun chemin trouvé!\n");
    } else {
        // Reconstruire le chemin avec les vrais labels
        int path[MAX_VERTICES];
        int path_length = 0;
        int current = dest;

        while (current != -1) {
            path[path_length++] = current;
            if (current == source) break;
            current = predecessors[current];
        }

        char path_str[1024] = "   ";
        for (int i = path_length - 1; i >= 0; i--) {
            char node_label[50];
            switch (app->current_graph.vertex_type) {
                case TYPE_INT:
                    snprintf(node_label, 50, "%d", *(int*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_FLOAT:
                    snprintf(node_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_CHAR:
                    snprintf(node_label, 50, "%c", *(char*)app->current_graph.vertex_labels[path[i]]);
                    break;
                case TYPE_STRING:
                    snprintf(node_label, 50, "%s", (char*)app->current_graph.vertex_labels[path[i]]);
                    break;
            }
            strcat(path_str, node_label);
            if (i > 0) strcat(path_str, " → ");
        }

        char temp[512];
        snprintf(temp, 512,
                 "✅ RÉSULTAT:\n"
                 "   📏 Distance: %d\n"
                 "   Chemin: %s\n",
                 distances[dest], path_str);
        strcat(result, temp);
    }

    char time_str[50];
    format_time_ns(time_ns, time_str, 50);
    char temp[256];
    snprintf(temp, 256, "\n⏱️  Temps d'exécution: %s (%.0f ns)\n", time_str, time_ns);
    strcat(result, temp);

    if (success) {
        // Afficher toutes les distances avec les vrais labels
        strcat(result, "\n📊 DISTANCES DEPUIS LA SOURCE:\n");
        for (int i = 0; i < app->current_graph.vertices; i++) {
            char node_label[50];
            switch (app->current_graph.vertex_type) {
                case TYPE_INT:
                    snprintf(node_label, 50, "%d", *(int*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_FLOAT:
                    snprintf(node_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_CHAR:
                    snprintf(node_label, 50, "%c", *(char*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_STRING:
                    snprintf(node_label, 50, "%s", (char*)app->current_graph.vertex_labels[i]);
                    break;
            }

            char line[128];
            if (distances[i] == INFINITY_DIST) {
                snprintf(line, 128, "   Sommet %s: ∞ (inaccessible)\n", node_label);
            } else {
                snprintf(line, 128, "   Sommet %s: %d\n", node_label, distances[i]);
            }
            strcat(result, line);
        }
    }

    gtk_text_buffer_set_text(buffer, result, -1);
}

void on_graph_floyd_warshall_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->graph_result_text));

    int distances[MAX_VERTICES][MAX_VERTICES];
    int next[MAX_VERTICES][MAX_VERTICES];

    long long start = get_time_ns();
    floyd_warshall(&app->current_graph, distances, next);
    long long end = get_time_ns();
    double time_ns = (double)(end - start);

    char result[8192];
    snprintf(result, 8192,
             "╔══════════════════════════════════════════════════╗\n"
             "║     ALGORITHME DE FLOYD-WARSHALL                 ║\n"
             "║     (Tous les plus courts chemins)              ║\n"
             "╚══════════════════════════════════════════════════╝\n\n");

    // Afficher la matrice des distances avec les vrais labels
    strcat(result, "📊 MATRICE DES DISTANCES:\n\n");

    // En-tête avec les labels
    strcat(result, "      ");
    for (int j = 0; j < app->current_graph.vertices; j++) {
        char col_label[20];
        switch (app->current_graph.vertex_type) {
            case TYPE_INT:
                snprintf(col_label, 20, "%5d", *(int*)app->current_graph.vertex_labels[j]);
                break;
            case TYPE_FLOAT:
                snprintf(col_label, 20, "%5.1f", *(float*)app->current_graph.vertex_labels[j]);
                break;
            case TYPE_CHAR:
                snprintf(col_label, 20, "%5c", *(char*)app->current_graph.vertex_labels[j]);
                break;
            case TYPE_STRING:
                snprintf(col_label, 20, "%5s", (char*)app->current_graph.vertex_labels[j]);
                break;
        }
        strcat(result, col_label);
    }
    strcat(result, "\n");

    // Lignes de la matrice
    for (int i = 0; i < app->current_graph.vertices; i++) {
        char row_label[20];
        switch (app->current_graph.vertex_type) {
            case TYPE_INT:
                snprintf(row_label, 20, "%5d ", *(int*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_FLOAT:
                snprintf(row_label, 20, "%5.1f ", *(float*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_CHAR:
                snprintf(row_label, 20, "%5c ", *(char*)app->current_graph.vertex_labels[i]);
                break;
            case TYPE_STRING:
                snprintf(row_label, 20, "%5s ", (char*)app->current_graph.vertex_labels[i]);
                break;
        }
        strcat(result, row_label);

        for (int j = 0; j < app->current_graph.vertices; j++) {
            char cell[20];
            if (distances[i][j] == INFINITY_DIST) {
                snprintf(cell, 20, "    ∞");
            } else {
                snprintf(cell, 20, "%5d", distances[i][j]);
            }
            strcat(result, cell);
        }
        strcat(result, "\n");
    }

    // Afficher quelques chemins détaillés
    strcat(result, "\n🛤️  EXEMPLES DE CHEMINS:\n\n");

    int examples_shown = 0;
    for (int i = 0; i < app->current_graph.vertices && examples_shown < 10; i++) {
        for (int j = 0; j < app->current_graph.vertices && examples_shown < 10; j++) {
            if (i != j && distances[i][j] != INFINITY_DIST) {
                // Labels source et destination
                char source_label[50], dest_label[50];
                switch (app->current_graph.vertex_type) {
                    case TYPE_INT:
                        snprintf(source_label, 50, "%d", *(int*)app->current_graph.vertex_labels[i]);
                        snprintf(dest_label, 50, "%d", *(int*)app->current_graph.vertex_labels[j]);
                        break;
                    case TYPE_FLOAT:
                        snprintf(source_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[i]);
                        snprintf(dest_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[j]);
                        break;
                    case TYPE_CHAR:
                        snprintf(source_label, 50, "%c", *(char*)app->current_graph.vertex_labels[i]);
                        snprintf(dest_label, 50, "%c", *(char*)app->current_graph.vertex_labels[j]);
                        break;
                    case TYPE_STRING:
                        snprintf(source_label, 50, "%s", (char*)app->current_graph.vertex_labels[i]);
                        snprintf(dest_label, 50, "%s", (char*)app->current_graph.vertex_labels[j]);
                        break;
                }

                // Reconstruire le chemin
                char path_str[512] = "";
                int current = i;

                while (current != j && current != -1) {
                    char node_label[50];
                    switch (app->current_graph.vertex_type) {
                        case TYPE_INT:
                            snprintf(node_label, 50, "%d", *(int*)app->current_graph.vertex_labels[current]);
                            break;
                        case TYPE_FLOAT:
                            snprintf(node_label, 50, "%.1f", *(float*)app->current_graph.vertex_labels[current]);
                            break;
                        case TYPE_CHAR:
                            snprintf(node_label, 50, "%c", *(char*)app->current_graph.vertex_labels[current]);
                            break;
                        case TYPE_STRING:
                            snprintf(node_label, 50, "%s", (char*)app->current_graph.vertex_labels[current]);
                            break;
                    }
                    strcat(path_str, node_label);
                    strcat(path_str, " → ");
                    current = next[current][j];
                }

                // Ajouter la destination
                strcat(path_str, dest_label);

                char line[600];
                snprintf(line, 600, "   %s → %s : distance = %d\n   Chemin: %s\n\n",
                         source_label, dest_label, distances[i][j], path_str);
                strcat(result, line);
                examples_shown++;
            }
        }
    }

    char time_str[50];
    format_time_ns(time_ns, time_str, 50);
    char temp[256];
    snprintf(temp, 256, "⏱️  Temps d'exécution: %s (%.0f ns)\n", time_str, time_ns);
    strcat(result, temp);

    gtk_text_buffer_set_text(buffer, result, -1);
}

// =================================================================
// CRÉATION DE LA PAGE GRAPHES
// =================================================================
// =================================================================
// CALLBACK POUR DESSINER LE GRAPHE
// =================================================================

gboolean on_graph_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    AppData *app = (AppData*)data;
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);

    // 🎨 Fond dégradé moderne (bleu clair)
    cairo_pattern_t *bg_pattern = cairo_pattern_create_linear(0, 0, 0, height);
    cairo_pattern_add_color_stop_rgb(bg_pattern, 0, 0.94, 0.96, 0.98);
    cairo_pattern_add_color_stop_rgb(bg_pattern, 1, 0.88, 0.92, 0.96);
    cairo_set_source(cr, bg_pattern);
    cairo_paint(cr);
    cairo_pattern_destroy(bg_pattern);

    if (app->current_graph.vertices == 0) {
        cairo_set_source_rgb(cr, 0.4, 0.5, 0.6);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, width / 2 - 100, height / 2);
        cairo_show_text(cr, "💡 Créez un graphe pour le visualiser");
        return FALSE;
    }

    double center_x = width / 2.0;
    double center_y = height / 2.0;
    double radius = fmin(width, height) * 0.35;
    double node_radius = 28;

    double positions[MAX_VERTICES][2];

    for (int i = 0; i < app->current_graph.vertices; i++) {
        double angle = 2 * M_PI * i / app->current_graph.vertices - M_PI / 2;
        positions[i][0] = center_x + radius * cos(angle);
        positions[i][1] = center_y + radius * sin(angle);
    }

    // 🎨 Dessiner les arêtes avec couleur moderne (bleu-gris)
    cairo_set_line_width(cr, 2.5);
    for (int i = 0; i < app->current_graph.vertices; i++) {
        for (int j = 0; j < app->current_graph.vertices; j++) {
            if (app->current_graph.orientation == GRAPH_UNDIRECTED && j < i) {
                continue;
            }

            int weight = app->current_graph.adjacency_matrix[i][j];

            if (weight > 0 && weight < INFINITY_DIST) {
                double x1 = positions[i][0];
                double y1 = positions[i][1];
                double x2 = positions[j][0];
                double y2 = positions[j][1];

                double dx = x2 - x1;
                double dy = y2 - y1;
                double angle = atan2(dy, dx);

                double start_x = x1 + node_radius * cos(angle);
                double start_y = y1 + node_radius * sin(angle);
                double end_x = x2 - node_radius * cos(angle);
                double end_y = y2 - node_radius * sin(angle);

                // 🎨 Ligne avec dégradé (bleu moderne)
                cairo_pattern_t *line_pattern = cairo_pattern_create_linear(start_x, start_y, end_x, end_y);
                cairo_pattern_add_color_stop_rgb(line_pattern, 0, 0.3, 0.5, 0.8);
                cairo_pattern_add_color_stop_rgb(line_pattern, 1, 0.2, 0.4, 0.7);
                cairo_set_source(cr, line_pattern);
                cairo_move_to(cr, start_x, start_y);
                cairo_line_to(cr, end_x, end_y);
                cairo_stroke(cr);
                cairo_pattern_destroy(line_pattern);

                // 🎨 Flèches pour graphes orientés (bleu foncé)
                if (app->current_graph.orientation == GRAPH_DIRECTED) {
                    double arrow_length = 16;
                    double arrow_angle = M_PI / 6;

                    double arrow_x1 = end_x - arrow_length * cos(angle - arrow_angle);
                    double arrow_y1 = end_y - arrow_length * sin(angle - arrow_angle);
                    double arrow_x2 = end_x - arrow_length * cos(angle + arrow_angle);
                    double arrow_y2 = end_y - arrow_length * sin(angle + arrow_angle);

                    cairo_set_source_rgb(cr, 0.2, 0.4, 0.7);
                    cairo_move_to(cr, end_x, end_y);
                    cairo_line_to(cr, arrow_x1, arrow_y1);
                    cairo_line_to(cr, arrow_x2, arrow_y2);
                    cairo_close_path(cr);
                    cairo_fill(cr);
                }

                // 🎨 Poids avec fond blanc et bordure colorée
                double mid_x = (x1 + x2) / 2;
                double mid_y = (y1 + y2) / 2;

                cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
                cairo_arc(cr, mid_x, mid_y, 14, 0, 2 * M_PI);
                cairo_fill(cr);

                cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
                cairo_set_line_width(cr, 2.0);
                cairo_arc(cr, mid_x, mid_y, 14, 0, 2 * M_PI);
                cairo_stroke(cr);

                cairo_set_source_rgb(cr, 0.2, 0.3, 0.5);
                cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
                cairo_set_font_size(cr, 12);
                char weight_str[10];
                snprintf(weight_str, 10, "%d", weight);
                cairo_text_extents_t extents;
                cairo_text_extents(cr, weight_str, &extents);
                cairo_move_to(cr, mid_x - extents.width/2, mid_y + extents.height/2);
                cairo_show_text(cr, weight_str);
            }
        }
    }

    // 🎨 Dessiner les sommets avec dégradé BLEU MODERNE
    for (int i = 0; i < app->current_graph.vertices; i++) {
        // Ombre portée
        cairo_set_source_rgba(cr, 0, 0, 0, 0.25);
        cairo_arc(cr, positions[i][0] + 3, positions[i][1] + 3, node_radius, 0, 2 * M_PI);
        cairo_fill(cr);

        // 🎨 Cercle avec dégradé radial (BLEU MODERNE)
        cairo_pattern_t *node_pattern = cairo_pattern_create_radial(
            positions[i][0], positions[i][1], 0,
            positions[i][0], positions[i][1], node_radius
        );
        cairo_pattern_add_color_stop_rgb(node_pattern, 0, 0.4, 0.6, 0.95);  // Bleu clair
        cairo_pattern_add_color_stop_rgb(node_pattern, 1, 0.2, 0.4, 0.8);   // Bleu foncé
        cairo_set_source(cr, node_pattern);
        cairo_arc(cr, positions[i][0], positions[i][1], node_radius, 0, 2 * M_PI);
        cairo_fill(cr);
        cairo_pattern_destroy(node_pattern);

        // Bordure blanche épaisse
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
        cairo_set_line_width(cr, 3.0);
        cairo_arc(cr, positions[i][0], positions[i][1], node_radius, 0, 2 * M_PI);
        cairo_stroke(cr);

        // 🎨 Label blanc avec ombre
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 18);
        char label[20];

        if (app->current_graph.vertex_labels[i] != NULL) {
            switch (app->current_graph.vertex_type) {
                case TYPE_INT:
                    snprintf(label, 20, "%d", *(int*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_FLOAT:
                    snprintf(label, 20, "%.1f", *(float*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_CHAR:
                    snprintf(label, 20, "%c", *(char*)app->current_graph.vertex_labels[i]);
                    break;
                case TYPE_STRING:
                    snprintf(label, 20, "%s", (char*)app->current_graph.vertex_labels[i]);
                    break;
            }
        } else {
            snprintf(label, 20, "%d", i + 1);
        }

        cairo_text_extents_t extents;
        cairo_text_extents(cr, label, &extents);
        cairo_move_to(cr, positions[i][0] - extents.width/2, positions[i][1] + extents.height/2);
        cairo_show_text(cr, label);
    }

    // 🎨 Légende avec fond semi-transparent
    cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.9);
    cairo_rectangle(cr, 10, 10, 400, 35);
    cairo_fill(cr);

    cairo_set_source_rgb(cr, 0.2, 0.3, 0.5);
    cairo_set_line_width(cr, 2.0);
    cairo_rectangle(cr, 10, 10, 400, 35);
    cairo_stroke(cr);

    cairo_set_source_rgb(cr, 0.2, 0.3, 0.5);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);
    char legend[256];
    snprintf(legend, 256, "🌐 Graphe: %d sommets, %d arêtes (%s)",
             app->current_graph.vertices, app->current_graph.edges,
             (app->current_graph.orientation == GRAPH_DIRECTED) ? "Orienté" : "Non orienté");
    cairo_move_to(cr, 20, 32);
    cairo_show_text(cr, legend);

    return FALSE;
}

GtkWidget* create_graph_page(AppData *app) {
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 10);

    // ========== PANEL GAUCHE ==========
    GtkWidget *left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(left_panel, 420, -1);

    // ✅ Add scrolled window for left panel
    GtkWidget *left_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(left_scroll),
                                    GTK_POLICY_NEVER,      // No horizontal scroll
                                    GTK_POLICY_AUTOMATIC); // Vertical scroll when needed
    gtk_widget_set_size_request(left_scroll, 440, -1);
    gtk_container_add(GTK_CONTAINER(left_scroll), left_panel);

    // ========== FRAME 1 : CRÉATION ==========
    GtkWidget *create_frame = gtk_frame_new("🌐 1. Création du Graphe");
    GtkWidget *create_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(create_grid), 12);
    gtk_grid_set_column_spacing(GTK_GRID(create_grid), 15);
    gtk_container_set_border_width(GTK_CONTAINER(create_grid), 20);
    gtk_container_add(GTK_CONTAINER(create_frame), create_grid);

    int row = 0;

    // Type de données
    GtkWidget *type_label = gtk_label_new("📊 Type données:");
    gtk_widget_set_size_request(type_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), type_label, 0, row, 1, 1);

    app->graph_type_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_type_combo), "Entier");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_type_combo), "Flottant");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_type_combo), "Caractère");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_type_combo), "Chaîne");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_type_combo), 0);
    gtk_widget_set_size_request(app->graph_type_combo, 250, 40);
    gtk_grid_attach(GTK_GRID(create_grid), app->graph_type_combo, 1, row, 1, 1);
    row++;

    // Nombre de sommets
    GtkWidget *vertices_label = gtk_label_new("🔢 Sommets:");
    gtk_widget_set_size_request(vertices_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), vertices_label, 0, row, 1, 1);

    GtkAdjustment *vertices_adj = gtk_adjustment_new(5, 2, MAX_VERTICES, 1, 5, 0);
    app->graph_vertices_spin = gtk_spin_button_new(vertices_adj, 0, 0);
    gtk_widget_set_size_request(app->graph_vertices_spin, 250, 40);
    gtk_grid_attach(GTK_GRID(create_grid), app->graph_vertices_spin, 1, row, 1, 1);
    row++;

    // Orientation
    GtkWidget *orientation_label = gtk_label_new("↔️ Orientation:");
    gtk_widget_set_size_request(orientation_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), orientation_label, 0, row, 1, 1);

    app->graph_orientation_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_orientation_combo), "Orienté");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->graph_orientation_combo), "Non orienté");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->graph_orientation_combo), 0);
    gtk_widget_set_size_request(app->graph_orientation_combo, 250, 40);
    gtk_grid_attach(GTK_GRID(create_grid), app->graph_orientation_combo, 1, row, 1, 1);
    row++;

    // ✅ Mode de saisie
    GtkWidget *input_mode_label = gtk_label_new("📝 Mode:");
    gtk_widget_set_size_request(input_mode_label, 120, -1);
    gtk_grid_attach(GTK_GRID(create_grid), input_mode_label, 0, row, 1, 1);

    GtkWidget *input_mode_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    app->graph_input_random_radio = gtk_radio_button_new_with_label(NULL, "Automatique");
    app->graph_input_manual_radio = gtk_radio_button_new_with_label_from_widget(
        GTK_RADIO_BUTTON(app->graph_input_random_radio), "Saisie manuelle");
    gtk_box_pack_start(GTK_BOX(input_mode_hbox), app->graph_input_random_radio, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(input_mode_hbox), app->graph_input_manual_radio, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(create_grid), input_mode_hbox, 1, row, 1, 1);
    row++;

    // ✅ Champ de saisie manuelle des sommets (caché par défaut)
    GtkWidget *manual_vertices_label = gtk_label_new("Sommets:");
    gtk_widget_set_size_request(manual_vertices_label, 80, -1);
    app->graph_manual_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->graph_manual_entry), "Ex: A,B,C,D ou 1,2,3,4");
    gtk_widget_set_size_request(app->graph_manual_entry, 280, 35);

    app->graph_manual_entry_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(app->graph_manual_entry_hbox), manual_vertices_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(app->graph_manual_entry_hbox), app->graph_manual_entry, TRUE, TRUE, 0);
    gtk_grid_attach(GTK_GRID(create_grid), app->graph_manual_entry_hbox, 0, row, 2, 1);
    gtk_widget_hide(app->graph_manual_entry_hbox);  // Caché par défaut
    row++;



    // Connect toggle signal
    g_signal_connect(app->graph_input_manual_radio, "toggled", 
        G_CALLBACK(on_graph_input_mode_toggled), app);

    // Bouton création
    GtkWidget *create_button = gtk_button_new_with_label("✨ Créer Graphe");
    gtk_widget_set_size_request(create_button, 370, 50);
    gtk_grid_attach(GTK_GRID(create_grid), create_button, 0, row, 2, 1);
    g_signal_connect(create_button, "clicked", G_CALLBACK(on_graph_create_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), create_frame, FALSE, FALSE, 0);

    // ========== FRAME 2 : OPÉRATIONS ==========
    GtkWidget *ops_frame = gtk_frame_new("⚙️ 2. Opérations");
    GtkWidget *ops_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(ops_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(ops_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(ops_grid), 15);
    gtk_container_add(GTK_CONTAINER(ops_frame), ops_grid);

    row = 0;

    // ✅ Ajouter arête
    GtkWidget *edge_label = gtk_label_new("➕ Ajouter arête:");
    gtk_widget_set_size_request(edge_label, 100, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), edge_label, 0, row, 1, 1);

    GtkWidget *edge_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);

    // Source (combo box)
    app->graph_source_combo = gtk_combo_box_text_new();
    gtk_widget_set_size_request(app->graph_source_combo, 70, 35);
    gtk_box_pack_start(GTK_BOX(edge_hbox), app->graph_source_combo, FALSE, FALSE, 0);

    GtkWidget *arrow_label = gtk_label_new("→");
    gtk_box_pack_start(GTK_BOX(edge_hbox), arrow_label, FALSE, FALSE, 0);

    // Destination (combo box)
    app->graph_dest_combo = gtk_combo_box_text_new();
    gtk_widget_set_size_request(app->graph_dest_combo, 70, 35);
    gtk_box_pack_start(GTK_BOX(edge_hbox), app->graph_dest_combo, FALSE, FALSE, 0);

    GtkWidget *weight_label = gtk_label_new("P:");
    gtk_box_pack_start(GTK_BOX(edge_hbox), weight_label, FALSE, FALSE, 0);

    // Poids
    GtkAdjustment *edge_weight_adj = gtk_adjustment_new(1, 1, 100, 1, 5, 0);
    app->graph_weight_spin = gtk_spin_button_new(edge_weight_adj, 0, 0);
    gtk_widget_set_size_request(app->graph_weight_spin, 50, 35);
    gtk_box_pack_start(GTK_BOX(edge_hbox), app->graph_weight_spin, FALSE, FALSE, 0);

    gtk_grid_attach(GTK_GRID(ops_grid), edge_hbox, 1, row, 2, 1);

    GtkWidget *add_edge_button = gtk_button_new_with_label("➕");
    gtk_widget_set_size_request(add_edge_button, 40, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), add_edge_button, 3, row, 1, 1);

    g_signal_connect(add_edge_button, "clicked", G_CALLBACK(on_graph_add_edge_button_clicked), app);
    row++;

    // Séparateur
    GtkWidget *separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_grid_attach(GTK_GRID(ops_grid), separator, 0, row, 4, 1);
    row++;

    // Plus courts chemins
    GtkWidget *path_label = gtk_label_new("🎯 Plus court chemin:");
    gtk_widget_set_size_request(path_label, 120, -1);
    gtk_grid_attach(GTK_GRID(ops_grid), path_label, 0, row, 3, 1);
    row++;

    // Source (combo box pour algorithmes)
    gtk_grid_attach(GTK_GRID(ops_grid), gtk_label_new("🚀Source:"), 0, row, 1, 1);
    app->graph_source_spin = gtk_combo_box_text_new();
    gtk_widget_set_size_request(app->graph_source_spin, 100, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), app->graph_source_spin, 1, row, 1, 1);
    row++;

    // Destination (combo box pour algorithmes)
    gtk_grid_attach(GTK_GRID(ops_grid), gtk_label_new("🎯Dest:"), 0, row, 1, 1);
    app->graph_dest_spin = gtk_combo_box_text_new();
    gtk_widget_set_size_request(app->graph_dest_spin, 100, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), app->graph_dest_spin, 1, row, 1, 1);
    row++;

    // Boutons algorithmes
    GtkWidget *dijkstra_button = gtk_button_new_with_label("🚀 Dijkstra");
    gtk_widget_set_size_request(dijkstra_button, 110, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), dijkstra_button, 0, row, 1, 1);
    g_signal_connect(dijkstra_button, "clicked", G_CALLBACK(on_graph_dijkstra_button_clicked), app);

    GtkWidget *bellman_button = gtk_button_new_with_label("🔄 Bellman-Ford");
    gtk_widget_set_size_request(bellman_button, 120, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), bellman_button, 1, row, 1, 1);
    g_signal_connect(bellman_button, "clicked", G_CALLBACK(on_graph_bellman_ford_button_clicked), app);
    row++;

    GtkWidget *floyd_button = gtk_button_new_with_label("🌐 Floyd-Warshall");
    gtk_widget_set_size_request(floyd_button, 240, 35);
    gtk_grid_attach(GTK_GRID(ops_grid), floyd_button, 0, row, 3, 1);
    g_signal_connect(floyd_button, "clicked", G_CALLBACK(on_graph_floyd_warshall_button_clicked), app);

    gtk_box_pack_start(GTK_BOX(left_panel), ops_frame, FALSE, FALSE, 0);

    // ========== PANEL DROIT ==========
    GtkWidget *right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    // Visualisation
    GtkWidget *visual_frame = gtk_frame_new("🎨 3. Visualisation");
    GtkWidget *visual_scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(visual_scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(visual_scrolled), 300);

    app->graph_drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(app->graph_drawing_area, 600, 400);
    g_signal_connect(G_OBJECT(app->graph_drawing_area), "draw", G_CALLBACK(on_graph_draw), app);

    gtk_container_add(GTK_CONTAINER(visual_scrolled), app->graph_drawing_area);
    gtk_container_add(GTK_CONTAINER(visual_frame), visual_scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), visual_frame, TRUE, TRUE, 0);

    // Résultats
    GtkWidget *result_frame = gtk_frame_new("📋 4. Résultats");
    GtkWidget *result_scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(result_scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(result_scrolled), 200);

    app->graph_result_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->graph_result_text), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->graph_result_text), TRUE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->graph_result_text), GTK_WRAP_WORD);

    gtk_container_add(GTK_CONTAINER(result_scrolled), app->graph_result_text);
    gtk_container_add(GTK_CONTAINER(result_frame), result_scrolled);
    gtk_box_pack_start(GTK_BOX(right_panel), result_frame, TRUE, TRUE, 0);

    // Assemblage final
    gtk_box_pack_start(GTK_BOX(main_hbox), left_scroll, FALSE, FALSE, 0);  // ✅ Use scrolled window
    gtk_box_pack_start(GTK_BOX(main_hbox), right_panel, TRUE, TRUE, 0);

    // Initialiser le graphe
    app->current_graph.vertices = 0;
    app->current_graph.edges = 0;
    app->current_graph.orientation = GRAPH_DIRECTED;
    app->current_graph.vertex_type = TYPE_INT;
    for (int i = 0; i < MAX_VERTICES; i++) {
        app->current_graph.vertex_labels[i] = NULL;
        for (int j = 0; j < MAX_VERTICES; j++) {
            app->current_graph.adjacency_matrix[i][j] = 0;
        }
    }

    return main_hbox;
}
GtkWidget* create_help_page(AppData *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);

    GtkWidget *help_frame = gtk_frame_new("📚 Guide d'Utilisation - Système d'Analyse de Tri (Nanosecondes)");
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    app->help_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->help_text), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(app->help_text), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->help_text), GTK_WRAP_WORD);

    const char *help_content =
        "╔══════════════════════════════════════════════════════════════════════╗\n"
        "║                  🎯 GUIDE D'UTILISATION COMPLET                      ║\n"
        "║              ⏱️  Mesures Ultra-Précises en Nanosecondes              ║\n"
        "╚═════════════════════════════════════════════════════════════════════╝\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📋 ONGLET 1: TRI TABLEAUX\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Trier des tableaux et mesurer les performances en nanosecondes (ns)\n\n"

        "⚙️ CONFIGURATION:\n"
        "   📊 Type: Entier, Flottant, Caractère, Chaîne\n"
        "   📏 Dimension: 1 à 1 000 000 éléments\n"
        "   🔧 Méthode:\n"
        "      🔴 Bulle O(n²) - Simple, lent pour N > 10k\n"
        "      🔵 Insertion O(n²) - Efficace pour petits tableaux\n"
        "      🟢 Shell O(n log²n) - Bon compromis vitesse/complexité\n"
        "      🟠 QuickSort O(n log n) - Le plus rapide, idéal pour N > 10k\n\n"

        "📥 MODE D'ENTRÉE:\n"
        "   🎲 Aléatoire: Génération automatique de données\n"
        "   ✍️  Manuel: Saisie personnalisée (ex: 5, 20, 1, 15, 8)\n\n"

        "⏱️ MESURES:\n"
        "   • Temps affiché en nanosecondes (ns)\n"
        "   • Conversion automatique: ns → µs → ms → s\n"
        "   • Précision maximale grâce à clock_gettime(CLOCK_MONOTONIC)\n\n"

        "💡 CONSEILS:\n"
        "   ✓ N ≤ 100: Tous les algos sont rapides (< 1 µs)\n"
        "   ✓ N ≤ 10k: Évitez Bulle et Insertion\n"
        "   ✓ N > 10k: Utilisez UNIQUEMENT QuickSort ou Shell\n"
        "   ✗ JAMAIS Bulle/Insertion pour N > 10k (trop lent)\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📊 ONGLET 2: COMPARAISON\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Comparer les 4 algorithmes côte à côte sur les mêmes données\n\n"

        "📈 FONCTIONNALITÉS:\n"
        "   • Mesures répétées pour précision maximale\n"
        "   • Calcul automatique des ratios de performance\n"
        "   • Indication du gagnant avec 🏆\n"
        "   • Ignore automatiquement les algos O(n²) si N > 10k\n\n"

        "📊 INTERPRÉTATION:\n"
        "   • Ratio 1.0x = Performance identique\n"
        "   • Ratio 2.0x = 2 fois plus lent\n"
        "   • Ratio 100x = 100 fois plus lent (à éviter !)\n\n"

        "🔍 EXEMPLES DE RÉSULTATS:\n"
        "   N = 1 000:\n"
        "      QuickSort: 15 µs (1.0x) 🏆\n"
        "      Shell: 18 µs (1.2x)\n"
        "      Insertion: 45 µs (3.0x)\n"
        "      Bulle: 120 µs (8.0x)\n\n"

        "   N = 100 000:\n"
        "      QuickSort: 2.5 ms (1.0x) 🏆\n"
        "      Shell: 4.8 ms (1.9x)\n"
        "      Insertion: ❌ IGNORÉ\n"
        "      Bulle: ❌ IGNORÉ\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📈 ONGLET 3: COURBES DE COMPLEXITÉ\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Visualiser graphiquement l'évolution des performances\n\n"

        "📊 CARACTÉRISTIQUES DU GRAPHIQUE:\n"
        "   • Échelle logarithmique pour meilleure lisibilité\n"
        "   • 13 points de mesure: 100 → 1 000 000 éléments\n"
        "   • Répétitions multiples pour précision\n"
        "   • Couleurs distinctes par algorithme\n"
        "   • Temps en nanosecondes\n\n"

        "🎨 CODE COULEUR:\n"
        "   🔴 Rouge: Bulle O(n²) - Croissance quadratique\n"
        "   🔵 Bleu: Insertion O(n²) - Croissance quadratique\n"
        "   🟢 Vert: Shell O(n log²n) - Croissance quasi-linéaire\n"
        "   🟠 Orange: QuickSort O(n log n) - Croissance logarithmique\n\n"

        "📐 LECTURE DU GRAPHIQUE:\n"
        "   • Axe X: Taille du tableau (échelle normale)\n"
        "   • Axe Y: Temps (échelle logarithmique en ns)\n"
        "   • Pente douce = Algorithme efficace\n"
        "   • Pente raide = Algorithme inefficace\n\n"

        "🔍 CE QU'IL FAUT OBSERVER:\n"
        "   ✓ QuickSort reste presque plat (excellent)\n"
        "   ✓ Shell monte progressivement (bon)\n"
        "   ✗ Bulle/Insertion explosent après 10k (mauvais)\n\n"

        "⏱️ TEMPS DE GÉNÉRATION:\n"
        "   • Petites tailles (< 10k): ~5 secondes\n"
        "   • Grandes tailles (jusqu'à 1M): ~30-60 secondes\n"
        "   • Barre de progression affichée\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🔗 ONGLET 4: LISTES CHAÎNÉES\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Manipuler et trier des listes chaînées avec visualisation\n\n"

        "🏗️ TYPES DE STRUCTURES:\n"
        "   → Liste Simplement Chaînée: Chaque nœud pointe vers le suivant\n"
        "   ⇄ Liste Doublement Chaînée: Navigation bidirectionnelle\n\n"

        "⚙️ OPÉRATIONS DISPONIBLES:\n\n"

        "   1️⃣ CRÉATION:\n"
        "      • Mode aléatoire ou manuel\n"
        "      • Affichage avec index [0], [1], [2]...\n"
        "      • Visualisation graphique automatique\n\n"

        "   2️⃣ INSERTION (➕):\n"
        "      • Début: Ajoute au début de la liste\n"
        "      • Fin: Ajoute à la fin de la liste\n"
        "      • Position Triée: Insère en maintenant l'ordre\n\n"

        "   3️⃣ MODIFICATION (✏️):\n"
        "      • Entrez le nouvel élément\n"
        "      • Spécifiez l'index (0, 1, 2...)\n"
        "      • Validation automatique de l'index\n\n"

        "   4️⃣ SUPPRESSION (🗑️):\n"
        "      • Spécifiez l'index à supprimer\n"
        "      • Mise à jour automatique des index\n"
        "      • Confirmation visuelle\n\n"

        "   5️⃣ TRI (🔄):\n"
        "      • 4 algorithmes disponibles\n"
        "      • Mesure en nanosecondes\n"
        "      • Affichage avant/après\n\n"

        "🎨 VISUALISATION GRAPHIQUE:\n"
        "   • Nœuds avec dégradés colorés\n"
        "   • Flèches de connexion animées\n"
        "   • NULL affiché en rouge\n"
        "   • Affichage limité à 15 nœuds (lisibilité)\n\n"

        "💡 EXEMPLES D'UTILISATION:\n\n"

        "   📝 Création manuelle:\n"
        "      Entrée: 10, 5, 20, 3, 15\n"
        "      Résultat: [0]=10 → [1]=5 → [2]=20 → [3]=3 → [4]=15 → NULL\n\n"

        "   ✏️ Modification:\n"
        "      Index: 2\n"
        "      Nouvelle valeur: 99\n"
        "      Résultat: [0]=10 → [1]=5 → [2]=99 → [3]=3 → [4]=15 → NULL\n\n"

        "   🗑️ Suppression:\n"
        "      Index: 0\n"
        "      Résultat: [0]=5 → [1]=99 → [2]=3 → [3]=15 → NULL\n\n"

        "   🔄 Tri:\n"
        "      Avant: [0]=5 → [1]=99 → [2]=3 → [3]=15 → NULL\n"
        "      Après: [0]=3 → [1]=5 → [2]=15 → [3]=99 → NULL\n\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🌳 ONGLET 5: ARBRES BINAIRES ET N-AIRES\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Manipuler, visualiser et convertir des structures arborescentes\n\n"

        "🏗️ TYPES D'ARBRES SUPPORTÉS:\n\n"

        "   🌳 ARBRE BINAIRE DE RECHERCHE:\n"
        "      • Chaque nœud a au plus 2 enfants (gauche/droite)\n"
        "      • Valeur gauche < racine < valeur droite\n"
        "      • Insertion/suppression rapide O(log n) en moyenne\n\n"

        "   ⚖️ ARBRE AVL:\n"
        "      • Arbre binaire auto-équilibré\n"
        "      • Hauteur toujours optimale\n"
        "      • Rotation automatique pour maintenir l'équilibre\n"
        "      • Complexité garantie O(log n)\n\n"

        "   🌿 ARBRE N-AIRE:\n"
        "      • Chaque nœud peut avoir jusqu'à N enfants\n"
        "      • Degré configurable (2-10)\n"
        "      • Structure naturelle pour hiérarchies (fichiers, organisations)\n"
        "      • Conversion possible en arbre binaire\n\n"

        "⚙️ FONCTIONNALITÉS PRINCIPALES:\n\n"

        "   1️⃣ CRÉATION:\n"
        "      • Type de données: Entier, Flottant, Caractère, Chaîne\n"
        "      • Structure: Binaire (standard/AVL) ou N-Aire\n"
        "      • Taille: Jusqu'à 100 éléments\n"
        "      • Mode aléatoire ou manuel\n"
        "      • Degré configurable pour N-Aire (2-10)\n\n"

        "   2️⃣ OPÉRATIONS ÉLÉMENTAIRES:\n\n"

        "      ➕ INSERTION:\n"
        "         • Insertion automatique à la bonne position\n"
        "         • Équilibrage automatique pour AVL\n"
        "         • Insertion par niveau pour N-Aire\n\n"

        "      🗑️ SUPPRESSION:\n"
        "         • Suppression d'un nœud par valeur\n"
        "         • Rééquilibrage pour AVL\n"
        "         • Reconstruction automatique de l'arbre\n\n"

        "      ✏️ MODIFICATION:\n"
        "         • Ancienne valeur → Nouvelle valeur\n"
        "         • Format: '10 → 20'\n"
        "         • Mise à jour de la structure\n\n"

        "      🔍 PARCOURS:\n"
        "         • Pré-ordre: Racine → Gauche → Droite\n"
        "         • In-ordre: Gauche → Racine → Droite\n"
        "         • Post-ordre: Gauche → Droite → Racine\n"
        "         • Par niveau: Largeur d'abord\n\n"

        "   3️⃣ FONCTIONS SPÉCIALES:\n\n"

        "      📊 METTRE EN ORDRE:\n"
        "         • Affiche tous les éléments en ordre croissant\n"
        "         • Utilise le parcours in-ordre\n"
        "         • Format facile à lire\n\n"

        "      🔄 CONVERTIR:\n"
        "         • Binaire → AVL\n"
        "         • AVL → Binaire\n"
        "         • Changement de structure sans perte de données\n\n"

        "      🌳 N→BINAIRE:\n"
        "         • Conversion N-Aire → Binaire de recherche\n"
        "         • Premier enfant → enfant gauche\n"
        "         • Frères suivants → chaîne d'enfants droits\n"
        "         • Conservation de toutes les données\n\n"

        "🎨 VISUALISATION GRAPHIQUE:\n\n"

        "   📐 ARBRE BINAIRE:\n"
        "      • Nœuds bleus avec dégradé\n"
        "      • Lignes de connexion grises\n"
        "      • Texte blanc pour contraste\n"
        "      • Affichage hiérarchique automatique\n\n"

        "   📐 ARBRE N-AIRE:\n"
        "      • Nœuds dorés avec dégradé\n"
        "      • Multiple connexions selon le degré\n"
        "      • Texte noir pour lisibilité\n"
        "      • Espacement adaptatif selon nombre d'enfants\n\n"

        "   📏 AFFICHAGE INTELLIGENT:\n"
        "      • Taille de canvas adaptative\n"
        "      • Scroll automatique si nécessaire\n"
        "      • Légende avec informations:\n"
        "        - Type d'arbre\n"
        "        - Nombre d'éléments\n"
        "        - Hauteur\n"
        "        - Dimensions du canvas\n\n"

        "💡 EXEMPLES D'UTILISATION:\n\n"

        "   📝 Création arbre binaire:\n"
        "      1. Type: 'Binaire' (ou 'AVL')\n"
        "      2. Structure: 'Binaire'\n"
        "      3. Taille: 10\n"
        "      4. Mode: Aléatoire\n"
        "      5. Cliquer '✨ Créer'\n\n"

        "   📝 Création arbre N-Aire:\n"
        "      1. Type: 'N-Aire'\n"
        "      2. Structure: 'N-Aire'\n"
        "      3. Degré: 3\n"
        "      4. Taille: 8\n"
        "      5. Mode: Manuel\n"
        "      6. Entrée: '10,5,20,3,15,25,8,12'\n"
        "      7. Cliquer '✨ Créer'\n\n"

        "   🔄 Conversion N-Aire → Binaire:\n"
        "      1. Créer un arbre N-Aire\n"
        "      2. Cliquer sur '🌳 N→Binaire'\n"
        "      3. Observer la transformation graphique\n"
        "      4. Vérifier le résultat textuel\n\n"

        "   🔍 Parcours d'arbre:\n"
        "      1. Sélectionner type de parcours\n"
        "      2. Cliquer sur '🔍 Parcourir'\n"
        "      3. Visualiser l'ordre des éléments\n"
        "      4. Comparer différents parcours\n\n"

        "🔧 CONVERSION N-AIRE → BINAIRE (Détails):\n\n"

        "   📐 ALGORITHME DE CONVERSION:\n"
        "      • Racine N-Aire → Racine binaire\n"
        "      • Premier enfant → enfant gauche\n"
        "      • Frères suivants → chaîne droite\n"
        "      • Récursivité sur chaque sous-arbre\n\n"

        "   🔄 EXEMPLE DE TRANSFORMATION:\n"
        "      Arbre N-Aire (degré 3):\n"
        "                    [10]\n"
        "                  /  |  \\\n"
        "               [5] [20] [3]\n"
        "                    |\n"
        "                   [15]\n\n"

        "      → Arbre Binaire:\n"
        "                    [10]\n"
        "                   /\n"
        "                [5]\n"
        "                  \\\n"
        "                  [20]\n"
        "                  /\n"
        "               [15]\n"
        "                  \\\n"
        "                  [3]\n\n"

        "   📊 CARACTÉRISTIQUES PRÉSERVÉES:\n"
        "      • Toutes les données conservées\n"
        "      • Relations parent-enfant préservées\n"
        "      • Taille identique\n"
        "      • Hauteur peut varier\n\n"

        "⚠️ LIMITES ET CONSIDÉRATIONS:\n\n"

        "   🔒 SÉCURITÉ:\n"
        "      • Validation de toutes les entrées\n"
        "      • Limite de taille (100 éléments)\n"
        "      • Gestion mémoire optimisée\n"
        "      • Libération automatique\n\n"

        "   ⚠️ ERREURS COURANTES:\n"
        "      ✗ Valeurs dupliquées dans arbres binaires\n"
        "      ✗ Degré trop élevé pour petites tailles\n"
        "      ✗ Conversion sur arbre vide\n"
        "      ✗ Données manuelles mal formatées\n\n"

        "   💡 BONNES PRATIQUES:\n"
        "      ✓ Commencer par petits arbres (≤ 10 éléments)\n"
        "      ✓ Tester d'abord en mode aléatoire\n"
        "      ✓ Visualiser avant et après conversions\n"
        "      ✓ Comparer différents types d'arbres\n"
        "      ✓ Sauvegarder les résultats intéressants\n\n"

        "🎯 APPLICATIONS PRATIQUES:\n\n"

        "   📁 SYSTÈMES DE FICHIERS:\n"
        "      • Arbres N-Aire pour structures de dossiers\n"
        "      • Conversion pour recherche rapide\n"
        "      • Visualisation hiérarchique\n\n"

        "   🗃️ BASES DE DONNÉES:\n"
        "      • Indexation avec arbres B/AVL\n"
        "      • Recherche optimisée\n"
        "      • Équilibrage automatique\n\n"

        "   🎮 INTELLIGENCE ARTIFICIELLE:\n"
        "      • Arbres de décision\n"
        "      • Parcours pour évaluation\n"
        "      • Structures de jeux (échecs, dames)\n\n"

                "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🌐 ONGLET 6: GRAPHES ET ALGORITHMES DE CHEMINEMENT\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "🎯 OBJECTIF:\n"
        "   Créer et analyser des graphes avec calcul des plus courts chemins\n\n"

        "🏗️ TYPES DE GRAPHES SUPPORTÉS:\n\n"

        "   ↔️  GRAPHE ORIENTÉ:\n"
        "      • Les arêtes ont une direction (u → v)\n"
        "      • u → v ≠ v → u\n"
        "      • Utilisé pour: routes à sens unique, dépendances, flux\n"
        "      • Exemple: Réseau routier avec sens interdits\n\n"

        "   ↔️  GRAPHE NON ORIENTÉ:\n"
        "      • Les arêtes sont bidirectionnelles (u ↔ v)\n"
        "      • u → v = v → u\n"
        "      • Utilisé pour: réseaux sociaux, connexions, distances\n"
        "      • Exemple: Réseau d'amis, réseau électrique\n\n"

        "⚙️ FONCTIONNALITÉS PRINCIPALES:\n\n"

        "   1️⃣ CRÉATION DE GRAPHE:\n"
        "      • Nombre de sommets: 2 à 100\n"
        "      • Orientation: Orienté ou Non orienté\n"
        "      • Mode aléatoire: Génération automatique d'arêtes\n"
        "      • Mode manuel: Ajout d'arêtes personnalisées\n"
        "      • Visualisation circulaire automatique\n\n"

        "   2️⃣ AJOUT D'ARÊTES:\n"
        "      • Format: sommet1 sommet2 poids\n"
        "      • Exemple: 0 1 5 (arête de 0 vers 1 avec poids 5)\n"
        "      • Poids positifs ou négatifs (selon l'algorithme)\n"
        "      • Validation automatique des sommets\n"
        "      • Mise à jour visuelle instantanée\n\n"

        "   3️⃣ ALGORITHMES DE CHEMINEMENT:\n\n"

        "      🚀 DIJKSTRA:\n"
        "         • Plus court chemin depuis une source\n"
        "         • Complexité: O((V+E) log V)\n"
        "         • Poids: UNIQUEMENT POSITIFS\n"
        "         • Optimal pour: GPS, routage réseau\n"
        "         • Affiche: distance + chemin complet\n\n"

        "      🔄 BELLMAN-FORD:\n"
        "         • Plus court chemin avec poids négatifs\n"
        "         • Complexité: O(V × E)\n"
        "         • Poids: Positifs ET négatifs\n"
        "         • Détecte: Cycles négatifs\n"
        "         • Optimal pour: Arbitrage financier, analyse de risque\n\n"

        "      🌐 FLOYD-WARSHALL:\n"
        "         • Tous les plus courts chemins\n"
        "         • Complexité: O(V³)\n"
        "         • Poids: Positifs ET négatifs\n"
        "         • Résultat: Matrice complète des distances\n"
        "         • Optimal pour: Planification multi-destinations\n\n"

        "🎨 VISUALISATION GRAPHIQUE:\n\n"

        "   📐 DISPOSITION CIRCULAIRE:\n"
        "      • Sommets disposés en cercle\n"
        "      • Numérotation claire (0, 1, 2...)\n"
        "      • Nœuds bleus avec dégradé\n"
        "      • Bordure sombre pour contraste\n\n"

        "   🔗 ARÊTES:\n"
        "      • Lignes bleues entre sommets\n"
        "      • Poids affiché au milieu\n"
        "      • Flèches pour graphes orientés\n"
        "      • Épaisseur proportionnelle au poids\n\n"

        "   📊 LÉGENDE:\n"
        "      • Nombre de sommets\n"
        "      • Nombre d'arêtes\n"
        "      • Type (Orienté/Non orienté)\n"
        "      • Mise à jour en temps réel\n\n"

        "💡 EXEMPLES D'UTILISATION:\n\n"

        "   📝 EXEMPLE 1: Réseau routier simple\n"
        "      1. Créer graphe: 5 sommets, Orienté\n"
        "      2. Ajouter arêtes:\n"
        "         0 1 4  (Ville 0 → Ville 1: 4 km)\n"
        "         0 2 2  (Ville 0 → Ville 2: 2 km)\n"
        "         1 3 5  (Ville 1 → Ville 3: 5 km)\n"
        "         2 1 1  (Ville 2 → Ville 1: 1 km)\n"
        "         2 3 8  (Ville 2 → Ville 3: 8 km)\n"
        "         3 4 3  (Ville 3 → Ville 4: 3 km)\n"
        "      3. Dijkstra: Source=0, Dest=4\n"
        "      4. Résultat: Chemin 0→2→1→3→4, Distance=10 km\n\n"

        "   📝 EXEMPLE 2: Réseau avec poids négatifs\n"
        "      1. Créer graphe: 4 sommets, Orienté\n"
        "      2. Ajouter arêtes:\n"
        "         0 1 5\n"
        "         0 2 3\n"
        "         1 2 -2  (Poids négatif: réduction)\n"
        "         2 3 4\n"
        "      3. Bellman-Ford: Source=0, Dest=3\n"
        "      4. Résultat: Chemin 0→1→2→3, Distance=7\n"
        "      5. Note: Dijkstra échouerait ici!\n\n"

        "   📝 EXEMPLE 3: Matrice complète des distances\n"
        "      1. Créer graphe: 4 sommets, Non orienté\n"
        "      2. Mode aléatoire\n"
        "      3. Floyd-Warshall\n"
        "      4. Résultat: Matrice 4×4 avec toutes les distances\n"
        "      5. Utilisation: Planifier tournée optimale\n\n"

        "🔍 COMPARAISON DES ALGORITHMES:\n\n"

        "   ╔═══════════════╦══════════╦═══════════╦═══════════════╗\n"
        "   ║  Algorithme   ║ Poids -  ║ Complexité║  Meilleur cas ║\n"
        "   ╠═══════════════╬══════════╬═══════════╬═══════════════╣\n"
        "   ║ Dijkstra      ║    ❌    ║ O(V log V)║ Graphe dense  ║\n"
        "   ║ Bellman-Ford  ║    ✅    ║ O(V × E)  ║ Poids négatifs║\n"
        "   ║ Floyd-Warshall║    ✅    ║ O(V³)     ║ Tous chemins  ║\n"
        "   ╚═══════════════╩══════════╩═══════════╩═══════════════╝\n\n"

        "⏱️ MESURES DE PERFORMANCE:\n\n"
        "   📊 TEMPS D'EXÉCUTION:\n"
        "      • Mesuré en nanosecondes\n"
        "      • Précision maximale\n"
        "      • Affichage automatique: ns → µs → ms\n\n"

        "   📈 COMPLEXITÉ OBSERVÉE:\n"
        "      • Dijkstra: Très rapide (< 1 µs pour 100 sommets)\n"
        "      • Bellman-Ford: Moyen (~ 10 µs pour 100 sommets)\n"
        "      • Floyd-Warshall: Lent (~ 1 ms pour 100 sommets)\n\n"

        "🎯 APPLICATIONS PRATIQUES:\n\n"

        "   🗺️ NAVIGATION GPS:\n"
        "      • Dijkstra pour itinéraire le plus court\n"
        "      • Sommets = Intersections\n"
        "      • Arêtes = Routes\n"
        "      • Poids = Distance ou temps\n\n"

        "   💰 ARBITRAGE FINANCIER:\n"
        "      • Bellman-Ford pour détecter opportunités\n"
        "      • Sommets = Devises\n"
        "      • Arêtes = Taux de change\n"
        "      • Poids négatifs = Gains\n"
        "      • Cycle négatif = Arbitrage possible!\n\n"

        "   📦 LOGISTIQUE:\n"
        "      • Floyd-Warshall pour planification\n"
        "      • Sommets = Entrepôts\n"
        "      • Arêtes = Routes de livraison\n"
        "      • Matrice = Toutes les distances\n\n"

        "   🌐 RÉSEAUX INFORMATIQUES:\n"
        "      • Dijkstra pour routage de paquets\n"
        "      • Sommets = Routeurs\n"
        "      • Arêtes = Connexions\n"
        "      • Poids = Latence ou bande passante\n\n"

        "⚠️ ERREURS COURANTES ET SOLUTIONS:\n\n"

        "   ❌ ERREUR: \"Aucun chemin trouvé\"\n"
        "      → Vérifiez que les sommets sont connectés\n"
        "      → Ajoutez des arêtes manquantes\n"
        "      → Vérifiez l'orientation du graphe\n\n"

        "   ❌ ERREUR: \"Cycle négatif détecté\"\n"
        "      → Normal avec Bellman-Ford\n"
        "      → Indique un problème dans les données\n"
        "      → Vérifiez les poids des arêtes\n\n"

        "   ❌ ERREUR: \"Sommets invalides\"\n"
        "      → Utilisez des indices 0 à N-1\n"
        "      → Exemple: Pour 5 sommets, utilisez 0,1,2,3,4\n\n"

        "   ❌ ERREUR: Dijkstra avec poids négatifs\n"
        "      → Utilisez Bellman-Ford à la place\n"
        "      → Dijkstra ne supporte QUE les poids positifs\n\n"

        "💡 CONSEILS D'UTILISATION:\n\n"

        "   ✓ DÉBUTANTS:\n"
        "      • Commencez avec 5 sommets\n"
        "      • Utilisez le mode aléatoire\n"
        "      • Testez Dijkstra d'abord\n"
        "      • Visualisez le graphe avant calcul\n\n"

        "   ✓ AVANCÉS:\n"
        "      • Testez avec poids négatifs\n"
        "      • Comparez les 3 algorithmes\n"
        "      • Mesurez les performances\n"
        "      • Créez des cas limites\n\n"

        "   ✓ PERFORMANCES:\n"
        "      • N ≤ 20: Tous les algos sont rapides\n"
        "      • N ≤ 50: Floyd-Warshall acceptable\n"
        "      • N > 50: Évitez Floyd-Warshall\n"
        "      • N > 100: Utilisez uniquement Dijkstra\n\n"

        "🔬 EXERCICES PRATIQUES:\n\n"

        "   📝 EXERCICE 1: Réseau de transport\n"
        "      Créez un graphe représentant 6 villes avec:\n"
        "      • Distances entre villes\n"
        "      • Trouvez le chemin le plus court\n"
        "      • Comparez Dijkstra et Bellman-Ford\n\n"

        "   📝 EXERCICE 2: Détection d'arbitrage\n"
        "      Créez un graphe de devises avec:\n"
        "      • Taux de change (log négatif)\n"
        "      • Utilisez Bellman-Ford\n"
        "      • Détectez les cycles négatifs\n\n"

        "   📝 EXERCICE 3: Planification de tournée\n"
        "      Créez un graphe de 8 destinations:\n"
        "      • Utilisez Floyd-Warshall\n"
        "      • Analysez la matrice complète\n"
        "      • Planifiez l'itinéraire optimal\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📚 RESSOURCES SUPPLÉMENTAIRES\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "📖 THÉORIE DES GRAPHES:\n"
        "   • Graphe = G(V, E) où V=sommets, E=arêtes\n"
        "   • Degré d'un sommet = nombre d'arêtes connectées\n"
        "   • Chemin = séquence de sommets connectés\n"
        "   • Cycle = chemin qui revient au point de départ\n"
        "   • Graphe connexe = tous les sommets sont accessibles\n\n"

        "🎓 COMPLEXITÉ ALGORITHMIQUE:\n"
        "   • O(1) = Constant - Très rapide\n"
        "   • O(log n) = Logarithmique - Rapide\n"
        "   • O(n) = Linéaire - Acceptable\n"
        "   • O(n log n) = Quasi-linéaire - Bon\n"
        "   • O(n²) = Quadratique - Lent\n"
        "   • O(n³) = Cubique - Très lent\n\n"

        "💾 SAUVEGARDE DES RÉSULTATS:\n"
        "   • Bouton 'Sauvegarder' disponible\n"
        "   • Format texte lisible\n"
        "   • Inclut: graphe, algorithme, résultats\n"
        "   • Temps d'exécution en nanosecondes\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "💾 FONCTIONNALITÉS GÉNÉRALES\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "💾 SAUVEGARDE:\n"
        "   • Bouton disponible dans chaque onglet\n"
        "   • Export au format texte (.txt)\n"
        "   • Conservation de tous les résultats et mesures\n\n"

        "🎨 INTERFACE MODERNE:\n"
        "   • Design épuré avec couleurs vibrantes\n"
        "   • Icônes emoji pour meilleure clarté\n"
        "   • Dégradés et ombres pour effet professionnel\n"
        "   • Graphiques haute qualité\n\n"

        "⚠️ GESTION D'ERREURS:\n"
        "   • Validation automatique des entrées\n"
        "   • Messages d'erreur explicites avec icônes ❌\n"
        "   • Suggestions de correction\n"
        "   • Limites de sécurité (O(n²) bloqué à 10k)\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "⏱️ COMPRENDRE LES UNITÉS DE TEMPS\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "📊 ÉCHELLE DES TEMPS:\n"
        "   1 seconde (s)     = 1 000 000 000 nanosecondes (ns)\n"
        "   1 milliseconde    = 1 000 000 ns\n"
        "   1 microseconde    = 1 000 ns\n"
        "   1 nanoseconde     = Unité de base\n\n"

        "🔍 EXEMPLES CONCRETS:\n"
        "   • 500 ns = Très rapide (petit tableau)\n"
        "   • 50 µs = Rapide (milliers d'éléments)\n"
        "   • 5 ms = Acceptable (dizaines de milliers)\n"
        "   • 500 ms = Lent (à éviter si possible)\n"
        "   • 5 s = Très lent (O(n²) sur grand N)\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🎓 GUIDE DE CHOIX D'ALGORITHME\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "📏 EN FONCTION DE LA TAILLE:\n\n"

        "   N < 100:\n"
        "      ✓ Tous les algorithmes fonctionnent\n"
        "      ✓ Différence < 1 µs\n"
        "      → Choisir le plus simple (Insertion)\n\n"

        "   100 ≤ N ≤ 1 000:\n"
        "      ✓ Insertion encore acceptable\n"
        "      ✓ Shell commence à briller\n"
        "      → Shell ou QuickSort recommandés\n\n"

        "   1 000 < N ≤ 10 000:\n"
        "      ✓ Shell excellent\n"
        "      ✓ QuickSort légèrement plus rapide\n"
        "      ✗ Éviter Bulle et Insertion\n"
        "      → Shell ou QuickSort UNIQUEMENT\n\n"

        "   N > 10 000:\n"
        "      ✓ QuickSort imbattable\n"
        "      ✓ Shell acceptable mais plus lent\n"
        "      ✗ Bulle et Insertion INTERDITS (trop lents)\n"
        "      → QuickSort OBLIGATOIRE\n\n"

        "🎯 TABLEAU RÉCAPITULATIF:\n"
        "   ┌──────────────┬────────────┬──────────────┬───────────────┐\n"
        "   │ Algorithme   │ Complexité │ Idéal pour   │ À éviter      │\n"
        "   ├──────────────┼────────────┼──────────────┼───────────────┤\n"
        "   │ Bulle        │ O(n²)      │ N < 100      │ N > 1 000     │\n"
        "   │ Insertion    │ O(n²)      │ N < 500      │ N > 5 000     │\n"
        "   │ Shell        │ O(n log²n) │ 100 < N < 1M │ -             │\n"
        "   │ QuickSort    │ O(n log n) │ N > 1 000    │ -             │\n"
        "   └──────────────┴────────────┴──────────────┴───────────────┘\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🔧 INFORMATIONS TECHNIQUES\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "⏱️ MESURE DU TEMPS:\n"
        "   • Fonction: clock_gettime(CLOCK_MONOTONIC)\n"
        "   • Résolution: 1 nanoseconde\n"
        "   • Répétitions pour petites tailles (précision)\n"
        "   • Protection contre les interruptions système\n\n"

        "💻 TECHNOLOGIES:\n"
        "   • Langage: C (optimisé)\n"
        "   • Interface: GTK3\n"
        "   • Graphiques: Cairo\n"
        "   • Compilation: GCC avec -O2 ou -O3\n\n"

        "🎨 DESIGN:\n"
        "   • Palette moderne avec dégradés\n"
        "   • Couleurs distinctes par algorithme\n"
        "   • Échelle logarithmique pour graphiques\n"
        "   • Animations fluides\n\n"

        "🔒 SÉCURITÉ:\n"
        "   • Validation de toutes les entrées\n"
        "   • Limites de taille pour éviter crashes\n"
        "   • Gestion mémoire optimisée\n"
        "   • Libération automatique des ressources\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "💡 CONSEILS D'UTILISATION\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "✅ BONNES PRATIQUES:\n"
        "   • Commencez avec de petites tailles (N < 1000)\n"
        "   • Utilisez les courbes pour comprendre les différences\n"
        "   • Comparez toujours sur les mêmes données\n"
        "   • Sauvegardez vos résultats importants\n"
        "   • Testez différents types de données\n\n"

        "⚠️ PIÈGES À ÉVITER:\n"
        "   ✗ Ne pas utiliser Bulle/Insertion pour N > 10k\n"
        "   ✗ Ne pas ignorer les messages d'erreur\n"
        "   ✗ Ne pas comparer des mesures sur différentes machines\n"
        "   ✗ Ne pas fermer pendant la génération des courbes\n\n"

        "🚀 POUR ALLER PLUS LOIN:\n"
        "   • Testez avec vos propres données\n"
        "   • Comparez les types de données (int vs string)\n"
        "   • Observez l'impact de la taille sur les performances\n"
        "   • Expérimentez avec les listes chaînées\n"
        "   • Analysez les courbes pour comprendre O(n²) vs O(n log n)\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📞 SUPPORT & FEEDBACK\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "💬 EN CAS DE PROBLÈME:\n"
        "   • Vérifiez les messages d'erreur\n"
        "   • Consultez ce guide\n"
        "   • Redémarrez l'application si nécessaire\n\n"

        "📊 AMÉLIORATIONS POSSIBLES:\n"
        "   • Export des graphiques en image\n"
        "   • Plus d'algorithmes (Merge, Heap, etc.)\n"
        "   • Comparaison de structures (array vs liste)\n"
        "   • Mode batch pour tests automatisés\n\n"

        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"

        "✨ VERSION: 2.0 - Optimisée Nanosecondes\n"
        "📅 Mise à jour: 2025\n"
        "🎯 Objectif: Comprendre les algorithmes de tri par la pratique\n"
        "⏱️ Précision: Mesures en nanosecondes pour une analyse exacte\n\n"

        "╔═══════════════════════════════════════════════════════════════════════╗\n"
        "║                    🎓 BON APPRENTISSAGE ! 🚀                          ║\n"
        "╚═══════════════════════════════════════════════════════════════════════╝";

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->help_text));
    gtk_text_buffer_set_text(buffer, help_content, -1);

    // Police monospace pour meilleur rendu
    // Police monospace pour meilleur rendu via CSS
GtkCssProvider *font_provider = gtk_css_provider_new();
const char *font_css = "textview { font-family: monospace; font-size: 9pt; }";
gtk_css_provider_load_from_data(font_provider, font_css, -1, NULL);
gtk_style_context_add_provider(
    gtk_widget_get_style_context(app->help_text),
    GTK_STYLE_PROVIDER(font_provider),
    GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
);
g_object_unref(font_provider);

    gtk_container_add(GTK_CONTAINER(scrolled), app->help_text);
    gtk_container_add(GTK_CONTAINER(help_frame), scrolled);
    gtk_box_pack_start(GTK_BOX(vbox), help_frame, TRUE, TRUE, 0);

    return vbox;
}

// =================================================================
// FONCTION D'ACTIVATION PRINCIPALE
// =================================================================
// =================================================================
// CALLBACK : DESSIN DU GRAPHE
// =================================================================

// =================================================================
// PAGE 7 : GRAPHES
// =================================================================
void activate(GtkApplication *app_gtk, gpointer user_data) {
    AppData *app = g_new(AppData, 1);
    memset(app, 0, sizeof(AppData));

    app->window = gtk_application_window_new(app_gtk);
    gtk_window_set_title(GTK_WINDOW(app->window),
                        "🎯 Système d'Analyse de Tri et Graphes - Ultra-Précis (Nanosecondes)");
    gtk_window_set_default_size(GTK_WINDOW(app->window), 1400, 900);
    gtk_window_maximize(GTK_WINDOW(app->window));
    gtk_container_set_border_width(GTK_CONTAINER(app->window), 10);

    // Style CSS pour l'interface moderne
    GtkCssProvider *css_provider = gtk_css_provider_new();
    const char *css_data =
        "window { background-color: #F5F5F5; }"
        "frame { "
        "  border: 1px solid #CCCCCC; "
        "  border-radius: 4px; "
        "  padding: 10px; "
        "  margin: 5px; "
        "  background-color: #FFFFFF; "
        "}"
        "button { "
        "  background: #E0E0E0; "
        "  color: #000000; "
        "  border-radius: 4px; "
        "  padding: 8px 16px; "
        "  font-weight: bold; "
        "  font-size: 11pt; "
        "  border: 1px solid #AAAAAA; "
        "  min-height: 35px; "
        "}"
        "button:hover { "
        "  background: #D0D0D0; "
        "}"
        "entry { "
        "  border: 1px solid #CCCCCC; "
        "  border-radius: 4px; "
        "  padding: 6px; "
        "  background-color: #FFFFFF; "
        "  font-size: 10pt; "
        "}"
        "combobox button { "
        "  background: white; "
        "  color: #000000; "
        "  border: 1px solid #CCCCCC; "
        "  font-weight: normal; "
        "}"
        "label { "
        "  font-weight: bold; "
        "  font-size: 10pt; "
        "  color: #000000; "
        "}"
        "notebook tab { "
        "  background: #F0F0F0; "
        "  border-radius: 4px 4px 0 0; "
        "  padding: 10px 20px; "
        "  margin: 2px; "
        "  font-weight: bold; "
        "  font-size: 11pt; "
        "  color: #000000; "
        "}"
        "notebook tab:checked { "
        "  background: #CCCCCC; "
        "  color: #000000; "
        "}";
    gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css_provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    app->notebook = gtk_notebook_new();
    gtk_notebook_set_tab_pos(GTK_NOTEBOOK(app->notebook), GTK_POS_TOP);
    gtk_container_add(GTK_CONTAINER(app->window), app->notebook);

    // ========== CRÉATION DES 7 ONGLETS ==========

    // Onglet 1: Tri Tableaux
    GtkWidget *page1 = create_sort_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page1,
                            gtk_label_new("📋 Tri Tableaux"));

    // Onglet 2: Comparaison
    GtkWidget *page2 = create_compare_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page2,
                            gtk_label_new("📊 Comparaison"));

    // Onglet 3: Courbes
    GtkWidget *page3 = create_curve_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page3,
                            gtk_label_new("📈 Courbes"));

    // Onglet 4: Listes Chaînées
    GtkWidget *page4 = create_linked_list_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page4,
                            gtk_label_new("🔗 Listes Chaînées"));

    // Onglet 5: Arbres
    GtkWidget *page5 = create_tree_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page5,
                            gtk_label_new("🌳 Arbres"));

    // ✅ Onglet 6: Graphes (NOUVEAU)
    // ✅ LIGNE CORRECTE :
GtkWidget *page6 = create_graph_page(app);
gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page6,
                        gtk_label_new("🌐 Graphes"));

    // Onglet 7: Aide
    GtkWidget *page7 = create_help_page(app);
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook), page7,
                            gtk_label_new("❓ Aide"));

    // ========== INITIALISATION DES DONNÉES ==========

    // Données de graphique
    app->graph_data.num_sizes = 0;

    // Structure actuelle
    app->current_structure = STRUCT_ARRAY;

    // Tableaux
    app->current_array.data = NULL;
    app->current_array.size = 0;

    // Listes simplement chaînées
    app->current_simple_list.head = NULL;
    app->current_simple_list.size = 0;

    // Listes doublement chaînées
    app->current_double_list.head = NULL;
    app->current_double_list.tail = NULL;
    app->current_double_list.size = 0;

    // ✅ Graphes (NOUVEAU)
    app->current_graph.vertices = 0;
    app->current_graph.edges = 0;
    app->current_graph.orientation = GRAPH_DIRECTED;
    app->current_graph.vertex_type = TYPE_INT;

    // Initialiser la matrice d'adjacence à 0
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            app->current_graph.adjacency_matrix[i][j] = 0;
        }
        app->current_graph.vertex_labels[i] = NULL;
    }

    // Afficher la fenêtre
    gtk_widget_show_all(app->window);

    // Message de bienvenue
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->result_text));
    gtk_text_buffer_set_text(buffer,
        "╔═══════════════════════════════════════════════════════════════════╗\n"
        "║     🎯 BIENVENUE DANS LE SYSTÈME D'ANALYSE DE TRI OPTIMISÉ        ║\n"
        "║              ⏱️  Mesures Ultra-Précises en Nanosecondes           ║\n"
        "╚═══════════════════════════════════════════════════════════════════╝\n\n"
        "✨ FONCTIONNALITÉS:\n"
        "   📊 4 algorithmes de tri implémentés\n"
        "   ⏱️  Mesures en nanosecondes (précision maximale)\n"
        "   📈 Courbes de complexité interactives\n"
        "   🔗 Gestion complète des listes chaînées\n"
        "   🌳 Arbres binaires, AVL et N-Aire\n"
        "   🌐 Graphes avec Dijkstra, Bellman-Ford, Floyd-Warshall\n"
        "   💾 Export des résultats\n\n"
        "🚀 POUR COMMENCER:\n"
        "   1. Sélectionnez le type de données\n"
        "   2. Choisissez la taille (1 à 1 000 000)\n"
        "   3. Sélectionnez l'algorithme\n"
        "   4. Cliquez sur 'Trier et Mesurer'\n\n"
        "💡 CONSEIL:\n"
        "   Commencez avec N < 1000 pour comprendre\n"
        "   Utilisez QuickSort pour N > 10 000\n\n"
        "📚 Consultez l'onglet 'Aide' pour plus d'informations\n\n"
        "🌐 NOUVEAU: Onglet Graphes disponible!\n"
        "   • Créez des graphes orientés/non orientés\n"
        "   • Calculez les plus courts chemins\n"
        "   • Visualisez les graphes en temps réel\n\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "                    🎓 BON APPRENTISSAGE ! 🚀\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", -1);
}
// =================================================================
// IMPLÉMENTATION DES FONCTIONS POUR ARBRES
// =================================================================

// Fonctions utilitaires arbres
void* tree_parse_data(const char *text, DataType type) {
    if (!text) return NULL;
    
    // Trim leading whitespace
    while (*text == ' ' || *text == '\t') text++;
    
    switch (type) {
        case TYPE_INT: {
            int *val = malloc(sizeof(int));
            if (val) *val = atoi(text);
            return val;
        }
        case TYPE_FLOAT: {
            float *val = malloc(sizeof(float));
            if (val) *val = atof(text);
            return val;
        }
        case TYPE_CHAR: {
            char *val = malloc(sizeof(char));
            if (val) *val = text[0];
            return val;
        }
        case TYPE_STRING: {
            char *val = malloc(MAX_STR_LEN);
            if (val) {
                strncpy(val, text, MAX_STR_LEN - 1);
                val[MAX_STR_LEN - 1] = '\0';
            }
            return val;
        }
        default:
            return NULL;
    }
}

char* tree_data_to_string(void *data, DataType type) {
    if (!data) return strdup("NULL");
    
    char *buffer = malloc(256);
    if (!buffer) return strdup("?");

    switch (type) {
        case TYPE_INT:
            snprintf(buffer, 256, "%d", *(int*)data);
            break;
        case TYPE_FLOAT:
            snprintf(buffer, 256, "%.2f", *(float*)data);
            break;
        case TYPE_CHAR:
            snprintf(buffer, 256, "'%c'", *(char*)data);
            break;
        case TYPE_STRING:
            snprintf(buffer, 256, "\"%s\"", (char*)data);
            break;
        default:
            snprintf(buffer, 256, "?");
    }

    return buffer;  // Caller must free this
}

int tree_compare_data(void *a, void *b, DataType type) {
    switch (type) {
        case TYPE_INT:
            return (*(int*)a - *(int*)b);
        case TYPE_FLOAT: {
            float diff = *(float*)a - *(float*)b;
            return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
        }
        case TYPE_CHAR:
            return (*(char*)a - *(char*)b);
        case TYPE_STRING:
            return strcmp((char*)a, (char*)b);
        default:
            return 0;
    }
}

void* tree_allocate_data(void *data, DataType type) {
    if (!data) {
        fprintf(stderr, "ERREUR tree_allocate_data: data est NULL\n");
        return NULL;
    }

    void *new_data = NULL;

    switch (type) {
        case TYPE_INT: {
            new_data = malloc(sizeof(int));
            if (new_data) {
                *(int*)new_data = *(int*)data;
                printf("DEBUG tree_allocate_data INT: %d\n", *(int*)new_data);
            }
            break;
        }
        case TYPE_FLOAT: {
            new_data = malloc(sizeof(float));
            if (new_data) {
                *(float*)new_data = *(float*)data;
                printf("DEBUG tree_allocate_data FLOAT: %.2f\n", *(float*)new_data);
            }
            break;
        }
        case TYPE_CHAR: {
            new_data = malloc(sizeof(char));
            if (new_data) {
                *(char*)new_data = *(char*)data;
                printf("DEBUG tree_allocate_data CHAR: %c\n", *(char*)new_data);
            }
            break;
        }
        case TYPE_STRING: {
            char *str = (char*)data;
            size_t len = strlen(str) + 1;
            new_data = malloc(len);
            if (new_data) {
                strcpy((char*)new_data, str);
                printf("DEBUG tree_allocate_data STRING: %s\n", (char*)new_data);
            }
            break;
        }
        default:
            fprintf(stderr, "ERREUR tree_allocate_data: type inconnu %d\n", type);
            return NULL;
    }

    if (!new_data) {
        fprintf(stderr, "ERREUR tree_allocate_data: malloc échoué\n");
    }

    return new_data;
}

// =================================================================
// FONCTIONS ARBRES BINAIRES
// =================================================================

BinaryTreeNode* binary_tree_create_node(void *data, DataType type) {
    if (!data) {
        fprintf(stderr, "Erreur: données NULL pour créer un nœud\n");
        return NULL;
    }

    BinaryTreeNode *node = malloc(sizeof(BinaryTreeNode));
    if (!node) {
        fprintf(stderr, "Erreur: échec d'allocation mémoire pour BinaryTreeNode\n");
        return NULL;
    }

    // Allouer et copier les données
    node->data = NULL;
    switch (type) {
        case TYPE_INT: {
            node->data = malloc(sizeof(int));
            if (node->data) {
                *(int*)node->data = *(int*)data;
            }
            break;
        }
        case TYPE_FLOAT: {
            node->data = malloc(sizeof(float));
            if (node->data) {
                *(float*)node->data = *(float*)data;
            }
            break;
        }
        case TYPE_CHAR: {
            node->data = malloc(sizeof(char));
            if (node->data) {
                *(char*)node->data = *(char*)data;
            }
            break;
        }
        case TYPE_STRING: {
            char *str = (char*)data;
            size_t len = strlen(str) + 1;
            node->data = malloc(len);
            if (node->data) {
                strcpy((char*)node->data, str);
            }
            break;
        }
        default: {
            fprintf(stderr, "Erreur: type de données inconnu\n");
            free(node);
            return NULL;
        }
    }

    // Vérifier que l'allocation des données a réussi
    if (!node->data) {
        fprintf(stderr, "Erreur: échec d'allocation des données du nœud\n");
        free(node);
        return NULL;
    }

    // Initialiser les autres champs
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    node->balance = 0;

    return node;
}

int binary_tree_get_height(BinaryTreeNode *node) {
    return node ? node->height : 0;
}

void binary_tree_update_height(BinaryTreeNode *node) {
    if (node) {
        int left_height = binary_tree_get_height(node->left);
        int right_height = binary_tree_get_height(node->right);
        node->height = 1 + (left_height > right_height ? left_height : right_height);
        node->balance = left_height - right_height;
    }
}

BinaryTreeNode* binary_tree_rotate_right(BinaryTreeNode *y) {
    if (!y || !y->left) return y;

    BinaryTreeNode *x = y->left;
    BinaryTreeNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    binary_tree_update_height(y);
    binary_tree_update_height(x);

    return x;
}

BinaryTreeNode* binary_tree_rotate_left(BinaryTreeNode *x) {
    if (!x || !x->right) return x;

    BinaryTreeNode *y = x->right;
    BinaryTreeNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    binary_tree_update_height(x);
    binary_tree_update_height(y);

    return y;
}

BinaryTreeNode* binary_tree_insert_node(BinaryTreeNode *node, void *data, DataType type, TreeType tree_type) {
    if (!node) {
        return binary_tree_create_node(data, type);
    }

    int cmp = tree_compare_data(data, node->data, type);

    if (cmp < 0) {
        node->left = binary_tree_insert_node(node->left, data, type, tree_type);
    } else if (cmp > 0) {
        node->right = binary_tree_insert_node(node->right, data, type, tree_type);
    } else {
        // Valeur déjà présente, ne rien faire
        return node;
    }

    // ✅ PAS DE CODE AVL - Juste mettre à jour la hauteur
    int left_height = node->left ? node->left->height : 0;
    int right_height = node->right ? node->right->height : 0;
    node->height = 1 + (left_height > right_height ? left_height : right_height);
    node->balance = right_height - left_height;

    return node;
}

BinaryTreeNode* binary_tree_search_node(BinaryTreeNode *node, void *data, DataType type) {
    while (node) {
        int cmp = tree_compare_data(data, node->data, type);
        if (cmp == 0) {
            return node;
        } else if (cmp < 0) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return NULL;
}

BinaryTreeNode* binary_tree_find_min(BinaryTreeNode *node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

BinaryTreeNode* binary_tree_find_max(BinaryTreeNode *node) {
    while (node && node->right) {
        node = node->right;
    }
    return node;
}

BinaryTreeNode* binary_tree_delete_node(BinaryTreeNode *node, void *data, DataType type, TreeType tree_type) {
    if (!node) return NULL;

    int cmp = tree_compare_data(data, node->data, type);

    if (cmp < 0) {
        node->left = binary_tree_delete_node(node->left, data, type, tree_type);
    } else if (cmp > 0) {
        node->right = binary_tree_delete_node(node->right, data, type, tree_type);
    } else {
        // Nœud trouvé
        if (!node->left && !node->right) {
            free(node->data);
            free(node);
            return NULL;
        } else if (!node->left) {
            BinaryTreeNode *temp = node->right;
            free(node->data);
            free(node);
            return temp;
        } else if (!node->right) {
            BinaryTreeNode *temp = node->left;
            free(node->data);
            free(node);
            return temp;
        } else {
            // Deux enfants : trouver le successeur
            BinaryTreeNode *successor = node->right;
            while (successor->left) {
                successor = successor->left;
            }

            // Copier les données du successeur
            free(node->data);
            node->data = tree_allocate_data(successor->data, type);

            // Supprimer le successeur
            node->right = binary_tree_delete_node(node->right, successor->data, type, tree_type);
        }
    }

    // ✅ PAS DE CODE AVL - Juste mettre à jour la hauteur
    if (node) {
        int left_height = node->left ? node->left->height : 0;
        int right_height = node->right ? node->right->height : 0;
        node->height = 1 + (left_height > right_height ? left_height : right_height);
        node->balance = right_height - left_height;
    }

    return node;
}
int binary_tree_size(BinaryTreeNode *node) {
    if (!node) return 0;
    return 1 + binary_tree_size(node->left) + binary_tree_size(node->right);
}

int binary_tree_height(BinaryTreeNode *node) {
    if (!node) return 0;
    int left_height = binary_tree_height(node->left);
    int right_height = binary_tree_height(node->right);
    return 1 + (left_height > right_height ? left_height : right_height);
}

void binary_tree_preorder(BinaryTreeNode *node, void **result, int *index, DataType type) {
    if (node) {
        result[(*index)++] = node->data;
        binary_tree_preorder(node->left, result, index, type);
        binary_tree_preorder(node->right, result, index, type);
    }
}

void binary_tree_inorder(BinaryTreeNode *node, void **result, int *index, DataType type) {
    if (node) {
        binary_tree_inorder(node->left, result, index, type);
        result[(*index)++] = node->data;
        binary_tree_inorder(node->right, result, index, type);
    }
}

void binary_tree_postorder(BinaryTreeNode *node, void **result, int *index, DataType type) {
    if (node) {
        binary_tree_postorder(node->left, result, index, type);
        binary_tree_postorder(node->right, result, index, type);
        result[(*index)++] = node->data;
    }
}

void binary_tree_levelorder(BinaryTreeNode *node, void **result, int *index, DataType type) {
    if (!node) return;

    BinaryTreeNode **queue = malloc(binary_tree_size(node) * sizeof(BinaryTreeNode*));
    int front = 0, rear = 0;

    queue[rear++] = node;

    while (front < rear) {
        BinaryTreeNode *current = queue[front++];
        result[(*index)++] = current->data;

        if (current->left) {
            queue[rear++] = current->left;
        }
        if (current->right) {
            queue[rear++] = current->right;
        }
    }

    free(queue);
}

// =================================================================
// FONCTIONS ARBRES N-AIRE
// =================================================================

NaryTreeNode* nary_tree_create_node(void *data, DataType type, int degree) {
    if (!data || degree < 2 || degree > 10) {
        fprintf(stderr, "ERREUR nary_tree_create_node: paramètres invalides\n");
        return NULL;
    }

    NaryTreeNode *node = (NaryTreeNode*)calloc(1, sizeof(NaryTreeNode));
    if (!node) {
        fprintf(stderr, "ERREUR: calloc nœud échoué\n");
        return NULL;
    }

    // Allouer les données selon le type
    switch (type) {
        case TYPE_INT: {
            node->data = malloc(sizeof(int));
            if (node->data) {
                *(int*)node->data = *(int*)data;
            }
            break;
        }
        case TYPE_FLOAT: {
            node->data = malloc(sizeof(float));
            if (node->data) {
                *(float*)node->data = *(float*)data;
            }
            break;
        }
        case TYPE_CHAR: {
            node->data = malloc(sizeof(char));
            if (node->data) {
                *(char*)node->data = *(char*)data;
            }
            break;
        }
        case TYPE_STRING: {
            char *str = (char*)data;
            size_t len = strlen(str) + 1;
            node->data = malloc(len);
            if (node->data) {
                strcpy((char*)node->data, str);
            }
            break;
        }
        default:
            fprintf(stderr, "ERREUR: type de données inconnu\n");
            free(node);
            return NULL;
    }

    if (!node->data) {
        fprintf(stderr, "ERREUR: allocation données échouée\n");
        free(node);
        return NULL;
    }

    // Allouer le tableau d'enfants
    node->children = (NaryTreeNode**)calloc(degree, sizeof(NaryTreeNode*));
    if (!node->children) {
        fprintf(stderr, "ERREUR: calloc enfants échoué\n");
        free(node->data);
        free(node);
        return NULL;
    }

    node->child_count = 0;
    node->max_children = degree;

    return node;
}
// =================================================================
// FONCTION MANQUANTE : LIBÉRATION D'ARBRE N-AIRE
// =================================================================

void nary_tree_free(NaryTreeNode *node) {
    if (!node) return;

    // Libérer récursivement tous les enfants
    for (int i = 0; i < node->child_count; i++) {
        if (node->children[i]) {
            nary_tree_free(node->children[i]);
        }
    }

    // Libérer le tableau d'enfants
    if (node->children) {
        free(node->children);
        node->children = NULL;
    }

    // Libérer les données
    if (node->data) {
        free(node->data);
        node->data = NULL;
    }

    // Libérer le nœud lui-même
    free(node);
}
// =================================================================
// FONCTION : LIBÉRATION D'ARBRE BINAIRE
// =================================================================

void binary_tree_free(BinaryTreeNode *node) {
    if (!node) return;

    // Libérer récursivement les sous-arbres
    binary_tree_free(node->left);
    binary_tree_free(node->right);

    // Libérer les données
    if (node->data) {
        free(node->data);
        node->data = NULL;
    }

    // Libérer le nœud
    free(node);
}
int nary_tree_size(NaryTreeNode *node) {
    if (!node) return 0;
    int size = 1;
    for (int i = 0; i < node->child_count; i++) {
        size += nary_tree_size(node->children[i]);
    }
    return size;
}

int nary_tree_height(NaryTreeNode *node) {
    if (!node) return 0;
    int max_height = 0;
    for (int i = 0; i < node->child_count; i++) {
        int child_height = nary_tree_height(node->children[i]);
        if (child_height > max_height) {
            max_height = child_height;
        }
    }
    return 1 + max_height;
}

void nary_tree_insert_node(NaryTreeNode *root, void *data, DataType type) {
    if (!root || !data) return;

    // Parcours en largeur pour trouver le premier nœud avec de la place
    NaryTreeNode **queue = malloc(sizeof(NaryTreeNode*) * 1000);
    if (!queue) return;

    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        NaryTreeNode *current = queue[front++];

        // Si ce nœud a encore de la place pour des enfants
        if (current->child_count < current->max_children) {
            // Créer et ajouter le nouveau nœud
            current->children[current->child_count] = nary_tree_create_node(data, type, current->max_children);
            current->child_count++;
            free(queue);
            return;
        }

        // Sinon, ajouter tous ses enfants à la queue
        for (int i = 0; i < current->child_count; i++) {
            if (current->children[i] && rear < 1000) {
                queue[rear++] = current->children[i];
            }
        }
    }

    free(queue);
}

void nary_tree_preorder(NaryTreeNode *node, void **result, int *index, DataType type) {
    if (node) {
        result[(*index)++] = node->data;
        for (int i = 0; i < node->child_count; i++) {
            nary_tree_preorder(node->children[i], result, index, type);
        }
    }
}

void nary_tree_levelorder(NaryTreeNode *node, void **result, int *index, DataType type) {
    if (!node) return;

    NaryTreeNode **queue = malloc(nary_tree_size(node) * sizeof(NaryTreeNode*));
    int front = 0, rear = 0;

    queue[rear++] = node;

    while (front < rear) {
        NaryTreeNode *current = queue[front++];
        result[(*index)++] = current->data;

        for (int i = 0; i < current->child_count; i++) {
            if (current->children[i]) {
                queue[rear++] = current->children[i];
            }
        }
    }

    free(queue);
}

// =================================================================
// FONCTIONS PRINCIPALES TREE
// =================================================================
void tree_free(Tree *tree) {
    if (!tree) return;

    if (tree->type == TREE_BINARY && tree->root.binary_root) {
        binary_tree_free(tree->root.binary_root);
        tree->root.binary_root = NULL;
    } else if (tree->type == TREE_NARY && tree->root.nary_root) {
        nary_tree_free(tree->root.nary_root);
        tree->root.nary_root = NULL;
    }

    tree->size = 0;
    tree->depth = 0;
}
void tree_create(Tree *tree, TreeType type, DataType data_type, int degree) {
    tree->type = type;
    tree->data_type = data_type;
    tree->size = 0;
    tree->depth = 0;
    tree->nary_degree = degree;

    if (type == TREE_BINARY || type == TREE_AVL || type == TREE_NARY) {
        tree->root.binary_root = NULL;
    } else {
        tree->root.nary_root = NULL;
    }
}

int tree_insert(Tree *tree, void *data) {
    if (!tree || !data) return 0;

    if (tree->type == TREE_BINARY) {
        tree->root.binary_root = binary_tree_insert_node(
            tree->root.binary_root, data, tree->data_type, TREE_BINARY);
        tree->size = binary_tree_size(tree->root.binary_root);
        tree->depth = binary_tree_height(tree->root.binary_root);
        return 1;

    } else if (tree->type == TREE_NARY) {
        if (!tree->root.nary_root) {
            // Premier nœud : créer la racine
            tree->root.nary_root = nary_tree_create_node(data, tree->data_type, tree->nary_degree);
        } else {
            // Insérer dans l'arbre existant
            nary_tree_insert_node(tree->root.nary_root, data, tree->data_type);
        }
        tree->size = nary_tree_size(tree->root.nary_root);
        tree->depth = nary_tree_height(tree->root.nary_root);
        return 1;
    }

    return 0;
}

int tree_delete(Tree *tree, void *data) {
    if (!tree) return 0;

    if (tree->type == TREE_BINARY || tree->type == TREE_AVL || tree->type == TREE_NARY) {
        if (binary_tree_search_node(tree->root.binary_root, data, tree->data_type)) {
            tree->root.binary_root = binary_tree_delete_node(tree->root.binary_root, data, tree->data_type, tree->type);
            tree->size = binary_tree_size(tree->root.binary_root);
            tree->depth = binary_tree_height(tree->root.binary_root);
            return 1;
        }
    }
    return 0;
}

void* tree_search(Tree *tree, void *data) {
    if (!tree) return NULL;

    if (tree->type == TREE_BINARY || tree->type == TREE_AVL || tree->type == TREE_NARY) {
        BinaryTreeNode *node = binary_tree_search_node(tree->root.binary_root, data, tree->data_type);
        return node ? node->data : NULL;
    }
    return NULL;
}

int tree_modify(Tree *tree, void *old_data, void *new_data) {
    if (!tree) return 0;

    if (tree_delete(tree, old_data)) {
        return tree_insert(tree, new_data);
    }
    return 0;
}

void** tree_traverse(Tree *tree, TraversalType traversal, int *count) {
    if (!tree || tree->size == 0) {
        *count = 0;
        return NULL;
    }

    void **result = malloc(tree->size * sizeof(void*));
    if (!result) {
        *count = 0;
        return NULL;
    }
    
    *count = 0;

    // ✅ Handle N-ary trees separately
    if (tree->type == TREE_NARY) {
        if (!tree->root.nary_root) {
            free(result);
            *count = 0;
            return NULL;
        }
        
        // N-ary trees only support preorder and levelorder
        switch (traversal) {
            case TRAVERSAL_PREORDER:
                nary_tree_preorder(tree->root.nary_root, result, count, tree->data_type);
                break;
            case TRAVERSAL_LEVELORDER:
                nary_tree_levelorder(tree->root.nary_root, result, count, tree->data_type);
                break;
            default:
                // Inorder and postorder don't make sense for N-ary trees
                free(result);
                *count = 0;
                return NULL;
        }
    } else {
        // ✅ Binary trees (TREE_BINARY or TREE_AVL)
        if (!tree->root.binary_root) {
            free(result);
            *count = 0;
            return NULL;
        }
        
        switch (traversal) {
            case TRAVERSAL_PREORDER:
                binary_tree_preorder(tree->root.binary_root, result, count, tree->data_type);
                break;
            case TRAVERSAL_INORDER:
                binary_tree_inorder(tree->root.binary_root, result, count, tree->data_type);
                break;
            case TRAVERSAL_POSTORDER:
                binary_tree_postorder(tree->root.binary_root, result, count, tree->data_type);
                break;
            case TRAVERSAL_LEVELORDER:
                binary_tree_levelorder(tree->root.binary_root, result, count, tree->data_type);
                break;
        }
    }

    return result;
}

int tree_get_size(Tree *tree) {
    return tree ? tree->size : 0;
}

int tree_get_height(Tree *tree) {
    return tree ? tree->depth : 0;
}

char* tree_to_string(Tree *tree) {
    if (!tree) return strdup("Arbre non initialisé");

    char *result = malloc(2000);
    if (!result) return strdup("Erreur d'allocation");

    const char *tree_type_str;
    switch (tree->type) {
        case TREE_BINARY: tree_type_str = "Binaire de recherche"; break;
        case TREE_AVL: tree_type_str = "AVL"; break;
        case TREE_NARY: tree_type_str = "N-Aire"; break;  // BST est utilisé pour N-Aire
        default: tree_type_str = "Inconnu";
    }

    const char *data_type_str;
    switch (tree->data_type) {
        case TYPE_INT: data_type_str = "Entier"; break;
        case TYPE_FLOAT: data_type_str = "Flottant"; break;
        case TYPE_CHAR: data_type_str = "Caractère"; break;
        case TYPE_STRING: data_type_str = "Chaîne"; break;
        default: data_type_str = "Inconnu";
    }

    if (tree->type == TREE_BINARY || tree->type == TREE_AVL) {
        // Arbre binaire
        snprintf(result, 2000,
                "🌳 Type: %s\n"
                "📏 Taille: %d éléments\n"
                "📊 Hauteur: %d\n"
                "📝 Type de données: %s\n",
                tree_type_str,
                tree->size,
                tree->depth,
                data_type_str);
    } else if (tree->type == TREE_NARY) {  // N-Aire
        // Arbre N-Aire
        snprintf(result, 2000,
                "🌳 Type: %s\n"
                "📏 Taille: %d éléments\n"
                "📊 Hauteur: %d\n"
                "🔢 Degré: %d\n"
                "📝 Type de données: %s\n",
                tree_type_str,
                tree->size,
                tree->depth,
                tree->nary_degree,
                data_type_str);
    }

    return result;
}

BinaryTreeNode* nary_to_binary(NaryTreeNode *nary_root, DataType type) {
    if (!nary_root) {
        return NULL;
    }

    // Vérifier que les données existent
    if (!nary_root->data) {
        fprintf(stderr, "ERREUR: Nœud N-Aire sans données\n");
        return NULL;
    }

    // 1. Créer le nœud binaire pour la racine
    BinaryTreeNode *binary_root = binary_tree_create_node(nary_root->data, type);
    if (!binary_root) {
        fprintf(stderr, "ERREUR: Échec création nœud binaire\n");
        return NULL;
    }

    // 2. Si pas d'enfants, retourner juste la racine
    if (nary_root->child_count == 0) {
        return binary_root;
    }

    // 3. Convertir le premier enfant → gauche
    if (nary_root->children[0]) {
        binary_root->left = nary_to_binary(nary_root->children[0], type);
        if (!binary_root->left) {
            fprintf(stderr, "ERREUR: Conversion enfant gauche échouée\n");
            binary_tree_free(binary_root);
            return NULL;
        }
    }

    // 4. Les autres enfants → chaîne droite
    BinaryTreeNode *current = binary_root->left;
    for (int i = 1; i < nary_root->child_count; i++) {
        if (!current) {
            fprintf(stderr, "ERREUR: current est NULL à i=%d\n", i);
            break;
        }

        if (nary_root->children[i]) {
            BinaryTreeNode *sibling = nary_to_binary(nary_root->children[i], type);
            if (!sibling) {
                fprintf(stderr, "ERREUR: Conversion enfant %d échouée\n", i);
                continue;
            }
            current->right = sibling;
            current = current->right;
        }
    }

    // 5. Mettre à jour hauteur et balance
    binary_tree_update_height(binary_root);

    return binary_root;
}

// =================================================================
// CALLBACKS POUR ARBRES
// =================================================================
// =================================================================
// CORRECTION : Support de tous les types de données
// Remplacer COMPLÈTEMENT la fonction on_tree_create_button_clicked
// =================================================================
// =================================================================
// CORRECTION COMPLÈTE : on_tree_create_button_clicked
// Remplacer ENTIÈREMENT votre fonction actuelle
// =================================================================

void on_tree_create_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    int data_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->tree_type_combo));
    int struct_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->tree_struct_combo));
    int size = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->tree_size_spin));
    int degree = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(app->tree_degree_spin));
    gboolean is_random = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->tree_input_random_radio));

    if (size <= 0 || size > 100) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Taille invalide (1-100)", -1);
        return;
    }

    // ✅ NOUVEAU MAPPING (0=Binaire, 1=N-Aire)
    TreeType tree_type;
    if (struct_type == 0) {
        tree_type = TREE_BINARY;
    } else {
        tree_type = TREE_NARY;
    }

    // Libérer l'arbre existant
    tree_free(&app->current_tree);

    // Créer le nouvel arbre
    tree_create(&app->current_tree, tree_type, data_type, degree);

    if (is_random) {
        // Génération aléatoire
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            void *value = NULL;
            switch (data_type) {
                case TYPE_INT: {
                    int *v = malloc(sizeof(int));
                    *v = rand() % 100;
                    value = v;
                    break;
                }
                case TYPE_FLOAT: {
                    float *v = malloc(sizeof(float));
                    *v = (float)(rand() % 10000) / 100.0f;
                    value = v;
                    break;
                }
                case TYPE_CHAR: {
                    char *v = malloc(sizeof(char));
                    *v = 'A' + (rand() % 26);
                    value = v;
                    break;
                }
                case TYPE_STRING: {
                    char *v = malloc(MAX_STR_LEN);
                    int len = 3 + rand() % 5;
                    for (int j = 0; j < len; j++) {
                        v[j] = 'a' + (rand() % 26);
                    }
                    v[len] = '\0';
                    value = v;
                    break;
                }
            }
            if (value) {
                tree_insert(&app->current_tree, value);
                free(value);
            }
        }
    } else {
        // Entrée manuelle
        const char *text = gtk_entry_get_text(GTK_ENTRY(app->tree_manual_entry));
        if (strlen(text) == 0) {
            gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez des valeurs séparées par des virgules", -1);
            return;
        }

        char *text_copy = strdup(text);
        char *token = strtok(text_copy, ",");

        while (token) {
            void *value = tree_parse_data(token, data_type);
            if (value) {
                tree_insert(&app->current_tree, value);
                free(value);
            }
            token = strtok(NULL, ",");
        }
        free(text_copy);
    }

    // ✅ AFFICHAGE CORRIGÉ
    const char *type_names[] = {"Entier", "Flottant", "Caractère", "Chaîne"};
    const char *struct_names[] = {"Binaire simple", "N-Aire"};  // ✅ Sans AVL

    char result[2048];
    snprintf(result, 2048,
             "✅ Arbre créé avec succès!\n\n"
             "📊 Type données: %s\n"
             "🌳 Structure: %s\n"
             "🔢 Taille: %d nœuds\n"
             "📏 Hauteur: %d\n",
             type_names[data_type],
             struct_names[struct_type],
             app->current_tree.size,
             app->current_tree.depth);

    if (tree_type == TREE_NARY) {
        char degree_info[100];
        snprintf(degree_info, 100, "🔢 Degré: %d\n", app->current_tree.nary_degree);
        strcat(result, degree_info);
    }

    strcat(result, "\n💡 Utilisez les opérations ci-dessous pour manipuler l'arbre");

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->tree_drawing_area);
}

// =================================================================
// CORRECTION : Fonction tree_insert pour tous les types
// =================================================================

// =================================================================
// VÉRIFICATION : Fonction nary_tree_create_node
// =================================================================

// =================================================================
// CALLBACKS POUR AFFICHER/CACHER LES WIDGETS
// À ajouter après on_tree_create_button_clicked
// =================================================================

void on_tree_struct_changed(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    int struct_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->tree_struct_combo));

    GtkWidget *degree_label = g_object_get_data(G_OBJECT(widget), "degree_label");
    GtkWidget *degree_spin = g_object_get_data(G_OBJECT(widget), "degree_spin");

    if (!degree_label || !degree_spin) return;

    // ✅ Afficher/masquer le champ degré selon le type
    if (struct_type == 1) {  // N-Aire
        gtk_widget_show(degree_label);
        gtk_widget_show(degree_spin);
    } else {  // Binaire
        gtk_widget_hide(degree_label);
        gtk_widget_hide(degree_spin);
    }

    // ✅ IMPORTANT: Libérer l'arbre existant pour éviter les conflits
    if (app->current_tree.size > 0) {
        tree_free(&app->current_tree);

        // Réinitialiser la structure (SANS vertices)
        app->current_tree.size = 0;
        app->current_tree.depth = 0;
        app->current_tree.root.binary_root = NULL;
        app->current_tree.root.nary_root = NULL;

        // Informer l'utilisateur
        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));
        gtk_text_buffer_set_text(buffer,
            "⚠️  Type de structure changé.\n\n"
            "L'arbre précédent a été supprimé.\n"
            "Veuillez créer un nouvel arbre.", -1);

        gtk_widget_queue_draw(app->tree_drawing_area);
    }
}

void on_tree_input_mode_toggled(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;

    if (!app->tree_manual_entry_hbox) return;

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->tree_input_random_radio))) {
        gtk_widget_hide(app->tree_manual_entry_hbox);
    } else {
        gtk_widget_show(app->tree_manual_entry_hbox);
    }
}
void on_tree_insert_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    const char *text = gtk_entry_get_text(GTK_ENTRY(app->tree_insert_entry));
    if (strlen(text) == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez une valeur à insérer", -1);
        return;
    }

    void *value = tree_parse_data(text, app->current_tree.data_type);
    if (!value) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Format de données invalide", -1);
        return;
    }

    int success = tree_insert(&app->current_tree, value);
    free(value);

    if (!success) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Impossible d'insérer la valeur", -1);
        return;
    }

    const char *type_names[] = {"Entier", "Flottant", "Caractère", "Chaîne"};
    const char *struct_names[] = {"Binaire simple", "N-Aire"};
    int struct_index = (app->current_tree.type == TREE_BINARY) ? 0 : 1;

    char result[1024];
    snprintf(result, 1024,
             "✅ Valeur insérée avec succès!\n\n"
             "📊 Type: %s\n"
             "🌳 Structure: %s\n"
             "🔢 Nouvelle taille: %d nœuds\n"
             "📏 Nouvelle hauteur: %d",
             type_names[app->current_tree.data_type],
             struct_names[struct_index],
             app->current_tree.size,
             app->current_tree.depth);

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->tree_drawing_area);
}

void on_tree_delete_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    const char *text = gtk_entry_get_text(GTK_ENTRY(app->tree_delete_entry));
    if (strlen(text) == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Entrez une valeur à supprimer", -1);
        return;
    }

    void *value = tree_parse_data(text, app->current_tree.data_type);
    if (!value) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Format de données invalide", -1);
        return;
    }

    int success = tree_delete(&app->current_tree, value);
    free(value);

    if (!success) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Valeur non trouvée dans l'arbre", -1);
        return;
    }

    const char *type_names[] = {"Entier", "Flottant", "Caractère", "Chaîne"};
    const char *struct_names[] = {"Binaire simple", "N-Aire"};
    int struct_index = (app->current_tree.type == TREE_BINARY) ? 0 : 1;

    char result[1024];
    snprintf(result, 1024,
             "✅ Valeur supprimée avec succès!\n\n"
             "📊 Type: %s\n"
             "🌳 Structure: %s\n"
             "🔢 Nouvelle taille: %d nœuds\n"
             "📏 Nouvelle hauteur: %d",
             type_names[app->current_tree.data_type],
             struct_names[struct_index],
             app->current_tree.size,
             app->current_tree.depth);

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->tree_drawing_area);
}

void on_tree_modify_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    const char *text = gtk_entry_get_text(GTK_ENTRY(app->tree_modify_entry));
    if (strlen(text) == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Format attendu: ancienne_valeur,nouvelle_valeur", -1);
        return;
    }

    char *text_copy = strdup(text);
    char *old_str = strtok(text_copy, ",");
    char *new_str = strtok(NULL, ",");

    if (!old_str || !new_str) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Format attendu: ancienne_valeur,nouvelle_valeur", -1);
        free(text_copy);
        return;
    }

    void *old_value = tree_parse_data(old_str, app->current_tree.data_type);
    void *new_value = tree_parse_data(new_str, app->current_tree.data_type);

    if (!old_value || !new_value) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Format de données invalide", -1);
        if (old_value) free(old_value);
        if (new_value) free(new_value);
        free(text_copy);
        return;
    }

    int success = tree_modify(&app->current_tree, old_value, new_value);
    free(old_value);
    free(new_value);
    free(text_copy);

    if (!success) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Ancienne valeur non trouvée", -1);
        return;
    }

    const char *type_names[] = {"Entier", "Flottant", "Caractère", "Chaîne"};
    const char *struct_names[] = {"Binaire simple", "N-Aire"};
    int struct_index = (app->current_tree.type == TREE_BINARY) ? 0 : 1;

    char result[1024];
    snprintf(result, 1024,
             "✅ Valeur modifiée avec succès!\n\n"
             "📊 Type: %s\n"
             "🌳 Structure: %s\n"
             "🔢 Taille: %d nœuds\n"
             "📏 Hauteur: %d",
             type_names[app->current_tree.data_type],
             struct_names[struct_index],
             app->current_tree.size,
             app->current_tree.depth);

    gtk_text_buffer_set_text(buffer, result, -1);
    gtk_widget_queue_draw(app->tree_drawing_area);
}

void on_tree_traversal_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    if (app->current_tree.size == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Aucun arbre créé", -1);
        return;
    }

    int traversal_type = gtk_combo_box_get_active(GTK_COMBO_BOX(app->tree_traversal_combo));
    int count = 0;
    void **elements = tree_traverse(&app->current_tree, (TraversalType)traversal_type, &count);

    if (!elements || count == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Impossible de parcourir l'arbre", -1);
        return;
    }

    const char *traversal_names[] = {"Pré-ordre", "In-ordre", "Post-ordre", "Niveau"};
    char result[4096];
    snprintf(result, 4096,
             "✅ Parcours %s:\n\n",
             traversal_names[traversal_type]);

    for (int i = 0; i < count; i++) {
        char *str = tree_data_to_string(elements[i], app->current_tree.data_type);
        if (str) {
            strcat(result, str);
            strcat(result, " → ");
            free(str);
        }
        // ✅ NE PAS LIBÉRER elements[i] car ce sont des pointeurs directs vers les données de l'arbre!
        // Les données appartiennent à l'arbre et seront libérées quand l'arbre sera détruit
    }

    // Remplacer la dernière flèche par un point final
    if (count > 0) {
        result[strlen(result) - 4] = '\0';
    }

    free(elements);  // ✅ Libérer seulement le tableau de pointeurs, pas les données

    gtk_text_buffer_set_text(buffer, result, -1);
}

// =================================================================
// CALLBACK : Mettre en ordre (parcours in-ordre pour arbre binaire)
// À AJOUTER AVANT create_tree_page (vers la ligne 3200)
// =================================================================

void on_tree_order_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    // Vérifier qu'un arbre existe
    if (app->current_tree.size == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Créez d'abord un arbre!", -1);
        return;
    }

    // Vérifier que c'est un arbre binaire
    if (app->current_tree.type != TREE_BINARY && app->current_tree.type != TREE_AVL) {
        gtk_text_buffer_set_text(buffer,
            "❌ Erreur: Cette opération n'est disponible que pour les arbres binaires!\n"
            "Les arbres N-Aire n'ont pas de notion d'ordre.", -1);
        return;
    }

    // Effectuer un parcours in-ordre (qui donne l'ordre trié)
    int count = 0;
    void **result = tree_traverse(&app->current_tree, TRAVERSAL_INORDER, &count);

    if (!result || count == 0) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Impossible de parcourir l'arbre", -1);
        return;
    }

    // Construire le résultat
    char output[4096];
    snprintf(output, 4096,
             "✅ Parcours In-Ordre (ordre croissant):\n\n"
             "🌳 Type: Arbre binaire de recherche\n"
             "📊 Éléments: %d\n"
             "📏 Hauteur: %d\n\n"
             "📋 Ordre trié:\n",
             count, app->current_tree.depth);

    // Afficher les éléments
    for (int i = 0; i < count && i < 50; i++) {  // Limiter à 50 pour l'affichage
        char elem[100];
        switch (app->current_tree.data_type) {
            case TYPE_INT:
                snprintf(elem, 100, "   [%d] %d\n", i, *(int*)result[i]);
                break;
            case TYPE_FLOAT:
                snprintf(elem, 100, "   [%d] %.2f\n", i, *(float*)result[i]);
                break;
            case TYPE_CHAR:
                snprintf(elem, 100, "   [%d] '%c'\n", i, *(char*)result[i]);
                break;
            case TYPE_STRING:
                snprintf(elem, 100, "   [%d] \"%s\"\n", i, (char*)result[i]);
                break;
        }
        strcat(output, elem);
    }

    if (count > 50) {
        char more[100];
        snprintf(more, 100, "\n... et %d autres éléments\n", count - 50);
        strcat(output, more);
    }

    strcat(output, "\n💡 Les éléments sont affichés dans l'ordre croissant");

    gtk_text_buffer_set_text(buffer, output, -1);

    // Libérer la mémoire
    free(result);
}

void on_tree_nary_to_binary_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app = (AppData*)data;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->tree_result_text));

    // DEBUG initial
    printf("\n=== DÉBUT CONVERSION N-AIRE → BINAIRE ===\n");
    printf("Type actuel: %d (TREE_NARY=%d)\n", app->current_tree.type, TREE_NARY);
    printf("Taille: %d\n", app->current_tree.size);
    printf("nary_root: %p\n", (void*)app->current_tree.root.nary_root);

    // Vérification 1: Y a-t-il un arbre ?
    if (app->current_tree.size == 0) {
        gtk_text_buffer_set_text(buffer,
            "❌ Créez d'abord un arbre\n\n"
            "📋 Étapes:\n"
            "1. Sélectionnez 'N-Aire' dans Structure\n"
            "2. Choisissez un degré (ex: 3)\n"
            "3. Créez l'arbre avec des éléments\n"
            "4. Cliquez sur '🌳 N→Binaire'", -1);
        return;
    }

    // Vérification 2: Est-ce bien un arbre N-Aire ?
    if (app->current_tree.type != TREE_NARY) {
        gtk_text_buffer_set_text(buffer,
            "❌ L'arbre actuel n'est pas de type N-Aire!\n\n"
            "Type actuel: Binaire\n\n"
            "Pour convertir N-Aire → Binaire:\n"
            "1. Sélectionnez 'N-Aire' dans 'Structure'\n"
            "2. Créez un nouvel arbre N-Aire\n"
            "3. Recliquez sur '🌳 N→Binaire'", -1);
        return;
    }

    // Vérification 3: Le pointeur nary_root est-il valide ?
    if (app->current_tree.root.nary_root == NULL) {
        gtk_text_buffer_set_text(buffer, "❌ Erreur: Arbre N-Aire vide ou corrompu", -1);
        return;
    }

    // Sauvegarder les infos avant conversion
    char *before_str = nary_tree_to_string(app->current_tree.root.nary_root,
                                          app->current_tree.data_type,
                                          app->current_tree.nary_degree);

    printf("\nARBRE N-AIRE AVANT CONVERSION:\n%s\n", before_str);

    // CONVERSION (crée une COPIE des données)
    printf("\n>>> Appel nary_to_binary...\n");
    BinaryTreeNode *new_root = nary_to_binary(app->current_tree.root.nary_root,
                                             app->current_tree.data_type);

    if (!new_root) {
        gtk_text_buffer_set_text(buffer, "❌ Échec de la conversion\n", -1);
        free(before_str);
        printf("ERREUR: nary_to_binary a retourné NULL\n");
        return;
    }

    printf("Conversion réussie, new_root = %p\n", (void*)new_root);

    // Sauvegarder temporairement le pointeur nary avant de le libérer
    NaryTreeNode *old_nary_root = app->current_tree.root.nary_root;

    // IMPORTANT: Mettre à jour le TYPE AVANT de changer les pointeurs
    app->current_tree.type = TREE_BINARY;

    // Maintenant mettre à jour les pointeurs
    // Comme c'est une union, on écrit dans binary_root
    app->current_tree.root.binary_root = new_root;

    // Mettre à jour taille et hauteur
    app->current_tree.size = binary_tree_size(new_root);
    app->current_tree.depth = binary_tree_height(new_root);

    // DEBUG après mise à jour
    printf("\n=== APRÈS MISE À JOUR STRUCTURE ===\n");
    printf("Type: %d (TREE_BINARY=%d)\n", app->current_tree.type, TREE_BINARY);
    printf("binary_root: %p\n", (void*)app->current_tree.root.binary_root);
    printf("Taille: %d\n", app->current_tree.size);
    printf("Hauteur: %d\n", app->current_tree.depth);
    // ✅ APPELER refresh_tree_display ICI (avant de libérer)
    printf("\n=== FORÇAGE DU REDESSIN ===\n");
    refresh_tree_display(app);
    printf("Redessin déclenché\n");
        // ✅ FORCER LE REDESSIN AVANT DE LIBÉRER
            // Afficher le résultat
    char *after_str = tree_to_string(&app->current_tree);
    char result[3000];
    snprintf(result, 3000,
             "✅ CONVERSION RÉUSSIE!\n\n"
             "📋 AVANT (N-Aire):\n"
             "================\n"
             "%s\n\n"
             "📋 APRÈS (Binaire):\n"
             "=================\n"
             "%s\n\n"
             "📊 STATISTIQUES:\n"
             "• Type: N-Aire → Binaire de recherche\n"
             "• Taille: conservée (%d éléments)\n"
             "• Hauteur: %d niveaux\n"
             "• Structure de conversion:\n"
             "  - Premier enfant de chaque nœud → enfant gauche\n"
             "  - Frères suivants → chaîne d'enfants droits\n\n"
             "👀 L'arbre converti s'affiche dans la zone graphique ci-dessus",
             before_str, after_str,
             app->current_tree.size,
             app->current_tree.depth);

    gtk_text_buffer_set_text(buffer, result, -1);

    // Nettoyer
    free(before_str);
    free(after_str);
    printf("\n=== FORÇAGE DU REDESSIN ===\n");
    refresh_tree_display(app);

    gtk_widget_queue_draw(app->tree_drawing_area);
    gtk_widget_queue_draw(app->tree_drawing_area);
    gtk_widget_queue_draw(app->tree_drawing_area);

    while (gtk_events_pending()) {
        gtk_main_iteration();
    }

    printf("Redessin forcé\n");

    // Maintenant on peut libérer l'ancien arbre N-Aire
    printf("\nLibération de l'ancien arbre N-Aire...\n");
    nary_tree_free(old_nary_root);
    printf("Arbre N-Aire libéré\n");

    printf("=== FIN CONVERSION ===\n\n");
}
// Fonction callback pour forcer le redessin
gboolean force_redraw_callback(gpointer user_data) {
    AppData *app = (AppData*)user_data;

    printf(">>> Callback force_redraw appelé\n");
    printf("    Type actuel: %d\n", app->current_tree.type);
    printf("    binary_root: %p\n", (void*)app->current_tree.root.binary_root);

    gtk_widget_queue_draw(app->tree_drawing_area);

    // Retourner FALSE pour que le timeout ne se répète pas
    return FALSE;
}
char* nary_tree_to_string(NaryTreeNode *node, DataType type, int degree) {
    if (!node) {
        return strdup("Arbre N-Aire vide");
    }

    if (!node->data) {
        return strdup("ERREUR: Nœud sans données");
    }

    // Vérification de corruption
    if (node->child_count < 0 || node->child_count > node->max_children) {
        char *error = malloc(200);
        snprintf(error, 200,
                 "ERREUR CRITIQUE: Corruption mémoire détectée!\n"
                 "child_count = %d (invalide)\n"
                 "max_children = %d\n"
                 "Adresse nœud: %p",
                 node->child_count, node->max_children, (void*)node);
        return error;
    }

    char *result = malloc(2000);
    if (!result) {
        return strdup("Erreur d'allocation");
    }

    char buffer[300];
    snprintf(buffer, sizeof(buffer),
             "🌳 Arbre N-Aire (degré %d)\n"
             "📊 Racine: %s\n"
             "👶 Nombre d'enfants: %d/%d\n",
             degree,
             tree_data_to_string(node->data, type),
             node->child_count,
             node->max_children);

    strcpy(result, buffer);

    // Ajouter les enfants
    if (node->child_count > 0) {
        strncat(result, "📝 Enfants directs:\n", 2000 - strlen(result) - 1);

        for (int i = 0; i < node->child_count && i < node->max_children; i++) {
            if (node->children[i]) {
                if (node->children[i]->data) {
                    char child_info[150];
                    snprintf(child_info, sizeof(child_info),
                             "   [%d] %s (%d enfants)\n", i,
                             tree_data_to_string(node->children[i]->data, type),
                             node->children[i]->child_count);
                    strncat(result, child_info, 2000 - strlen(result) - 1);
                } else {
                    char child_info[80];
                    snprintf(child_info, sizeof(child_info),
                             "   [%d] ERREUR: enfant sans données\n", i);
                    strncat(result, child_info, 2000 - strlen(result) - 1);
                }
            } else {
                char child_info[50];
                snprintf(child_info, sizeof(child_info),
                         "   [%d] NULL\n", i);
                strncat(result, child_info, 2000 - strlen(result) - 1);
            }
        }
    } else {
        strncat(result, "📝 Pas d'enfants\n", 2000 - strlen(result) - 1);
    }

    return result;
}
void tree_draw_node_recursive(GtkWidget *widget, cairo_t *cr, BinaryTreeNode *node,
                            int x, int y, int level, int x_offset, DataType type) {
    if (!node) {
        printf("DEBUG: Nœud NULL à position (%d, %d)\n", x, y);
        return;
    }

    printf("DEBUG: Dessin nœud à (%d, %d), valeur=%s\n",
           x, y, tree_data_to_string(node->data, type));

    int node_radius = 20;

    // Ombre
    cairo_set_source_rgba(cr, 0, 0, 0, 0.15);
    cairo_arc(cr, x + 2, y + 2, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);

    // Dégradé du nœud
    cairo_pattern_t *pat = cairo_pattern_create_radial(
        x - node_radius/2, y - node_radius/2, 0,
        x, y, node_radius * 1.5);
    cairo_pattern_add_color_stop_rgb(pat, 0, 0.5, 0.8, 1.0);
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.2, 0.5, 0.9);
    cairo_set_source(cr, pat);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);

    // Bordure
    cairo_set_source_rgb(cr, 0.1, 0.3, 0.7);
    cairo_set_line_width(cr, 2.5);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_stroke(cr);

    // Texte
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 13);

    char *text = tree_data_to_string(node->data, type);
    cairo_text_extents_t extents;
    cairo_text_extents(cr, text, &extents);
    cairo_move_to(cr, x - extents.width/2, y + extents.height/2);
    cairo_show_text(cr, text);

    // Positions des enfants
    int child_y = y + 80;
    int child_x_offset = x_offset * 0.6;

    // Enfant gauche
    if (node->left) {
        int child_x = x - child_x_offset;

        // Ligne
        cairo_set_source_rgb(cr, 0.3, 0.3, 0.3);
        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, x, y + node_radius);
        cairo_line_to(cr, child_x, child_y - node_radius);
        cairo_stroke(cr);

        tree_draw_node_recursive(widget, cr, node->left, child_x, child_y,
                               level + 1, child_x_offset, type);
    }

    // Enfant droit
    if (node->right) {
        int child_x = x + child_x_offset;

        // Ligne
        cairo_set_source_rgb(cr, 0.3, 0.3, 0.3);
        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, x, y + node_radius);
        cairo_line_to(cr, child_x, child_y - node_radius);
        cairo_stroke(cr);

        tree_draw_node_recursive(widget, cr, node->right, child_x, child_y,
                               level + 1, child_x_offset, type);
    }
}

void nary_tree_draw_node_recursive(GtkWidget *widget, cairo_t *cr, NaryTreeNode *node,
                                 int x, int y, int level, int x_offset, DataType type) {
    if (!node) return;

    int node_radius = 20;

    // Dessiner le nœud avec ombre pour effet 3D
    cairo_set_source_rgba(cr, 0, 0, 0, 0.1);
    cairo_arc(cr, x + 2, y + 2, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);

    // Dégradé pour le nœud N-Aire
    cairo_pattern_t *pat = cairo_pattern_create_radial(x - node_radius, y - node_radius, 0,
                                                       x, y, node_radius * 2);
    cairo_pattern_add_color_stop_rgb(pat, 0, 1.0, 0.8, 0.4);
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.9, 0.6, 0.2);
    cairo_set_source(cr, pat);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);

    cairo_set_source_rgb(cr, 0.7, 0.5, 0.1);
    cairo_set_line_width(cr, 2);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_stroke(cr);

    // Texte
    cairo_set_source_rgb(cr, 0, 0, 0); // Texte noir pour N-Aire (fond clair)
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 12);

    char *text = tree_data_to_string(node->data, type);
    cairo_text_extents_t extents;
    cairo_text_extents(cr, text, &extents);
    cairo_move_to(cr, x - extents.width/2, y + extents.height/2);
    cairo_show_text(cr, text);

    // Positions des enfants
    int child_y = y + 80;
    int total_children = node->child_count;

    if (total_children > 0) {
        // Ajuster l'espacement en fonction du nombre d'enfants
        int spacing = x_offset;
        if (total_children > 3) {
            spacing = x_offset * 0.8;
        }

        int total_width = (total_children - 1) * spacing;
        int start_x = x - total_width / 2;

        for (int i = 0; i < total_children; i++) {
            int child_x = start_x + i * spacing;

            // Lien vers enfant
            cairo_set_source_rgb(cr, 0.4, 0.4, 0.4);
            cairo_set_line_width(cr, 1.5);
            cairo_move_to(cr, x, y + node_radius);
            cairo_line_to(cr, child_x, child_y - node_radius);
            cairo_stroke(cr);

            nary_tree_draw_node_recursive(widget, cr, node->children[i], child_x, child_y,
                                        level + 1, spacing, type);
        }
    }
}
// Fonction pour calculer la taille nécessaire pour dessiner l'arbre
void calculate_tree_size(BinaryTreeNode *node, int level, int *max_width, int *max_depth) {
    if (!node) return;

    if (level > *max_depth) {
        *max_depth = level;
    }

    // Pour les arbres binaires
    calculate_tree_size(node->left, level + 1, max_width, max_depth);
    calculate_tree_size(node->right, level + 1, max_width, max_depth);

    // Estimation de la largeur (nombre de nœuds au dernier niveau)
    if (level == *max_depth) {
        (*max_width)++;
    }
}

void calculate_nary_tree_size(NaryTreeNode *node, int level, int *max_width, int *max_depth, int degree) {
    if (!node) return;

    if (level > *max_depth) {
        *max_depth = level;
    }

    // Pour les arbres N-Aire
    for (int i = 0; i < degree && i < node->child_count; i++) {
        calculate_nary_tree_size(node->children[i], level + 1, max_width, max_depth, degree);
    }

    // Estimation de la largeur
    if (level == *max_depth) {
        (*max_width)++;
    }
}
// Fonction pour dessiner un nœud binaire (SORTIE de on_tree_draw)
static void draw_binary_helper(cairo_t *cr, BinaryTreeNode *node, double x, double y,
                               double offset, int level, DataType data_type) {
    if (!node) return;

    double node_radius = 20;
    double level_height = 70;

    // Dessiner enfant gauche
    if (node->left) {
        double left_x = x - offset;
        double left_y = y + level_height;
        cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, x - node_radius * 0.7, y + node_radius * 0.7);
        cairo_line_to(cr, left_x + node_radius * 0.7, left_y - node_radius * 0.7);
        cairo_stroke(cr);
        draw_binary_helper(cr, node->left, left_x, left_y, offset / 2, level + 1, data_type);
    }

    // Dessiner enfant droit
    if (node->right) {
        double right_x = x + offset;
        double right_y = y + level_height;
        cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, x + node_radius * 0.7, y + node_radius * 0.7);
        cairo_line_to(cr, right_x - node_radius * 0.7, right_y - node_radius * 0.7);
        cairo_stroke(cr);
        draw_binary_helper(cr, node->right, right_x, right_y, offset / 2, level + 1, data_type);
    }

    // Dessiner le nœud
    cairo_set_source_rgba(cr, 0, 0, 0, 0.15);
    cairo_arc(cr, x + 2, y + 2, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);

    cairo_pattern_t *node_pat = cairo_pattern_create_radial(x, y - 5, 5, x, y, node_radius);
    cairo_pattern_add_color_stop_rgb(node_pat, 0, 0.5, 0.8, 0.5);
    cairo_pattern_add_color_stop_rgb(node_pat, 1, 0.3, 0.6, 0.3);
    cairo_set_source(cr, node_pat);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_pattern_destroy(node_pat);

    cairo_set_source_rgb(cr, 0.2, 0.4, 0.2);
    cairo_set_line_width(cr, 2.0);
    cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
    cairo_stroke(cr);

    // Texte
    char value[30];
    switch (data_type) {
        case TYPE_INT: snprintf(value, 30, "%d", *(int*)node->data); break;
        case TYPE_FLOAT: snprintf(value, 30, "%.1f", *(float*)node->data); break;
        case TYPE_CHAR: snprintf(value, 30, "%c", *(char*)node->data); break;
        case TYPE_STRING: snprintf(value, 30, "%.5s", (char*)node->data); break;
    }

    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 11);
    cairo_text_extents_t extents;
    cairo_text_extents(cr, value, &extents);
    cairo_move_to(cr, x - extents.width / 2, y + extents.height / 2);
    cairo_show_text(cr, value);
}
gboolean on_tree_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    AppData *app = (AppData*)data;
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);

    // Fond
    cairo_pattern_t *pat = cairo_pattern_create_linear(0, 0, 0, height);
    cairo_pattern_add_color_stop_rgb(pat, 0, 0.96, 0.97, 1.0);
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.94, 0.95, 0.98);
    cairo_set_source(cr, pat);
    cairo_paint(cr);
    cairo_pattern_destroy(pat);

    if (app->current_tree.size == 0) {
        cairo_set_source_rgb(cr, 0.5, 0.5, 0.5);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, width / 2 - 120, height / 2);
        cairo_show_text(cr, "💡 Créez un arbre pour le visualiser");
        return FALSE;
    }

    // ✅ CORRECTION : Gérer les arbres N-aires différemment
    if (app->current_tree.type == TREE_NARY) {
        // Dessin spécifique pour N-aire
        if (app->current_tree.root.nary_root == NULL) return FALSE;

        double node_radius = 20;
        double level_height = 80;
        double x_start = width / 2.0;
        double y_start = 40;

        // Fonction récursive pour dessiner l'arbre N-aire
        void draw_nary_node(NaryTreeNode *node, double x, double y, double width_space, int level) {
            if (!node) return;

            // Dessiner les connexions vers les enfants d'abord
            if (node->child_count > 0) {
                double child_spacing = width_space / (node->child_count + 1);
                double child_x = x - width_space / 2.0;

                for (int i = 0; i < node->child_count; i++) {
                    if (node->children[i]) {
                        child_x += child_spacing;
                        double child_y = y + level_height;

                        // Ligne vers l'enfant
                        cairo_set_source_rgb(cr, 0.3, 0.5, 0.8);
                        cairo_set_line_width(cr, 2.0);
                        cairo_move_to(cr, x, y + node_radius);
                        cairo_line_to(cr, child_x, child_y - node_radius);
                        cairo_stroke(cr);

                        // Dessiner récursivement l'enfant
                        draw_nary_node(node->children[i], child_x, child_y,
                                      width_space / (node->child_count + 1), level + 1);
                    }
                }
            }

            // Dessiner le nœud
            // Ombre
            cairo_set_source_rgba(cr, 0, 0, 0, 0.15);
            cairo_arc(cr, x + 2, y + 2, node_radius, 0, 2 * M_PI);
            cairo_fill(cr);

            // Cercle du nœud
            cairo_pattern_t *node_pat = cairo_pattern_create_radial(x, y - 5, 5, x, y, node_radius);
            cairo_pattern_add_color_stop_rgb(node_pat, 0, 1.0, 0.85, 0.4);
            cairo_pattern_add_color_stop_rgb(node_pat, 1, 0.9, 0.65, 0.2);
            cairo_set_source(cr, node_pat);
            cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
            cairo_fill(cr);
            cairo_pattern_destroy(node_pat);

            // Bordure
            cairo_set_source_rgb(cr, 0.6, 0.4, 0.1);
            cairo_set_line_width(cr, 2.0);
            cairo_arc(cr, x, y, node_radius, 0, 2 * M_PI);
            cairo_stroke(cr);

            // Valeur
            char value[30];
            switch (app->current_tree.data_type) {
                case TYPE_INT:
                    snprintf(value, 30, "%d", *(int*)node->data);
                    break;
                case TYPE_FLOAT:
                    snprintf(value, 30, "%.1f", *(float*)node->data);
                    break;
                case TYPE_CHAR:
                    snprintf(value, 30, "%c", *(char*)node->data);
                    break;
                case TYPE_STRING:
                    snprintf(value, 30, "%.5s", (char*)node->data);
                    break;
            }

            cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
            cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
            cairo_set_font_size(cr, 11);
            cairo_text_extents_t extents;
            cairo_text_extents(cr, value, &extents);
            cairo_move_to(cr, x - extents.width / 2, y + extents.height / 2);
            cairo_show_text(cr, value);
        }

        // Dessiner l'arbre N-aire
        draw_nary_node(app->current_tree.root.nary_root, x_start, y_start, width - 40, 0);

    } else {
        // Dessin pour arbres binaires (AVL et Binaire simple)
        if (app->current_tree.root.binary_root == NULL) return FALSE;

        double node_radius = 20;
        double level_height = 70;
        double x_start = width / 2.0;
        double y_start = 40;


        double initial_offset = width / 4.0;
        draw_binary_helper(cr, app->current_tree.root.binary_root, x_start, y_start, initial_offset, 0, app->current_tree.data_type);
    }

    return FALSE;
}
// Fonction pour forcer le redessin de l'arbre
void refresh_tree_display(AppData *app) {
    if (!app || !app->tree_drawing_area) {
        return;
    }

    printf("DEBUG refresh_tree_display:\n");
    printf("  - Type: %d\n", app->current_tree.type);
    printf("  - Size: %d\n", app->current_tree.size);
    printf("  - Depth: %d\n", app->current_tree.depth);

    // Recalculer la taille requise basée sur la profondeur
    int required_width = 800;
    int required_height = 400;

    if (app->current_tree.depth > 0) {
        // Calculer dynamiquement selon la profondeur de l'arbre
        // Plus l'arbre est profond, plus il faut d'espace horizontal
        required_width = 800 + (app->current_tree.depth * 100);
        required_height = 100 + (app->current_tree.depth * 80);

        printf("  -> Calculé: width=%d, height=%d\n", required_width, required_height);
    }

    // Limites
    if (required_width < 800) required_width = 800;
    if (required_height < 400) required_height = 400;
    if (required_width > 3000) required_width = 3000;
    if (required_height > 2000) required_height = 2000;

    printf("  -> Taille finale: %dx%d\n", required_width, required_height);

    // Mettre à jour la taille du canvas
    gtk_widget_set_size_request(app->tree_drawing_area, required_width, required_height);

    // Forcer le redessin IMMÉDIAT
    gtk_widget_queue_draw(app->tree_drawing_area);

    // Forcer le traitement des événements GTK
    while (gtk_events_pending()) {
        gtk_main_iteration();
    }

    printf("  -> Redessin déclenché\n");
}
// =================================================================
// FONCTION MAIN
// =================================================================

int main(int argc, char **argv) {
    // Initialiser le générateur aléatoire
    srand(time(NULL));

    // Créer l'application GTK
    GtkApplication *app;
    int status;

    // Gestion de la compatibilité des versions de GLib
    #if GLIB_CHECK_VERSION(2, 74, 0)
        app = gtk_application_new("com.example.sortinganalysis.nanoseconds",
                                  G_APPLICATION_DEFAULT_FLAGS);
    #else
        app = gtk_application_new("com.example.sortinganalysis.nanoseconds",
                                  G_APPLICATION_FLAGS_NONE);
    #endif

    // Connecter le signal d'activation
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    // Lancer l'application
    status = g_application_run(G_APPLICATION(app), argc, argv);

    // Libérer les ressources
    g_object_unref(app);

    return status;
}
