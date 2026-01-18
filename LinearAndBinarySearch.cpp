#include <stdio.h>
#include <stdbool.h>

int comparisons = 0, data_transfers = 0;

int linearSearch(int arr[], int size, int target) {
    comparisons = 0;
    for (int i = 0; i < size; i++) {
        comparisons++;
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int sentinelSearch(int arr[], int size, int target) {
    comparisons = 0;
    int last = arr[size - 1];
    arr[size - 1] = target;
    int i = 0;
    while (arr[i] != target) {
        i++;
        comparisons++;
    }
    arr[size - 1] = last;
    if (i < size - 1 || arr[size - 1] == target) {
        return i;
    }
    return -1;
}

int binarySearch(int arr[], int size, int target) {
    int left = 0, right = size - 1;
    comparisons = 0;
    while (left <= right) {
        comparisons++;
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void bubbleSort(int arr[], int size) {
    comparisons = 0;
    data_transfers = 0;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                data_transfers += 3;
            }
        }
    }
}

void insertionSort(int arr[], int size) {
    comparisons = 0;
    data_transfers = 0;
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        comparisons++;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
            comparisons++;
            data_transfers++;
        }
        arr[j + 1] = key;
        data_transfers++;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int choice, target, result, size;
    printf("Enter the size of array: ");
    scanf("%d", &size);
    int arr[size];
    printf("Enter array elements:\n");
    for (int i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }
    do {
        printf("\nMenu:\n");
        printf("1. Linear Search\n");
        printf("2. Sentinel Search\n");
        printf("3. Binary Search (sorted array required)\n");
        printf("4. Bubble Sort\n");
        printf("5. Insertion Sort\n");
        printf("6. Print Array\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter target element to search (Linear Search): ");
                scanf("%d", &target);
                result = linearSearch(arr, size, target);
                if (result != -1)
                    printf("Element found at index %d\n", result);
                else
                    printf("Element not found.\n");
                printf("Comparisons: %d\n", comparisons);
                break;
            case 2:
                printf("Enter target element to search (Sentinel Search): ");
                scanf("%d", &target);
                result = sentinelSearch(arr, size, target);
                if (result != -1)
                    printf("Element found at index %d\n", result);
                else
                    printf("Element not found.\n");
                printf("Comparisons: %d\n", comparisons);
                break;
            case 3:
                printf("Enter target element to search (Binary Search): ");
                scanf("%d", &target);
                result = binarySearch(arr, size, target);
                if (result != -1)
                    printf("Element found at index %d\n", result);
                else
                    printf("Element not found.\n");
                printf("Comparisons: %d\n", comparisons);
                break;
            case 4:
                bubbleSort(arr, size);
                printf("Array sorted using Bubble Sort.\n");
                printf("Comparisons: %d, Data transfers: %d\n", comparisons, data_transfers);
                break;
            case 5:
                insertionSort(arr, size);
                printf("Array sorted using Insertion Sort.\n");
                printf("Comparisons: %d, Data transfers: %d\n", comparisons, data_transfers);
                break;
            case 6:
                printf("Array elements: ");
                printArray(arr, size);
                break;
            case 7:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);
    return 0;
}

