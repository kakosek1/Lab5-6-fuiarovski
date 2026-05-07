#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* left, * right;
} Node;

Node* insert(Node* root, int val) {
    if (!root) {
        Node* n = malloc(sizeof(Node));
        n->data = val;
        n->left = n->right = NULL;
        return n;
    }
    if (val < root->data) root->left = insert(root->left, val);
    else if (val > root->data) root->right = insert(root->right, val);
    else printf("Value %d already exists, skipping.\n", val);
    return root;
}

void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void preorder(Node* root) {
    if (!root) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void dfs(Node* root) {
    if (!root) return;
    dfs(root->left);
    printf("%d ", root->data);
    dfs(root->right);
}

void bfs(Node* root) {
    if (!root) return;
    Node* queue[1024];
    int front = 0, back = 0;
    queue[back++] = root;
    while (front < back) {
        Node* cur = queue[front++];
        printf("%d ", cur->data);
        if (cur->left)  queue[back++] = cur->left;
        if (cur->right) queue[back++] = cur->right;
    }
}

void search(Node* root, int val) {
    if (!root) {
        printf("-> not found\n");
        return;
    }
    printf("[%d] ", root->data);
    if (val == root->data) {
        printf("-> found!\n");
    }
    else if (val < root->data) {
        printf("-> left ");
        search(root->left, val);
    }
    else {
        printf("-> right ");
        search(root->right, val);
    }
}

Node* find_min(Node* root) {
    while (root->left) root = root->left;
    return root;
}

Node* find_max(Node* root) {
    while (root->right) root = root->right;
    return root;
}

Node* delete_node(Node* root, int val) {
    if (!root) {
        printf("Value %d not found.\n", val);
        return NULL;
    }

    if (val < root->data) {
        root->left = delete_node(root->left, val);
    }
    else if (val > root->data) {
        root->right = delete_node(root->right, val);
    }
    else {
        if (!root->left && !root->right) {
            free(root);
            return NULL;
        }
        if (!root->left) {
            Node* tmp = root->right;
            free(root);
            return tmp;
        }
        if (!root->right) {
            Node* tmp = root->left;
            free(root);
            return tmp;
        }
        Node* successor = find_min(root->right);
        root->data = successor->data;
        root->right = delete_node(root->right, successor->data);
    }

    return root;
}

int height(Node* root) {
    if (!root) return 0;
    int left_h = height(root->left);
    int right_h = height(root->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

void save_tree(Node* root, FILE* f) {
    if (!root) {
        fprintf(f, "# ");
        return;
    }
    fprintf(f, "%d ", root->data);
    save_tree(root->left, f);
    save_tree(root->right, f);
}

Node* load_tree(FILE* f) {
    char buf[32];
    if (fscanf_s(f, "%s", buf, sizeof(buf)) != 1) return NULL;
    if (buf[0] == '#') return NULL;

    Node* n = malloc(sizeof(Node));
    n->data = atoi(buf);
    n->left = load_tree(f);
    n->right = load_tree(f);
    return n;
}

Node* input_tree() {
    Node* root = NULL;
    int n, val;

    printf("Enter number of elements: ");
    if (scanf_s("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return NULL;
    }

    printf("Enter %d values: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf_s("%d", &val) != 1) {
            printf("Invalid input. Clearing tree.\n");
            free_tree(root);
            while (getchar() != '\n');
            return NULL;
        }
        root = insert(root, val);
    }

    return root;
}

void print_menu() {
    printf("\nBST MENU\n");
    printf("1.  Insert element\n");
    printf("2.  Preorder (NLR)\n");
    printf("3.  DFS / Inorder (LNR)\n");
    printf("4.  BFS\n");
    printf("5.  Search element\n");
    printf("6.  Delete element\n");
    printf("7.  Min / Max\n");
    printf("8.  Tree height\n");
    printf("9.  Save tree to file\n");
    printf("10. Load tree from file\n");
    printf("11. Clear tree\n");
    printf("0.  Exit\n");
    printf("Choice: ");
}

int main() {
    Node* root = NULL;
    int choice, val;
    char filename[256];

    printf("=== Initial tree input ===\n");
    root = input_tree();
    if (!root) {
        printf("Failed to build tree. Exiting.\n");
        return 1;
    }
    printf("Tree built successfully.\n");

    while (1) {
        print_menu();

        if (scanf_s("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter value to insert: ");
            if (scanf_s("%d", &val) != 1) {
                printf("Invalid value.\n");
                while (getchar() != '\n');
                break;
            }
            root = insert(root, val);
            printf("Inserted %d.\n", val);
            break;

        case 2:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("Preorder (NLR): ");
            preorder(root);
            printf("\n");
            break;

        case 3:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("DFS / Inorder (LNR): ");
            dfs(root);
            printf("\n");
            break;

        case 4:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("BFS: ");
            bfs(root);
            printf("\n");
            break;

        case 5:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("Enter search key: ");
            if (scanf_s("%d", &val) != 1) {
                printf("Invalid value.\n");
                while (getchar() != '\n');
                break;
            }
            printf("Search path: ");
            search(root, val);
            break;

        case 6:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("Enter value to delete: ");
            if (scanf_s("%d", &val) != 1) {
                printf("Invalid value.\n");
                while (getchar() != '\n');
                break;
            }
            root = delete_node(root, val);
            printf("Deleted %d.\n", val);
            break;

        case 7:
            if (!root) { printf("Tree is empty.\n"); break; }
            printf("Min: %d\n", find_min(root)->data);
            printf("Max: %d\n", find_max(root)->data);
            break;

        case 8:
            printf("Tree height: %d\n", height(root));
            break;

        case 9: {
            printf("Enter filename to save: ");
            scanf_s("%s", filename, sizeof(filename));
            FILE* fout = fopen(filename, "w");
            if (!fout) { printf("Cannot open file.\n"); break; }
            save_tree(root, fout);
            fclose(fout);
            printf("Tree saved to %s.\n", filename);
            break;
        }

        case 10: {
            printf("Enter filename to load: ");
            scanf_s("%s", filename, sizeof(filename));
            FILE* fin = fopen(filename, "r");
            if (!fin) { printf("Cannot open file.\n"); break; }
            free_tree(root);
            root = load_tree(fin);
            fclose(fin);
            printf("Tree loaded from %s.\n", filename);
            break;
        }

        case 11:
            free_tree(root);
            root = NULL;
            printf("Tree cleared. Please build a new one.\n");
            root = input_tree();
            if (!root) {
                printf("Failed to build tree. Exiting.\n");
                return 1;
            }
            printf("Tree built successfully.\n");
            break;

        case 0:
            free_tree(root);
            printf("Tree memory freed. Bye.\n");
            return 0;

        default:
            printf("Unknown option.\n");
            break;
        }
    }
}