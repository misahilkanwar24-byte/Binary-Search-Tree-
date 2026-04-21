#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for BST Node
struct Node {
    int roll;
    char name[50];
    float marks;
    struct Node *left, *right;
};

// Create new node
struct Node* createNode(int roll, char name[], float marks) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->roll = roll;
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert into BST
struct Node* insert(struct Node* root, int roll, char name[], float marks) {
    if (root == NULL)
        return createNode(roll, name, marks);

    if (roll < root->roll)
        root->left = insert(root->left, roll, name, marks);
    else if (roll > root->roll)
        root->right = insert(root->right, roll, name, marks);

    return root;
}

// Inorder traversal (sorted)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("\nRoll: %d | Name: %s | Marks: %.2f", root->roll, root->name, root->marks);
        inorder(root->right);
    }
}

// Search
void search(struct Node* root, int roll) {
    if (root == NULL) {
        printf("\nStudent not found!");
        return;
    }

    if (roll == root->roll) {
        printf("\nFound -> Roll: %d | Name: %s | Marks: %.2f",
               root->roll, root->name, root->marks);
    } else if (roll < root->roll) {
        search(root->left, roll);
    } else {
        search(root->right, roll);
    }
}

// Find minimum node
struct Node* findMin(struct Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Delete node
struct Node* deleteNode(struct Node* root, int roll) {
    if (root == NULL)
        return NULL;

    if (roll < root->roll) {
        root->left = deleteNode(root->left, roll);
    } else if (roll > root->roll) {
        root->right = deleteNode(root->right, roll);
    } else {
        // Node found
        if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }

        struct Node* temp = findMin(root->right);
        root->roll = temp->roll;
        strcpy(root->name, temp->name);
        root->marks = temp->marks;
        root->right = deleteNode(root->right, temp->roll);
    }
    return root;
}

// Count nodes
int count(struct Node* root) {
    if (root == NULL)
        return 0;
    return 1 + count(root->left) + count(root->right);
}

// Main function
int main() {
    struct Node* root = NULL;
    int choice, roll;
    char name[50];
    float marks;

    while (1) {
        printf("\n\n--- Student BST Menu ---");
        printf("\n1. Insert");
        printf("\n2. Display");
        printf("\n3. Search");
        printf("\n4. Delete");
        printf("\n5. Count Students");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Roll, Name, Marks: ");
                scanf("%d %s %f", &roll, name, &marks);
                root = insert(root, roll, name, marks);
                break;

            case 2:
                printf("\nStudent List (Sorted):");
                inorder(root);
                break;

            case 3:
                printf("Enter roll to search: ");
                scanf("%d", &roll);
                search(root, roll);
                break;

            case 4:
                printf("Enter roll to delete: ");
                scanf("%d", &roll);
                root = deleteNode(root, roll);
                break;

            case 5:
                printf("\nTotal Students: %d", count(root));
                break;

            case 6:
                exit(0);

            default:
                printf("\nInvalid choice!");
        }
    }
}
