#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <stdlib.h>
#endif


#define CAPACITY 8
#define MAX_NAME 31
#define MAX_OPS 100

char queue[CAPACITY][MAX_NAME];
int front, rear, count;

struct Op {
    char type;
    char name[MAX_NAME];
};

struct Op undoStack[MAX_OPS];
struct Op redoStack[MAX_OPS];
int undoTop, redoTop;

void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void enqueue(const char *name) {           
    rear = (rear + 1) % CAPACITY;
    strcpy(queue[rear], name);
    count++;
}

void dequeue(char *name) {          
    strcpy(name, queue[front]);
    front = (front + 1) % CAPACITY;
    count--;
}

void print_queue(void) {
    if (count == 0) {
        printf("The queue is empty.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        if (i > 0)
            printf(", ");
        printf("%s", queue[(front + i) % CAPACITY]);
    }
    printf("\n");
}

void do_register(const char *name) {
    if (count == CAPACITY) {
        printf("Capacity is full.\n");
        return;
    }
    enqueue(name);
    undoStack[undoTop].type = 'R';
    strcpy(undoStack[undoTop].name, name);
    undoTop++;
    redoTop = 0;
}

void do_call(void) {
    if (count == 0) {
        printf("The patient is not in the queue.\n");
        return;
    }
    undoStack[undoTop].type = 'C';
    dequeue(undoStack[undoTop].name);
    undoTop++;
    redoTop = 0;
}

void do_undo(void) {
    if (undoTop == 0) {
        printf("There is no operation to restore it.\n");
        return;
    }
    undoTop--;
    struct Op op = undoStack[undoTop];
    if (op.type == 'R') {
        rear = (rear - 1 + CAPACITY) % CAPACITY;
        count--;
    } else {
        front = (front - 1 + CAPACITY) % CAPACITY;
        strcpy(queue[front], op.name);
        count++;
    }
    redoStack[redoTop] = op;
    redoTop++;
}

void do_redo(void) {
    if (redoTop == 0) {
        printf("There is no operation for repetition.\n");
        return;
    }
    redoTop--;
    struct Op op = redoStack[redoTop];
    if (op.type == 'R') {
        enqueue(op.name);
    } else {
        char tmp[MAX_NAME];
        dequeue(tmp);
    }
    undoStack[undoTop] = op;
    undoTop++;
}

int run_exercise(void) {
    int m;
    if (scanf("%d", &m) != 1 || m < 1 || m > 100) {
        printf("Error: The number of commands must be a value between 1 and 100.\n");
        return 0;
    }

    front = 0;
    rear = CAPACITY - 1;
    count = 0;
    undoTop = 0;
    redoTop = 0;

    for (int i = 0; i < m; i++) {
        char cmd[50];
        printf("cmd : ");
        if (scanf("%49s", cmd) != 1) {
            printf("Error: Input is incomplete\n");
            return 0;
        }

        if (strcmp(cmd, "Register") == 0) {
            char name[MAX_NAME];

            printf("Name : ");
            if (scanf("%30s", name) != 1) {
                printf("Error: Patient name not found\n");
                return 0;
            }
            do_register(name);
        } else if (strcmp(cmd, "Call") == 0) {
            do_call();
        } else if (strcmp(cmd, "Undo") == 0) {
            do_undo();
        } else if (strcmp(cmd, "Redo") == 0) {
            do_redo();
        } else if (strcmp(cmd, "Print") == 0) {
            print_queue();
        } else {
            printf("The command is invalid.\n");
        }
        printf("\n=============\n");
    }
    return 1;
}

int main(void) {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    int choice;
    for (;;) {
        printf("\n===== Exercise 3: clinic queue with Undo/Redo =====\n");
        printf("1) Run\n2) Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin))
                break;
            printf("Invalid choice\n");
            flush_line();
            continue;
        }
        if (choice == 1) {
            printf("Input: m, then m commands (Register <name>, Call, Undo, Redo, Print)\n");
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