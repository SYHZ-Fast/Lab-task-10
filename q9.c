#include <stdio.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

void replaceWord(char lines[][MAX_LINE_LENGTH], int numLines, const char *oldWord, const char *newWord, int *count) {
    for (int i = 0; i < numLines; i++) {
        char *pos;
        while ((pos = strstr(lines[i], oldWord)) != NULL) {
            int oldWordLength = strlen(oldWord);
            int newWordLength = strlen(newWord);
            int remainingLength = strlen(pos + oldWordLength);

            // Shift the line to the right if the new word is longer
            if (newWordLength > oldWordLength) {
                memmove(pos + newWordLength, pos + oldWordLength, remainingLength + 1);
            }
            // Copy the new word into the line
            strncpy(pos, newWord, newWordLength);
            // Shift the line to the left if the new word is shorter
            if (newWordLength < oldWordLength) {
                memmove(pos + newWordLength, pos + oldWordLength, remainingLength + 1);
            }
            (*count)++;
        }
    }
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int numLines = 0;

    while (fgets(lines[numLines], sizeof(lines[numLines]), inputFile) && numLines < MAX_LINES) {
        lines[numLines][strcspn(lines[numLines], "\n")] = '\0'; // Remove newline character
        numLines++;
    }

    fclose(inputFile);

    char oldWord[50], newWord[50];
    printf("Enter the word to search for: ");
    fgets(oldWord, sizeof(oldWord), stdin);
    oldWord[strcspn(oldWord, "\n")] = '\0'; // Remove newline character

    printf("Enter the word to replace with: ");
    fgets(newWord, sizeof(newWord), stdin);
    newWord[strcspn(newWord, "\n")] = '\0'; // Remove newline character

    int replacementCount = 0;
    replaceWord(lines, numLines, oldWord, newWord, &replacementCount);

    FILE *outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        return 1;
    }

    for (int i = 0; i < numLines; i++) {
        fprintf(outputFile, "%s\n", lines[i]);
    }

    fclose(outputFile);

    printf("Total replacements made: %d\n", replacementCount);
    
    return 0;
}