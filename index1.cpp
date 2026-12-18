#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}




Node *node_create(int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Error: memory allocation failed\n");
        exit(1);
    }
    p->data = value;
    p->next = NULL;
    return p;
}

void append_list(Node **head, Node **tail, int value) {
    Node *p = node_create(value);
    if (*head == NULL) {
        *head = p;
        *tail = p;
    } else {
        (*tail)->next = p;
        *tail = p;
    }
}

Node *build_random_list(int n) {
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++)
        append_list(&head, &tail, rand() % 20 + 1);
    return head;
}

Node *build_from_input(int n, int *valid) {
    Node *head = NULL, *tail = NULL;
    *valid = 1;
    for (int i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1 || x < 1 || x > 20) {
            *valid = 0;
            return head;
        }
        append_list(&head, &tail, x);
    }
    return head;
}

void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL\n");
}

void free_list(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

void frequencies_count(Node *head, int freq[]) {
    for (int i = 0; i < 21; i++)
        freq[i] = 0;
    for (Node *p = head; p != NULL; p = p->next)
        freq[p->data]++;
}

int frequency_by_remove(Node **head, int k, int freq[]) {
    int removed = 0;
    Node **pp = head;
    while (*pp != NULL) {
        if (freq[(*pp)->data] == k) {
            Node *del = *pp;
            *pp = del->next;
            free(del);
            removed++;
        } else {
            pp = &((*pp)->next);
        }
    }
    return removed;
}

int run_exercise(void) {
    int n, k, mode;
    int freq[21];
    Node *head = NULL;

    printf("n : ");
    scanf("%d", &n);
    printf("k : ");
    scanf("%d", &k);
    printf("MODE : ");
    scanf("%d", &mode);
    if (mode != 0 && mode != 1) {
        printf("Error: MODE must be 0 or 1\n");
        return 0;
    }
    if (mode == 0 && (n < 50 || n > 150)) {
        printf("Error: in random mode n must be between 50 and 150\n");
        return 0;
    }
    if (mode == 1 && (n < 1 || n > 150)) {
        printf("Error: in test mode n must be between 1 and 150\n");
        return 0;
    }
    if (k < 1 || k > n) {
        printf("Error: k must be between 1 and n\n");
        return 0;
    }

    if (mode == 0) {
        unsigned int seed;
        printf("SEED : ");
        scanf("%d", &seed);
        if (seed == 1) {
            printf("Error: invalid SEED\n");
            return 0;
        }
        srand(seed);
        head = build_random_list(n);
    } else {
        int valid;
        head = build_from_input(n, &valid);
        if (!valid) {
            printf("Error: values must be integers between 1 and 20\n");
            free_list(head);
            return 0;
        }
    }

    printf("Before : \n");
    print_list(head);

    frequencies_count(head, freq);
    int removed = frequency_by_remove(&head, k, freq);

    printf("After : \n");
    print_list(head);
    printf("Removed: %d\n", removed);

    free_list(head);
    return 1;
}

int main(void) {
    int choice;
    for (;;) {
        printf("\n===== Exercise 1: remove elements with exactly k repeats =====\n");
        printf("1) Run\n2) Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin))
                break;
            printf("Invalid choice\n");
            flush_line();
            continue;
        }
        if (choice == 1) {
            printf("Input: 'n k', then MODE, then SEED (MODE 0) or n values (MODE 1)\n");
            if (!run_exercise()) {
                printf("-> Back to the menu. Choose 1 to try again.\n");
                flush_line();
            }
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice\n");
            flush_line();
        }
    }
    printf("\nBye!\n");
    system("pause");
    return 0;
}