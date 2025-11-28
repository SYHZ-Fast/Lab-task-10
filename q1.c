#include <stdio.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 20

int splitString(char *input, char result[][MAX_TOKEN_LENGTH], char delimiter) {
    int count = 0;
    char *token = strtok(input, &delimiter);

    while (token != NULL) {
        if (count < MAX_TOKENS) {
            strncpy(result[count], token, MAX_TOKEN_LENGTH - 1);
            result[count][MAX_TOKEN_LENGTH - 1] = '\0';
            count++;
        }
        token = strtok(NULL, &delimiter);
    }

    return count;
}

int main() {
    char input[] = "apple,banana,,orange,,";
    char result[MAX_TOKENS][MAX_TOKEN_LENGTH];
    char delimiter = ',';
    int tokenCount = splitString(input, result, delimiter);

    printf("Number of tokens: %d\n", tokenCount);
    for (int i = 0; i < tokenCount; i++) {
        printf("Token %d: %s\n", i + 1, result[i]);
    }

    return 0;
}