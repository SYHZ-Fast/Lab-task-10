#include <stdio.h>
#include <string.h>

#define MAX_NAMES 100
#define MAX_NAME_LENGTH 50

void bubbleSortAlphabetical(char arr[][MAX_NAME_LENGTH], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j], arr[j + 1]) > 0) {
                char temp[MAX_NAME_LENGTH];
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j + 1]);
                strcpy(arr[j + 1], temp);
            }
        }
    }
}

void bubbleSortByLength(char arr[][MAX_NAME_LENGTH], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strlen(arr[j]) > strlen(arr[j + 1])) {
                char temp[MAX_NAME_LENGTH];
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j + 1]);
                strcpy(arr[j + 1], temp);
            }
        }
    }
}

void printArray(char arr[][MAX_NAME_LENGTH], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }
}

int main() {
    int n;
    char names[MAX_NAMES][MAX_NAME_LENGTH];

    printf("Enter the number of names (at least 5): ");
    scanf("%d", &n);
    getchar(); // To consume newline character after entering the number

    for (int i = 0; i < n; i++) {
        printf("Enter name %d: ", i + 1);
        fgets(names[i], MAX_NAME_LENGTH, stdin);
        names[i][strcspn(names[i], "\n")] = '\0'; // Remove newline character
    }

    printf("\nOriginal names:\n");
    printArray(names, n);

    bubbleSortAlphabetical(names, n);
    printf("\nSorted names (Alphabetically):\n");
    printArray(names, n);

    bubbleSortByLength(names, n);
    printf("\nSorted names (By Length):\n");
    printArray(names, n);

    return 0;
}