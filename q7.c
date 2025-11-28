#include <stdio.h>

#define MAX_WORD_LENGTH 100

int isPalindrome(const char *word) {
    int length = 0;
    
    // Calculate string length manually
    while (word[length] != '\0') {
        length++;
    }
    
    for (int i = 0; i < length / 2; i++) {
        char leftChar = word[i];
        char rightChar = word[length - i - 1];
        
        // Ignore case
        if (leftChar >= 'A' && leftChar <= 'Z') {
            leftChar += 32; // Convert to lowercase
        }
        if (rightChar >= 'A' && rightChar <= 'Z') {
            rightChar += 32; // Convert to lowercase
        }
        
        if (leftChar != rightChar) {
            return 0; // Not a palindrome
        }
    }
    
    return 1; // Is a palindrome
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *palindromeFile = fopen("palindromes.txt", "w");
    FILE *normalFile = fopen("normal.txt", "w");
    if (palindromeFile == NULL || normalFile == NULL) {
        perror("Error opening output files");
        fclose(inputFile);
        return 1;
    }

    char word[MAX_WORD_LENGTH];
    int palindromeCount = 0;
    int normalCount = 0;

    while (fgets(word, sizeof(word), inputFile)) {
        // Remove newline character
        word[strcspn(word, "\n")] = '\0';

        if (isPalindrome(word)) {
            fputs(word, palindromeFile);
            fputs("\n", palindromeFile);
            palindromeCount++;
        } else {
            fputs(word, normalFile);
            fputs("\n", normalFile);
            normalCount++;
        }
    }

    printf("Total palindromes: %d\n", palindromeCount);
    printf("Total non-palindromes: %d\n", normalCount);

    fclose(inputFile);
    fclose(palindromeFile);
    fclose(normalFile);

    return 0;
}