#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;
struct Node *temp = NULL;
struct Node *newNode = NULL;

void insertb() {
    int val;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    printf("Enter the value : ");
    scanf("%d", &val);
    newNode->data = val;

    if (head == NULL) {
        newNode->next = newNode;          
        head = newNode;
        return;
    }

    temp = head;
    while (temp->next != head)            
        temp = temp->next;

    newNode->next = head;
    temp->next = newNode;                 
    head = newNode;
}

void insertend() {
    int val;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    printf("Enter the value : ");
    scanf("%d", &val);
    newNode->data = val;

    if (head == NULL) {
        newNode->next = newNode;
        head = newNode;
        return;
    }

    temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head;                 
}

void insertp() {
    int val, pos, i;

    printf("\nEnter the position to insert : ");
    scanf("%d", &pos);

    if (pos == 1) {
        insertb();
        return;
    }
    if (pos < 1 || head == NULL) {
        printf("Invalid position!!");
        return;
    }

    temp = head;
    for (i = 1; i < pos - 1 && temp->next != head; i++)
        temp = temp->next;

    if (i < pos - 1) {                   
        printf("Invalid position!!");
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    printf("Enter the value : ");
    scanf("%d", &val);
    newNode->data = val;

    newNode->next = temp->next;
    temp->next = newNode;
}

void display() {
    printf("\n-Your List-\n");
    if (head == NULL) {
        printf("List is empty");
        return;
    }

    temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to head)");
}

void deleteb() {
    struct Node *last;

    if (head == NULL) {
        printf("\nList is empty!");
        return;
    }

    temp = head;
    printf("\nNode removed is : %d", temp->data);

    if (head->next == head) {             
        head = NULL;
    } else {
        last = head;
        while (last->next != head)
            last = last->next;
        head = head->next;
        last->next = head;
    }
    free(temp);
}

void deleteend() {
    if (head == NULL) {
        printf("\nList is empty!");
        return;
    }

    if (head->next == head) {             
        printf("\nElement removed is : %d", head->data);
        free(head);
        head = NULL;
        return;
    }

    temp = head;
    while (temp->next->next != head)
        temp = temp->next;

    printf("\nElement removed is : %d", temp->next->data);
    free(temp->next);
    temp->next = head;
}

void deletep() {
    int pos, i;
    struct Node *tail;

    if (head == NULL) {
        printf("\nList is empty!");
        return;
    }

    printf("\nEnter the position to delete : ");
    scanf("%d", &pos);

    if (pos < 1) {
        printf("Invalid position!!");
        return;
    }
    if (pos == 1) {
        deleteb();
        return;
    }

    temp = head;
    for (i = 1; i < pos - 1 && temp->next != head; i++)
        temp = temp->next;

    if (i < pos - 1 || temp->next == head) {  
        printf("Invalid position!!");
        return;
    }

    tail = temp->next;
    temp->next = tail->next;
    printf("\nNode removed is : %d", tail->data);
    free(tail);
}

int main() {
    int ch;
    while (1) {
        printf("\n\n---- Circular Linked List Operations ----\n");
        printf("\n-Operations-\n");
        printf("1. Insert at beginning\n2. Insert at end\n3. Insert at position\n4. Delete at beginning\n5. Delete at end\n6. Delete at position\n7. Display\n8. Exit\n");
        printf("\nSelect an operation : ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: insertb(); break;
            case 2: insertend(); break;
            case 3: insertp(); break;
            case 4: deleteb(); break;
            case 5: deleteend(); break;
            case 6: deletep(); break;
            case 7: display(); break;
            case 8: printf("\nExiting...."); return 0;
            default: printf("\nInvalid choice! Try again!\n");
        }
    }
}