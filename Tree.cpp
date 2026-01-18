#include <stdio.h>
#include <stdlib.h>


typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;


TreeNode* createNode(int val);
void insertNode(TreeNode** root, int val);
void deleteRoot(TreeNode** root);
void preorderTraversal(TreeNode* root);
void inorderTraversal(TreeNode* root);
void postorderTraversal(TreeNode* root);
void levelOrderTraversal(TreeNode* root);
void freeTree(TreeNode* root);


TreeNode* createNode(int val) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->val = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}


void insertNode(TreeNode** root, int val) {
    // If tree is empty, create root
    if (*root == NULL) {
        *root = createNode(val);
        printf("Root node %d created.\n", val);
        return;
    }

    
    TreeNode* current = *root;
    TreeNode* parent = NULL;
    while (current != NULL) {
        parent = current;
        if (val < current->val) {
            current = current->left;
        } 
        
        else {
            current = current->right;
        }
    }

    // Create and attach new node
    if (val < parent->val) {
        parent->left = createNode(val);
        printf("Node %d inserted to the left of %d.\n", val, parent->val);
    } else {
        parent->right = createNode(val);
        printf("Node %d inserted to the right of %d.\n", val, parent->val);
    }
}

// Delete the root node
void deleteRoot(TreeNode** root) {
    if (*root == NULL) {
        printf("Tree is already empty.\n");
        return;
    }

    // If root has no children
    if ((*root)->left == NULL && (*root)->right == NULL) {
        printf("Deleted root node %d.\n", (*root)->val);
        free(*root);
        *root = NULL;
        return;
    }

    // Determine which child becomes the new root
    TreeNode* newRoot;
    if ((*root)->left != NULL) {
        newRoot = (*root)->left;
        printf("New root set to left child.\n");
    } else {
        newRoot = (*root)->right;
        printf("New root set to right child.\n");
    }

    
    free(*root);
    *root = newRoot;
}


void preorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    printf("%d ", root->val);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}


void inorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    inorderTraversal(root->left);
    printf("%d ", root->val);
    inorderTraversal(root->right);
}


void postorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf("%d ", root->val);
}


void levelOrderTraversal(TreeNode* root) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    
    TreeNode* queue[100];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSize = rear - front;
        
        // Process current level
        for (int i = 0; i < levelSize; i++) {
            TreeNode* current = queue[front++];
            printf("%d ", current->val);

            // Enqueue children
            if (current->left)
                queue[rear++] = current->left;
            if (current->right)
                queue[rear++] = current->right;
        }
        printf("\n");
    }
}

// Free all memory allocated for the tree
void freeTree(TreeNode* root) {
    if (root == NULL) return;
    
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    TreeNode* root = NULL;
    int choice, val;

    while (1) {
        printf("\n--- Binary Search Tree Operations ---\n");
        printf("1. Insert Node\n");
        printf("2. Delete Root\n");
        printf("3. Preorder Traversal\n");
        printf("4. Inorder Traversal\n");
        printf("5. Postorder Traversal\n");
        printf("6. Level Order Traversal\n");
        printf("7. Exit\n");
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                insertNode(&root, val);
                break;
            case 2:
                deleteRoot(&root);
                break;
            case 3:
                printf("Preorder Traversal: ");
                preorderTraversal(root);
                printf("\n");
                break;
            case 4:
                printf("Inorder Traversal: ");
                inorderTraversal(root);
                printf("\n");
                break;
            case 5:
                printf("Postorder Traversal: ");
                postorderTraversal(root);
                printf("\n");
                break;
            case 6:
                printf("Level Order Traversal:\n");
                levelOrderTraversal(root);
                break;
            case 7:
                freeTree(root);
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
