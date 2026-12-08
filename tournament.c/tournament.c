
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Team {
    int id;
    char name[50];
    char sport[30];

    struct Team *left;
    struct Team *right;
};

// Create a new team node
struct Team* createTeam(int id, char name[], char sport[]) {

    struct Team *newNode = (struct Team*)malloc(sizeof(struct Team));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->id = id;
    strcpy(newNode->name, name);
    strcpy(newNode->sport, sport);

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Insert team into Binary Search Tree
struct Team* insertTeam(struct Team *root, int id,
                         char name[], char sport[]) {

    if (root == NULL) {
        printf("Team registered successfully!\n");
        return createTeam(id, name, sport);
    }

    if (id < root->id) {
        root->left = insertTeam(root->left, id, name, sport);
    }
    else if (id > root->id) {
        root->right = insertTeam(root->right, id, name, sport);
    }
    else {
        printf("Team ID already exists!\n");
    }

    return root;
}

// Display teams using Inorder Traversal
void inorder(struct Team *root) {

    if (root != NULL) {
        inorder(root->left);

        printf("\nID: %d | Team: %s | Sport: %s",
               root->id, root->name, root->sport);

        inorder(root->right);
    }
}


void preorder(struct Team *root) {

    if (root != NULL) {
        printf("\nID: %d | Team: %s | Sport: %s",
               root->id, root->name, root->sport);

        preorder(root->left);
        preorder(root->right);
    }
}
void postorder(struct Team *root) {

    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);

        printf("\nID: %d | Team: %s | Sport: %s",
               root->id, root->name, root->sport);
    }
}


struct Team* searchTeam(struct Team *root, int id) {

    if (root == NULL || root->id == id) {
        return root;
    }

    if (id < root->id) {
        return searchTeam(root->left, id);
    }

    return searchTeam(root->right, id);
}


struct Team* findMin(struct Team *root) {

    while (root != NULL && root->left != NULL) {
        root = root->left;
    }

    return root;
}


struct Team* deleteTeam(struct Team *root, int id) {

    if (root == NULL) {
        return NULL;
    }

    if (id < root->id) {
        root->left = deleteTeam(root->left, id);
    }
    else if (id > root->id) {
        root->right = deleteTeam(root->right, id);
    }
    else {

        
        if (root->left == NULL) {
            struct Team *temp = root->right;
            free(root);
            return temp;
        }

        
        else if (root->right == NULL) {
            struct Team *temp = root->left;
            free(root);
            return temp;
        }

        // Node has two children
        struct Team *temp = findMin(root->right);

        root->id = temp->id;
        strcpy(root->name, temp->name);
        strcpy(root->sport, temp->sport);

        root->right = deleteTeam(root->right, temp->id);
    }

    return root;
}


int countTeams(struct Team *root) {

    if (root == NULL) {
        return 0;
    }

    return 1 + countTeams(root->left)
             + countTeams(root->right);
}


void freeTree(struct Team *root) {

    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}


int main() {

    struct Team *root = NULL;

    int choice, id;
    char name[50], sport[30];

    do {

        printf("\n\n====================================");
        printf("\n     TOURNAMENT MANAGEMENT SYSTEM");
        printf("\n====================================");

        printf("\n1. Register New Team");
        printf("\n2. Display All Teams (Inorder)");
        printf("\n3. Search Team");
        printf("\n4. Delete Team");
        printf("\n5. Preorder Traversal");
        printf("\n6. Postorder Traversal");
        printf("\n7. Count Total Teams");
        printf("\n8. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter Team ID: ");
                scanf("%d", &id);

                printf("Enter Team Name: ");
                scanf(" %49[^\n]", name);

                printf("Enter Sport Name: ");
                scanf(" %29[^\n]", sport);

                root = insertTeam(root, id, name, sport);
                break;

            case 2:
                if (root == NULL) {
                    printf("\nNo teams registered yet!");
                } else {
                    printf("\n--- Registered Teams ---\n");
                    inorder(root);
                }
                break;

            case 3:
                printf("Enter Team ID to search: ");
                scanf("%d", &id);

                struct Team *found;
                found = searchTeam(root, id);

                if (found != NULL) {
                    printf("\nTeam Found!");
                    printf("\nID: %d", found->id);
                    printf("\nName: %s", found->name);
                    printf("\nSport: %s", found->sport);
                } else {
                    printf("\nTeam not found!");
                }
                break;

            case 4:
                printf("Enter Team ID to delete: ");
                scanf("%d", &id);

                if (searchTeam(root, id) != NULL) {
                    root = deleteTeam(root, id);
                    printf("Team deleted successfully!");
                } else {
                    printf("Team not found!");
                }
                break;

            case 5:
                printf("\n--- Preorder Traversal ---");
                preorder(root);
                break;

            case 6:
                printf("\n--- Postorder Traversal ---");
                postorder(root);
                break;

            case 7:
                printf("\nTotal Registered Teams: %d",
                       countTeams(root));
                break;

            case 8:
                printf("\nThank you for using the system!");
                break;

            default:
                printf("\nInvalid choice! Try again.");
        }

    } while (choice != 8);

    freeTree(root);

    return 0;
}
