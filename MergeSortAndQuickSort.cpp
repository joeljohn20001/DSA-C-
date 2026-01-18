#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_NAME_LEN 50

typedef struct Animal {
    int id;
    char name[MAX_NAME_LEN];
    int age;
    struct Animal *next;
} Animal;

int comparisons = 0;
int dataTransfers = 0;

Animal* getTail(Animal *head);
Animal* createAnimal(int id, const char* name, int age);
Animal* generateRandomAnimals(int numAnimals);
void printAnimals(Animal *head);
Animal* merge(Animal* left, Animal* right);
Animal* mergeSort(Animal* head);
Animal* partition(Animal *head, Animal *end, Animal **newHead, Animal **newEnd);
Animal* quickSortRec(Animal *head, Animal *end);
Animal* quickSort(Animal *head);
void writeToFile(Animal *head, const char *filename);
Animal* readFromFile(const char *filename);
void displayMenu();
void clearInputBuffer();

Animal* createAnimal(int id, const char* name, int age) {
    Animal *newAnimal = (Animal*)malloc(sizeof(Animal));
    if (newAnimal == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    newAnimal->id = id;
    strncpy(newAnimal->name, name, MAX_NAME_LEN);
    newAnimal->age = age;
    newAnimal->next = NULL;
    return newAnimal;
}

Animal* generateRandomAnimals(int numAnimals) {
    if (numAnimals <= 0) {
        printf("Number of animals must be positive.\n");
        return NULL;
    }
    Animal *head = NULL, *tail = NULL;
    for (int i = 0; i < numAnimals; i++) {
        int id = i + 1;
        char name[MAX_NAME_LEN];
        snprintf(name, MAX_NAME_LEN, "Animal%d", id);
        int age = rand() % 20 + 1;
        Animal *newAnimal = createAnimal(id, name, age);
        if (head == NULL) {
            head = tail = newAnimal;
        } else {
            tail->next = newAnimal;
            tail = newAnimal;
        }
    }
    return head;
}

void printAnimals(Animal *head) {
    if (head == NULL) {
        printf("No animals to display.\n");
        return;
    }
    Animal *temp = head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s, Age: %d\n", temp->id, temp->name, temp->age);
        temp = temp->next;
    }
}

Animal* merge(Animal* left, Animal* right) {
    Animal *result = NULL;
    if (left == NULL) return right;
    if (right == NULL) return left;
    if (left->age <= right->age) {
        result = left;
        left = left->next;
        comparisons++;
    } else {
        result = right;
        right = right->next;
        comparisons++;
    }
    Animal *current = result;
    while (left != NULL && right != NULL) {
        if (left->age <= right->age) {
            current->next = left;
            left = left->next;
        } else {
            current->next = right;
            right = right->next;
        }
        current = current->next;
        comparisons++;
    }
    if (left != NULL) current->next = left;
    else current->next = right;
    return result;
}

Animal* mergeSort(Animal* head) {
    if (head == NULL || head->next == NULL) return head;
    Animal *mid = head, *fast = head->next;
    while (fast != NULL && fast->next != NULL) {
        mid = mid->next;
        fast = fast->next->next;
    }
    Animal *left = head, *right = mid->next;
    mid->next = NULL;
    left = mergeSort(left);
    right = mergeSort(right);
    return merge(left, right);
}

Animal* partition(Animal *head, Animal *end, Animal **newHead, Animal **newEnd) {
    Animal *pivot = end, *prev = NULL, *cur = head, *tail = pivot;
    while (cur != pivot) {
        comparisons++;
        if (cur->age < pivot->age) {
            if (*newHead == NULL) *newHead = cur;
            prev = cur;
            cur = cur->next;
        } else {
            if (prev) prev->next = cur->next;
            Animal *temp = cur->next;
            cur->next = NULL;
            tail->next = cur;
            tail = cur;
            cur = temp;
        }
    }
    if (*newHead == NULL) *newHead = pivot;
    *newEnd = tail;
    return pivot;
}

Animal* quickSortRec(Animal *head, Animal *end) {
    if (head == NULL || head == end) return head;
    Animal *newHead = NULL, *newEnd = NULL;
    Animal *pivot = partition(head, end, &newHead, &newEnd);
    if (newHead != pivot) {
        Animal *temp = newHead;
        while (temp->next != pivot) temp = temp->next;
        temp->next = NULL;
        newHead = quickSortRec(newHead, temp);
        temp = getTail(newHead);
        temp->next = pivot;
    }
    pivot->next = quickSortRec(pivot->next, newEnd);
    return newHead;
}

Animal* quickSort(Animal *head) {
    if (head == NULL) return NULL;
    return quickSortRec(head, getTail(head));
}

Animal* getTail(Animal *head) {
    while (head != NULL && head->next != NULL) head = head->next;
    return head;
}

void writeToFile(Animal *head, const char *filename) {
    if (head == NULL) {
        printf("No data to write to the file.\n");
        return;
    }
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    Animal *temp = head;
    while (temp != NULL) {
        fprintf(file, "ID: %d, Name: %s, Age: %d\n", temp->id, temp->name, temp->age);
        temp = temp->next;
    }
    fclose(file);
    printf("Data successfully written to %s.\n", filename);
}

void displayMenu() {
    printf("\n--- Animal Sorting Program ---\n");
    printf("1. Generate Random Animal Data\n");
    printf("2. Sort Animals using Merge Sort\n");
    printf("3. Sort Animals using Quick Sort\n");
    printf("4. Display Animals\n");
    printf("5. Write Sorted Animals to File\n");
    printf("6. Exit\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    srand(time(0));
    Animal *animals = NULL;
    int choice;
    char filename[] = "sorted_animals.txt";

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        switch (choice) {
            case 1: {
                printf("Enter the number of animals to generate: ");
                int numAnimals;
                if (scanf("%d", &numAnimals) != 1 || numAnimals <= 0) {
                    printf("Invalid input! Please enter a positive number.\n");
                    clearInputBuffer();
                } else {
                    animals = generateRandomAnimals(numAnimals);
                    printf("Random animal data generated successfully!\n");
                }
                break;
            }
            case 2:
                if (animals == NULL) {
                    printf("No animals to sort. Generate data first.\n");
                } else {
                    comparisons = 0;
                    Animal *sortedAnimalsMerge = mergeSort(animals);
                    printf("\nSorted Animals using Merge Sort:\n");
                    printAnimals(sortedAnimalsMerge);
                    printf("Merge Sort - Comparisons: %d\n", comparisons);
                }
                break;
            case 3:
                if (animals == NULL) {
                    printf("No animals to sort. Generate data first.\n");
                } else {
                    comparisons = 0;
                    Animal *sortedAnimalsQuick = quickSort(animals);
                    printf("\nSorted Animals using Quick Sort:\n");
                    printAnimals(sortedAnimalsQuick);
                    printf("Quick Sort - Comparisons: %d\n", comparisons);
                }
                break;
            case 4:
                printAnimals(animals);
                break;
            case 5:
                writeToFile(animals, filename);
                break;
            case 6:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

