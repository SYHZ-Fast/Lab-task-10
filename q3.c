// == Operator:
// The == operator checks whether the two pointers point to the same memory location, not whether the contents of the strings are equal.


// strcmp() Function:
// This function compares the contents of two strings character by character. It returns:
// 0 if the strings are equal.
// A negative value if the first string is less than the second.
// A positive value if the first string is greater.

// Pointer Comparison:
// Comparing pointers checks whether they point to the same address in memory.

#include <stdio.h>
#include <string.h>

int main() {
    char str1[] = "hello";
    char str2[] = "hello";
    char *str3 = "world";
    char *str4 = "world";

    printf("Using == operator:\n");
    printf("str1 == str2: %s\n", (str1 == str2) ? "true" : "false"); // false
    printf("str3 == str4: %s\n", (str3 == str4) ? "true" : "false"); // true (may vary)

    printf("\nUsing strcmp():\n");
    printf("strcmp(str1, str2): %d\n", strcmp(str1, str2)); // 0
    printf("strcmp(str3, str4): %d\n", strcmp(str3, str4)); // 0

    printf("\nUsing pointer comparison:\n");
    printf("&str1 == &str2: %s\n", (&str1 == &str2) ? "true" : "false"); // false
    printf("str3 == str4: %s\n", (str3 == str4) ? "true" : "false"); // true (may vary)

    return 0;
}