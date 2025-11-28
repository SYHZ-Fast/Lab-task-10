#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }

    char word[MAX_WORD_LENGTH];
    char wordArray[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount[MAX_WORDS] = {0};
    int totalWords = 0, totalLines = 0, totalCharacters = 0;
    int longestWordLength = 0, shortestWordLength = MAX_WORD_LENGTH;
    char longestWord[MAX_WORD_LENGTH] = "";
    char shortestWord[MAX_WORD_LENGTH] = "";

    while (fgets(word, sizeof(word), inputFile)) {
        totalLines++;
        totalCharacters += strlen(word);

        char *token = strtok(word, " \n\r\t");
        while (token != NULL) {
            toLowerCase(token);
            int found = 0;

            for (int i = 0; i < totalWords; i++) {
                if (strcmp(wordArray[i], token) == 0) {
                    wordCount[i]++;
                    found = 1;
                    break;
                }
            }

            if (!found && totalWords < MAX_WORDS) {
                strncpy(wordArray[totalWords], token, MAX_WORD_LENGTH - 1);
                wordArray[totalWords][MAX_WORD_LENGTH - 1] = '\0';
                wordCount[totalWords] = 1;
                totalWords++;
            }

            int tokenLength = strlen(token);
            if (tokenLength > longestWordLength) {
                longestWordLength = tokenLength;
                strcpy(longestWord, token);
            }
            if (tokenLength < shortestWordLength) {
                shortestWordLength = tokenLength;
                strcpy(shortestWord, token);
            }

            token = strtok(NULL, " \n\r\t");
        }
    }

    fprintf(outputFile, "Total words: %d\n", totalWords);
    fprintf(outputFile, "Total lines: %d\n", totalLines);
    fprintf(outputFile, "Total characters: %d\n", totalCharacters);
    fprintf(outputFile, "Longest word: %s\n", longestWord);
    fprintf(outputFile, "Shortest word: %s\n", shortestWord);
    fprintf(outputFile, "Word Frequencies:\n");
    
    for (int i = 0; i < totalWords; i++) {
        fprintf(outputFile, "%s: %d\n", wordArray[i], wordCount[i]);
    }

    fclose(inputFile);
    fclose(outputFile);

    return EXIT_SUCCESS;
}