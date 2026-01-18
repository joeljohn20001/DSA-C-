#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME_LENGTH 100

typedef struct QueueNode {
    char employeeName[MAX_NAME_LENGTH];
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->front == NULL;
}

void enqueue(Queue* queue, const char* name) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    strncpy(newNode->employeeName, name, MAX_NAME_LENGTH);
    newNode->next = NULL;
    if (isEmpty(queue)) {
        queue->front = queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

char* dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return NULL;
    }
    QueueNode* temp = queue->front;
    char* removedName = (char*)malloc(MAX_NAME_LENGTH);
    strncpy(removedName, temp->employeeName, MAX_NAME_LENGTH);
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return removedName;
}

char* peek(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return NULL;
    }
    return queue->front->employeeName;
}

void display(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    QueueNode* current = queue->front;
    printf("Employees in the Queue:\n");
    while (current != NULL) {
        printf("- %s\n", current->employeeName);
        current = current->next;
    }
}

int main() {
    Queue* queue = createQueue();
    int choice;
    char employeeName[MAX_NAME_LENGTH];
    do {
        printf("\nEmployee Management System - Queue Operations\n");
        printf("1. Add Employee\n");
        printf("2. Remove Employee\n");
        printf("3. View Next Employee\n");
        printf("4. Display All Employees\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                printf("Enter employee name: ");
                fgets(employeeName, MAX_NAME_LENGTH, stdin);
                employeeName[strcspn(employeeName, "\n")] = 0;
                if (strlen(employeeName) > 0) {
                    enqueue(queue, employeeName);
                    printf("Employee '%s' added to the queue.\n", employeeName);
                } else {
                    printf("Invalid name. Please try again.\n");
                }
                break;
            case 2: {
                char* removedEmployee = dequeue(queue);
                if (removedEmployee) {
                    printf("Employee '%s' removed from the queue.\n", removedEmployee);
                    free(removedEmployee);
                }
            } break;
            case 3: {
                char* nextEmployee = peek(queue);
                if (nextEmployee) {
                    printf("Next employee in the queue: %s\n", nextEmployee);
                }
            } break;
            case 4:
                display(queue);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please choose a valid option.\n");
        }
    } while (choice != 5);

    while (!isEmpty(queue)) {
        free(dequeue(queue));
    }
    free(queue);
    return 0;
}

