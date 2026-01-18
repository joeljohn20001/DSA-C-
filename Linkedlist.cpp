#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Animal {
    int id;
    char name[50];
    char species[50];
    struct Animal* next;
};

struct Animal* createAnimal(int id, char name[], char species[]) {
    struct Animal* newAnimal = (struct Animal*)malloc(sizeof(struct Animal));
    newAnimal->id = id;
    strcpy(newAnimal->name, name);
    strcpy(newAnimal->species, species);
    newAnimal->next = NULL;
    return newAnimal;
}

void addAnimal(struct Animal** head, int id, char name[], char species[]) {
    struct Animal* newAnimal = createAnimal(id, name, species);
    if (*head == NULL) {
        *head = newAnimal;
    } else {
        struct Animal* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newAnimal;
    }
}

void displayAnimals(struct Animal* head) {
    if (head == NULL) {
        printf("No animals in the sanctuary.\n");
        return;
    }
    struct Animal* temp = head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s, Species: %s\n", temp->id, temp->name, temp->species);
        temp = temp->next;
    }
}

void searchAnimal(struct Animal* head, int id) {
    struct Animal* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Found: ID: %d, Name: %s, Species: %s\n", temp->id, temp->name, temp->species);
            return;
        }
        temp = temp->next;
    }
    printf("Animal with ID %d not found.\n", id);
}

void deleteAnimal(struct Animal** head, int id) {
    struct Animal* temp = *head;
    struct Animal* prev = NULL;

    if (temp != NULL && temp->id == id) {
        *head = temp->next;
        free(temp);
        printf("Animal with ID %d deleted.\n", id);
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Animal with ID %d not found.\n", id);
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Animal with ID %d deleted.\n", id);
}

int main() {
    struct Animal* head = NULL;
    int choice, id;
    char name[50], species[50];

    while (1) {
        printf("1. Add Animal\n2. Display Animals\n3. Search Animal\n4. Delete Animal\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID, Name, and Species: ");
                scanf("%d", &id);
                scanf("%49s %49s", name, species);
                if (id <= 0 || strlen(name) == 0 || strlen(species) == 0) {
                    printf("Invalid input. Please try again.\n");
                    break;
                }
                addAnimal(&head, id, name, species);
                break;

            case 2:
                displayAnimals(head);
                break;

            case 3:
                printf("Enter Animal ID to search: ");
                scanf("%d", &id);
                searchAnimal(head, id);
                break;

            case 4:
                printf("Enter Animal ID to delete: ");
                scanf("%d", &id);
                deleteAnimal(&head, id);
                break;

            case 5:
                exit(0);
                break;

            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}

