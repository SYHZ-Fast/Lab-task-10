#include <stdio.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

void encrypt(char *plaintext, char *ciphertext, int shift) {
    while (*plaintext) {
        if (*plaintext >= 'A' && *plaintext <= 'Z') {
            *ciphertext = (char)(((*plaintext - 'A' + shift) % 26) + 'A');
        } else if (*plaintext >= 'a' && *plaintext <= 'z') {
            *ciphertext = (char)(((*plaintext - 'a' + shift) % 26) + 'a');
        } else {
            *ciphertext = *plaintext; // Preserve spaces and punctuation
        }
        plaintext++;
        ciphertext++;
    }
    *ciphertext = '\0';
}

void decrypt(char *ciphertext, char *plaintext, int shift) {
    while (*ciphertext) {
        if (*ciphertext >= 'A' && *ciphertext <= 'Z') {
            *plaintext = (char)(((*ciphertext - 'A' - shift + 26) % 26) + 'A');
        } else if (*ciphertext >= 'a' && *ciphertext <= 'z') {
            *plaintext = (char)(((*ciphertext - 'a' - shift + 26) % 26) + 'a');
        } else {
            *plaintext = *ciphertext; // Preserve spaces and punctuation
        }
        ciphertext++;
        plaintext++;
    }
    *plaintext = '\0';
}

void saveToFile(char lines[][MAX_LINE_LENGTH], int numLines) {
    FILE *file = fopen("encrypted.txt", "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }
    
    for (int i = 0; i < numLines; i++) {
        fputs(lines[i], file);
        fputs("\n", file);
    }
    
    fclose(file);
}

void readFromFile() {
    FILE *file = fopen("encrypted.txt", "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    
    fclose(file);
}

int main() {
    int choice, shift;
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    char encrypted[MAX_LINE_LENGTH];
    int numLines = 0;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Encrypt text and save to file\n");
        printf("2. Decrypt file and display\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter the shift value (1-25): ");
                scanf("%d", &shift);
                getchar(); // Consume newline

                printf("Enter lines of text (type 'exit' to stop):\n");
                while (numLines < MAX_LINES) {
                    fgets(lines[numLines], sizeof(lines[numLines]), stdin);
                    if (strcmp(lines[numLines], "exit\n") == 0) {
                        break;
                    }
                    encrypt(lines[numLines], encrypted, shift);
                    strcpy(lines[numLines], encrypted);
                    numLines++;
                }
                saveToFile(lines, numLines);
                printf("Text encrypted and saved to 'encrypted.txt'.\n");
                break;

            case 2:
                printf("Decrypted content of 'encrypted.txt':\n");
                readFromFile();
                break;

            case 3:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}