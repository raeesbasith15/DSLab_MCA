#include<stdio.h>
#include<stdlib.h>
struct node {
    int data;
    struct node *left;
    struct node *right;
};
struct node* create(int value){
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode -> data = value;
    newnode ->left = NULL;
    newnode ->right = NULL;
    return newnode;
}
struct node* insert(struct node* root,int value) {
    if(root == NULL) {
        return create(value);
    }
    if(root ->data > value){
        root->left = insert(root->left,value);
    }
    else if(root ->data < value) {
        root->right = insert(root->right,value);
    }
    return root;
}

struct node* search(struct node* root,int value) {
    if(root == NULL || root -> data == value){
        return root;
    }
    if(root ->data > value) {
        return search(root->left,value);
    }
    else{
        return search(root->right,value);
    }
}

struct node* findmin(struct node* root) {
    while(root -> left != NULL){
        root = root->left;
    }
    return root;
}

struct node* delete(struct node* root,int value) {
    if(root == NULL){
        return root;
    }
    if(root->data > value){
        root->left =  delete(root->left,value);
    }
    else if(root ->data < value){
        root -> right = delete(root->right,value);
    }
    else{
        if(root->left == NULL) {
            struct node* temp = root->right;
            free(root);
            return temp; 
        }
        if(root->right == NULL){
            struct node* temp = root->left;
            free(root);
            return temp;
        }
        struct node* temp = findmin(root->right);
        root->data = temp -> data;
        root->right = delete(root->right,temp->data);
    }
    return root;
}
void preorder(struct node* root) {
    if(root == NULL){
        return ;
    }
    printf("%d-",root->data);
    preorder(root->left);
    preorder(root->right);
}
void inorder(struct node* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);
    printf("%d-",root->data);
    inorder(root->right);
}
void postorder(struct node* root) {
    if(root == NULL) {
        return ;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d-",root->data);
}
int main() {
    struct node *root = NULL;
    struct node *result;
    int choice, value;

    while(1) {
        printf("\n\n--- BST OPERATIONS ---");
        printf("\n1. Insert");
        printf("\n2. Search");
        printf("\n3. Delete");
        printf("\n4. Inorder Traversal");
        printf("\n5. Preorder Traversal");
        printf("\n6. Postorder Traversal");
        printf("\n7. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                root = insert(root, value);
                printf("Value inserted.");
                break;

            case 2:
                printf("Enter value to search: ");
                scanf("%d", &value);

                result = search(root, value);

                if(result != NULL)
                    printf("Value found.");
                else
                    printf("Value not found.");
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);

                if(search(root, value) != NULL) {
                    root = delete(root, value);
                    printf("Value deleted.");
                }
                else {
                    printf("Value not found.");
                }
                break;

            case 4:
                printf("Inorder: ");
                inorder(root);
                break;

            case 5:
                printf("Preorder: ");
                preorder(root);
                break;

            case 6:
                printf("Postorder: ");
                postorder(root);
                break;

            case 7:
                exit(0);

            default:
                printf("Invalid choice.");
        }
    }

    return 0;
}