#include <stdio.h>
#include <stdlib.h> 

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};
struct Node *head = NULL;
struct Node *temp = NULL;
struct Node *newNode = NULL;

int readNode() {
    int val;
    printf("\nEnter the value : ");
    scanf("%d", &val);
    return val;
}

void insertb() {
    int val = readNode();
    newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode -> data = val;
    newNode -> prev = NULL;
    if(head == NULL) { 
        newNode -> next = NULL;
        head = newNode;
        return;
    }
    newNode -> next = head;
    head -> prev = newNode;
    head = newNode;
}

void inserte() {
    int val = readNode();
    if(head == NULL) {
        newNode = (struct Node *)malloc(sizeof(struct Node));
        if(newNode == NULL) {
            printf("\nMemory allocation failed\n");
            return;
        }
        newNode -> data = val;
        newNode -> prev = NULL;
        newNode -> next = NULL;
        head = newNode;
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if(newNode == NULL) {
        printf("\nMemory allocation failed\n");
        return;
    }
    newNode -> data = val;
    newNode -> next = NULL;

    temp = head;
    while(temp -> next != NULL) {
        temp = temp -> next; 
    }
    temp -> next = newNode;
    newNode -> prev = temp;
}

void insertp() {
    int val = readNode();
    int pos;
    printf("\nEnter the position : ");
    scanf("%d", &pos); 
    if(pos == 1) {
        newNode = (struct Node *)malloc(sizeof(struct Node));
        if(newNode == NULL) {
            printf("\nMemory allocation failed\n");
            return;
        }
        newNode -> data = val;
        newNode -> prev = NULL;
        newNode -> next = head;
        if(head != NULL) {
            head -> prev = newNode;
        }
        head = newNode;
        return;
    }

    if(pos < 1 || head == NULL) {
        printf("\nInvalid position\n");
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if(newNode == NULL) {
        printf("\nMemory allocation failed\n");
        return;
    }
    newNode -> data = val; 
    temp = head;
    for(int i = 0; i < pos - 1 && temp != NULL; i++) {
        temp = temp -> next;
    }
    if(temp == NULL) {
        printf("\nPosition exceeds list length\n");
        free(newNode);
        return;
    }

    newNode -> next = temp -> next;
    newNode -> prev = temp;

    if(temp -> next != NULL) {
        temp -> next -> prev = newNode;
    }
    
    temp -> next = newNode;
}

void display() {
    if(head == NULL) {
        printf("\nList is empty\n");
        return;
    }
    temp = head;
    printf("\nDoubly linked list: ");
    while(temp != NULL) {
        printf("%d ", temp -> data);
        temp = temp -> next;
    }
    printf("\n");
}

int main() {
    int choice;
    while(1) {
        printf("\n1. Insert at beginning\n2. Insert at end\n3. Insert at position\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                insertb();
                break;
            case 2:
                inserte();
                break;
            case 3:
                insertp();
                break;
            case 4:
                display();
                break;
            case 5:
                return 0;
            
            default:
                printf("\nInvalid choice\n");
        }
    }
}