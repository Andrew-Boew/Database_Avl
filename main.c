#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MEMSTAT_FILE "memstat.txt"
#define OUTPUT_FILE "output.txt"
#define INPUT_FILE "input.txt"

int malloc_count = 0;
int realloc_count = 0;
int calloc_count = 0;
int free_count = 0;
int strdup_count = 0;


void *Malloc_count(size_t size) {
    void *p = malloc(size);
    if (p != NULL) {
        malloc_count++;
    }
    return p;
}

void *Calloc_count(size_t num, size_t size) {
    void *p = calloc(num, size);
    if (p) {
        calloc_count++;
    }
    return p;
}

void Free_count(void **p) {
    if (!p || !*p) {
        return;
    }
    free(*p);
    *p = NULL;
    free_count++;
}

void *Realloc_count(void *p, size_t size) {
    if (!p) {
        return Malloc_count(size);
    }
    if (size == 0) {
        Free_count((void **)&p);
        return NULL;
    }
    void *ptr = realloc(p, size);
    if (ptr) {
        realloc_count++;
    }
    return ptr;
}

char *my_strdup(const char *str) {
    if (!str) {
        return NULL;
    }
    size_t len = strlen(str) + 1;
    char *res = (char*)Malloc_count(len);
    if (res) {
        memcpy(res, str, len);
    }
    return res;
}

typedef struct Node {
    char *key;
    char *fio;
    struct Node *left, *right;
    int height;
} Node;


int get_height(Node *node) {
    if (node) {
        return node->height;
    } else {
        return 0;
    }
}

void update_height(Node *node) {
    if (node) {
        int left_height = get_height(node->left);
        int right_height = get_height(node->right);
        if (left_height > right_height) {
            node->height = left_height + 1;
        } else {
            node->height = right_height + 1;
        }
    }
}

int get_balance(Node *node) {
    if (node) {
        return get_height(node->left) - get_height(node->right);
    } else {
        return 0;
    }
}

Node *create_node(const char *key, const char *fio) {
    Node *node = (Node*)Malloc_count(sizeof(Node));
    if (!node) {
        fprintf(stderr, "Failed\n");
        return NULL;
    }
    node->key = my_strdup(key);
    node->fio = my_strdup(fio);
    if (!node->key || !node->fio) {
        Free_count((void**)&node->key);
        Free_count((void**)&node->fio);
        Free_count((void**)&node);
        fprintf(stderr, "Failed \n");
        return NULL;
    }
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

void free_node(Node *node) {
    if (!node) {
        return;
    }
    free_node(node->left);
    free_node(node->right);
    Free_count((void**)&node->key);
    Free_count((void**)&node->fio);
    Free_count((void**)&node);
}



Node *right_rotate(Node *y) {
    if (!y || !y->left) {
        return y;
    }
    Node *x = y->left;
    Node *T = x->right;
    x->right = y;
    y->left = T;
    update_height(y);
    update_height(x);
    return x;
}

Node *left_rotate(Node *x) {
    if (!x || !x->right) {
        return x;
    }
    Node *y = x->right;
    Node *T = y->left;
    y->left = x;
    x->right = T;
    update_height(x);
    update_height(y);
    return y;
}

Node *balance_node(Node *node) {
    if (!node) return node;
    update_height(node);
    int balance = get_balance(node);
    if (balance > 1 && get_balance(node->left) >= 0) {
        return right_rotate(node);
    }
    if (balance > 1 && get_balance(node->left) < 0) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    if (balance < -1 && get_balance(node->right) <= 0) {
        return left_rotate(node);
    }
    if (balance < -1 && get_balance(node->right) > 0) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }
    return node;
}

Node* insert_node(Node* root, const char* key, const char* fio, int* status) {
    if (!root) {
        *status = 0; // Успешная вставка
        return create_node(key, fio);
    }

    int cmp = strcmp(key, root->key);
    if (cmp < 0) {
        root->left = insert_node(root->left, key, fio, status);
    } else if (cmp > 0) {
        root->right = insert_node(root->right, key, fio, status);
    } else {
        *status = 1;
        return root;
    }

    return balance_node(root);
}

Node* find_max_node(Node* node) {
    Node* current = node;
    while (current && current->right)
        current = current->right;
    return current;
}

Node* find_min_node(Node* node) {
    Node* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

Node *remove_tree_element(Node *current, const char *search_key, int *status) {
    if (!current) {
        *status = 0;
        return NULL;
    }
    if (!search_key || !current->key) {
        *status = 0;
        return current;
    }

    int comparison = strcmp(search_key, current->key);

    if (comparison < 0) {
        current->left = remove_tree_element(current->left, search_key, status);
    } else if (comparison > 0) {
        current->right = remove_tree_element(current->right, search_key, status);
    } else {
        // Нашли узел для удаления
        *status = 1;

        if (!current->left) {
            Node *replacement = current->right;
            Free_count((void**)&current->key);
            Free_count((void**)&current->fio);
            Free_count((void**)&current);
            return replacement;
        } else if (!current->right) {
            Node *replacement = current->left;
            Free_count((void**)&current->key);
            Free_count((void**)&current->fio);
            Free_count((void**)&current);
            return replacement;
        }

        Node *replacement_node;
        if (get_height(current->left) >= get_height(current->right)) {
            replacement_node = find_max_node(current->left);
            if (!replacement_node) {
                *status = 0;
                return current;
            }

            char *new_key = my_strdup(replacement_node->key);
            char *new_fio = my_strdup(replacement_node->fio);

            if (!new_key || !new_fio) {
                Free_count((void**)&new_key);
                Free_count((void**)&new_fio);
                *status = 0;
                return current;
            }

            current->left = remove_tree_element(current->left, replacement_node->key, status);

            Free_count((void**)&current->key);
            Free_count((void**)&current->fio);
            current->key = new_key;
            current->fio = new_fio;
        } else {
            replacement_node = find_min_node(current->right);
            if (!replacement_node) {
                *status = 0;
                return current;
            }

            char *new_key = my_strdup(replacement_node->key);
            char *new_fio = my_strdup(replacement_node->fio);

            if (!new_key || !new_fio) {
                Free_count((void**)&new_key);
                Free_count((void**)&new_fio);
                *status = 0;
                return current;
            }

            current->right = remove_tree_element(current->right, replacement_node->key, status);

            Free_count((void**)&current->key);
            Free_count((void**)&current->fio);
            current->key = new_key;
            current->fio = new_fio;
        }
    }

    return balance_node(current);
}



char *escape_string(const char *str) {
    if (!str)
        return my_strdup("");

    size_t len = strlen(str);
    size_t escape_count = 0;


    for (size_t i = 0; i < len; i++) {
        if (str[i] == '"')
            escape_count++;
    }

    size_t new_length = len + escape_count + 1;
    char *escaped_str = (char*)Malloc_count(new_length);

    if (!escaped_str)
        return NULL;

    size_t dest_pos = 0;
    for (size_t src_pos = 0; src_pos < len; src_pos++) {
        if (str[src_pos] == '"') {
            escaped_str[dest_pos++] = '\\';
        }
        escaped_str[dest_pos++] = str[src_pos];
    }
    escaped_str[dest_pos] = '\0';

    return escaped_str;
}

void print_tree(Node *node, FILE *out) {
    if (!node) {
        fprintf(out, "(null)");
        return;
    }
    if (!node->left && !node->right) {
        char *escaped_key = escape_string(node->key);
        if (escaped_key) {
            fprintf(out, "(\"%s\")", escaped_key);
            Free_count((void**)&escaped_key);
        }
        return;
    }
    fprintf(out, "(");
    print_tree(node->left, out);
    char *escaped_key = escape_string(node->key);
    if (escaped_key) {
        fprintf(out, ",\"%s\",", escaped_key);
        Free_count((void**)&escaped_key);
    }
    print_tree(node->right, out);
    fprintf(out, ")");
}

void process_find(Node *root, const char *key, FILE *out) {
    if (!key) {
        fprintf(out, "incorrect\n");
        return;
    }

    Node *current = root;
    while (current) {
        int cmp = strcmp(key, current->key);
        if (cmp == 0) {
            char *escaped_fio = escape_string(current->fio);
            if (escaped_fio) {
                fprintf(out, "find:\"%s\"\n", escaped_fio);
                Free_count((void**)&escaped_fio);
            } else {
                fprintf(out, "incorrect\n");
            }
            return;
        } else if (cmp < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    fprintf(out, "find:not_found\n");
}

void process_delete(Node **root, char *key, FILE *out) {
    if (!root || !key) {
        fprintf(out, "incorrect\n");
        return;
    }
    int found = 0;
    *root = remove_tree_element(*root, key, &found);
    if (found) {
        fprintf(out, "delete:success\n");
    } else {
        fprintf(out, "delete:not_found\n");
    }
}

void process_insert(Node **root, char *key, char *fio, FILE *out) {
    if (!root || !key || !fio) {
        fprintf(out, "incorrect\n");
        return;
    }
    int status = 0;
    *root = insert_node(*root, key, fio, &status);
    if (status) {
        fprintf(out, "insert:e_exist\n");
    } else {
        fprintf(out, "insert:success\n");
    }
}

void process_tree(Node *element, FILE *output) {
    fprintf(output, "tree:");
    print_tree(element, output);
    fprintf(output, "\n");
}
char* find_closing_quote(char* str) {
    if (!str) return NULL;

    char* p = str;
    while (*p) {
        if (*p == '\\' && *(p+1)) {
            p += 2;
            continue;
        }
        if (*p == '"') {
            return p;
        }
        p++;
    }
    return NULL;
}
void parse_command(char *input_text, Node **tree_root, FILE *output) {
    if (!input_text || !*input_text || !tree_root || !output) {
        fprintf(output, "incorrect\n");
        return;
    }

    while (isspace(*input_text)) {
        input_text++;
    }

    if (*input_text == '\0') {
        return;
    }

    char *text_end = input_text + strlen(input_text) - 1;
    while (text_end > input_text && isspace(*text_end)) {
        *text_end-- = '\0';
    }

    if (!*input_text) {
        fprintf(output, "incorrect\n");
        return;
    }

    char cmd_buffer[16] = {0};
    char *delimiter = strchr(input_text, ' ');

    if (delimiter) {
        size_t cmd_length = delimiter - input_text;
        if (cmd_length >= sizeof(cmd_buffer) || cmd_length == 0) {
            fprintf(output, "incorrect\n");
            return;
        }
        strncpy(cmd_buffer, input_text, cmd_length);
        cmd_buffer[cmd_length] = '\0';

        input_text = delimiter + 1;
        while (isspace(*input_text)) input_text++;
    } else {
        strncpy(cmd_buffer, input_text, sizeof(cmd_buffer) - 1);
        input_text = NULL;
    }


    if (strcmp(cmd_buffer, "tree") == 0) {
        if (input_text && *input_text) {
            fprintf(output, "incorrect\n");
            return;
        }
        process_tree(*tree_root, output);
        return;
    }


    if (!input_text || !*input_text || *input_text != '"') {
        fprintf(output, "incorrect\n");
        return;
    }

    input_text++;
    char *key_delimiter = find_closing_quote(input_text);
    if (!key_delimiter) {
        fprintf(output, "incorrect\n");
        return;
    }

    size_t key_size = key_delimiter - input_text;
    if (key_size == 0) {
        fprintf(output, "incorrect\n");
        return;
    }

    char *key_value = (char*)Malloc_count(key_size + 1);
    if (!key_value) {
        fprintf(output, "incorrect\n");
        return;
    }

    strncpy(key_value, input_text, key_size);
    key_value[key_size] = '\0';


    for (size_t i = 0; i < key_size - 1; i++) {
        if (key_value[i] == '\\' && key_value[i+1] == '"') {
            Free_count((void**)&key_value);
            fprintf(output, "incorrect\n");
            return;
        }
    }

    input_text = key_delimiter + 1;

    if (*input_text && !isspace(*input_text)) {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }


    while (isspace(*input_text)) {
        input_text++;
    }

    if (strcmp(cmd_buffer, "find") == 0) {
        if (*input_text) {
            Free_count((void**)&key_value);
            fprintf(output, "incorrect\n");
            return;
        }
        process_find(*tree_root, key_value, output);
        Free_count((void**)&key_value);
        return;
    } else if (strcmp(cmd_buffer, "delete") == 0) {
        if (*input_text) {
            Free_count((void**)&key_value);
            fprintf(output, "incorrect\n");
            return;
        }
        process_delete(tree_root, key_value, output);
        Free_count((void**)&key_value);
        return;
    } else if (strcmp(cmd_buffer, "insert") != 0) {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    if (!*input_text || *input_text != '"') {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    char *tmp = key_delimiter + 1;
    while (*tmp && isspace(*tmp)) tmp++;
    if (*tmp && *tmp != '"') {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    input_text++;
    char *fio_delimiter = find_closing_quote(input_text);
    if (!fio_delimiter) {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    size_t fio_size = fio_delimiter - input_text;
    if (fio_size == 0) {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    char *fio_value = (char*)Malloc_count(fio_size + 1);
    if (!fio_value) {
        Free_count((void**)&key_value);
        fprintf(output, "incorrect\n");
        return;
    }

    strncpy(fio_value, input_text, fio_size);
    fio_value[fio_size] = '\0';


    for (size_t i = 0; i < fio_size - 1; i++) {
        if (fio_value[i] == '\\' && fio_value[i+1] == '"') {
            Free_count((void**)&key_value);
            Free_count((void**)&fio_value);
            fprintf(output, "incorrect\n");
            return;
        }
    }

    input_text = fio_delimiter + 1;
    while (*input_text && isspace(*input_text)) input_text++;

    if (*input_text) {
        Free_count((void**)&key_value);
        Free_count((void**)&fio_value);
        fprintf(output, "incorrect\n");
        return;
    }

    process_insert(tree_root, key_value, fio_value, output);
    Free_count((void**)&key_value);
    Free_count((void**)&fio_value);
}
void write_memStat() {
    FILE *memstat = fopen(MEMSTAT_FILE, "w");
    if (!memstat) {
        return;
    }
    fprintf(memstat, "malloc:%d\n", malloc_count);
    fprintf(memstat, "realloc:%d\n", realloc_count);
    fprintf(memstat, "calloc:%d\n", calloc_count);
    fprintf(memstat, "free:%d\n", free_count);
    fclose(memstat);
}

FILE *try_open_input() {
    const char *var[] = {
            INPUT_FILE,
            "../input.txt",
            "input.zip",
            NULL
    };
    for (int i = 0; var[i]; i++) {
        FILE *open = fopen(var[i], "r");
        if (open) {
            fprintf(stderr, "Opened input file: %s\n", var[i]);
            return open;
        }
    }
    return NULL;
}

FILE *open_input() {
    FILE *r = try_open_input();
    if (!r) {
        fprintf(stderr, "Failed\n");
        return NULL;
    }
    return r;
}




int main() {
    FILE *open = open_input();
    FILE *output = fopen(OUTPUT_FILE, "w");
    if (!open || !output) {
        if (open) {
            fclose(open);
        }
        if (output) {
            fclose(output);
        }
        fprintf(stderr, "Failed \n");
        return 1;
    }

    Node *root = NULL;

    char line[4048];

    while (fgets(line, sizeof(line), open)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0 || strspn(line, " \t") == strlen(line)) {
            continue;
        }
        parse_command(line, &root, output);
    }

    free_node(root);
    fclose(open);
    fclose(output);
    write_memStat();
    return 0;
}
