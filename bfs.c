#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

struct node* Create_Newnode(int data) {
    struct node* newnode = malloc(sizeof(struct node));
    if(newnode == NULL) {
        return NULL;
    }
    newnode->data = data;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct node* create_tree(int *input_ok) {
    int value;
    printf("enter data (-1 for no node):");
    if(scanf("%d", &value) != 1) {
        fprintf(stderr, "Invalid or incomplete tree input.\n");
        *input_ok = 0;
        return NULL;
    }
    if(value == -1 ){
        return NULL;
    }
    struct node* newnode = Create_Newnode(value);
    if(newnode == NULL) {
        fprintf(stderr, "Unable to allocate memory for tree node.\n");
        *input_ok = 0;
        return NULL;
    }
    printf("left child of %d ",value);
    newnode->left = create_tree(input_ok);
    if(!*input_ok) {
        return newnode;
    }
    printf("right child of %d ",value);
    newnode->right = create_tree(input_ok);
    return newnode;
}

void free_tree(struct node* root) {
    if(root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int enqueue(struct node*** queue, size_t* capacity, size_t* rear, struct node* node) {
    if(*rear == *capacity) {
        size_t new_capacity = *capacity == 0 ? 16 : *capacity * 2;
        if(new_capacity < *capacity || new_capacity > (size_t)-1 / sizeof **queue) {
            return 0;
        }
        struct node** new_queue = realloc(*queue, new_capacity * sizeof **queue);
        if(new_queue == NULL) {
            return 0;
        }
        *queue = new_queue;
        *capacity = new_capacity;
    }
    (*queue)[(*rear)++] = node;
    return 1;
}

int bfs(struct node* root) {
    if(root == NULL){
        return 1;
    }
    struct node** queue = NULL;
    size_t capacity = 0, front = 0, rear = 0;
    if(!enqueue(&queue, &capacity, &rear, root)) {
        fprintf(stderr, "Unable to allocate memory for BFS queue.\n");
        return 0;
    }
    while(front < rear) {
        struct node* current = queue[front++];
        printf("\n\t%d",current -> data);
        if(current->left != NULL){
            if(!enqueue(&queue, &capacity, &rear, current->left)) {
                fprintf(stderr, "\nUnable to grow BFS queue.\n");
                free(queue);
                return 0;
            }
        }
        if(current ->right != NULL){
            if(!enqueue(&queue, &capacity, &rear, current->right)) {
                fprintf(stderr, "\nUnable to grow BFS queue.\n");
                free(queue);
                return 0;
            }
        }
    }
    free(queue);
    return 1;
}


int main()
{
    int input_ok = 1;
    struct node* root = create_tree(&input_ok);

    if(!input_ok) {
        free_tree(root);
        return 1;
    }

    printf("\nBFS Traversal: ");

    int traversal_ok = bfs(root);
    free_tree(root);

    return traversal_ok ? 0 : 1;
}

