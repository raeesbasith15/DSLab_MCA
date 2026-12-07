#include <stdio.h>

#define MAX 32

int n;                       
int A[MAX], B[MAX], R[MAX];

void clear(int s[]) {
    for (int i = 0; i < n; i++)
        s[i] = 0;
}

void readSet(int s[], char name) {
    int k, e;

    clear(s);
    printf("\nEnter number of elements in set %c : ", name);
    scanf("%d", &k);

    printf("Enter the elements (1 to %d) : ", n);
    for (int i = 0; i < k; i++) {
        scanf("%d", &e);
        if (e < 1 || e > n)
            printf("%d is outside the universe, ignored.\n", e);
        else
            s[e - 1] = 1;                 // set the bit
    }
}

void display(int s[], const char *name) {
    int empty = 1;

    printf("\n%s  bit string : ", name);
    for (int i = 0; i < n; i++)
        printf("%d", s[i]);

    printf("\n%s  set        : { ", name);
    for (int i = 0; i < n; i++) {
        if (s[i]) {
            printf("%d ", i + 1);
            empty = 0;
        }
    }
    if (empty) printf("(empty) ");
    printf("}\n");
}

void unionSet() {
    for (int i = 0; i < n; i++)
        R[i] = A[i] | B[i];
    display(R, "A U B");
}

void intersectSet() {
    for (int i = 0; i < n; i++)
        R[i] = A[i] & B[i];
    display(R, "A ^ B");
}

int main() {
    int ch;

    printf("Enter size of universal set (max %d) : ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid size!\n");
        return 1;
    }

    clear(A);
    clear(B);

    while (1) {
        printf("\n---- Set Operations using Bit String ----\n");
        printf("1. Read set A\n2. Read set B\n3. Display A and B\n");
        printf("4. Union\n5. Intersection\n6. Exit\n");
        printf("\nSelect an operation : ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: readSet(A, 'A'); break;
            case 2: readSet(B, 'B'); break;
            case 3: display(A, "A"); display(B, "B"); break;
            case 4: unionSet(); break;
            case 5: intersectSet(); break;
            case 6: printf("\nExiting...."); return 0;
            default: printf("\nInvalid choice! Try again!\n");
        }
    }
}