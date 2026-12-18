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

Node *create_node(int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Error: memory allocation failed\n");
        exit(1);
    }
    p->data = value;
    p->next = NULL;
    return p;
}

void list_append(Node **head, Node **tail, int value) {
    Node *p = create_node(value);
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
        list_append(&head, &tail, rand() % 201 - 100);
    return head;
}

Node *build_from_input(int n, int *valid) {
    Node *head = NULL, *tail = NULL;
    *valid = 1;
    for (int i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1 || x < -100 || x > 100) {
            *valid = 0;
            return head;
        }
        list_append(&head, &tail, x);
    }
    return head;
}

void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL");
}

void list_free(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

void find_best_window(Node *head, int k, int *best_sum, int *best_start) {
    Node *left = head;
    Node *right = head;
    int sum = 0;
    int count = 0;
    int left_index = 0;
    int first = 1;   

    while (right != NULL) {
        sum += right->data;
        count++;
        if (count > k) {
            sum -= left->data;
            left = left->next;
            left_index++;
            count--;
        }
        if (count == k) {
            if (first || sum > *best_sum) {
                *best_sum = sum;
                *best_start = left_index;
                first = 0;
            }
        }
        right = right->next;
    }
}

Node *sublist_extract(Node *head, int start, int k) {
    Node *p = head;
    for (int i = 0; i < start; i++)
        p = p->next;

    Node *new_head = NULL, *new_tail = NULL;
    for (int i = 0; i < k; i++) {
        list_append(&new_head, &new_tail, p->data);
        p = p->next;
    }
    return new_head;
}

int run_exercise(void) {
    int n, k, mode;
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
    if (mode == 0 && (n < 20 || n > 40)) {
        printf("Error: in random mode n must be between 20 and 40\n");
        return 0;
    }
    if (mode == 1 && (n < 1 || n > 40)) {
        printf("Error: in test mode n must be between 1 and 40\n");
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
            printf("Error: values must be integers between -100 and 100\n");
            list_free(head);
            return 0;
        }
    }

    int best_sum = 0, best_start = 0;
    find_best_window(head, k, &best_sum, &best_start);
    Node *sub = sublist_extract(head, best_start, k);

    printf("List: ");
    print_list(head);
    printf("\nMax sum: %d\n", best_sum);
    printf("Start index: %d\n", best_start);
    printf("Sublist: ");
    print_list(sub);
    printf("\n");

    list_free(head);
    list_free(sub);
    return 1;
}

int main(void) {
    int choice;
    for (;;) {
        printf("\n===== Exercise 2: max-sum sliding window =====\n");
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
    return 0;
}