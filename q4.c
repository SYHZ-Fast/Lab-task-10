// without strcat


#include <stdio.h>

void myStrcatArray(char *dest, const char *src) {
    int i = 0;
    while (dest[i] != '\0') {
        i++;
    }
    
    int j = 0;
    while (src[j] != '\0') {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

int main() {
    char dest[100] = "Hello, ";
    char src[] = "World!";
    
    myStrcatArray(dest, src);
    printf("Concatenated (Array Indexing): %s\n", dest);
    
    return 0;
}


// with strcat



void myStrcatPointer(char *dest, const char *src) {
    while (*dest) {
        dest++;
    }
    
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}

int main() {
    char dest2[100] = "Hello, ";
    char src2[] = "World!";
    
    myStrcatPointer(dest2, src2);
    printf("Concatenated (Pointer Arithmetic): %s\n", dest2);
    
    return 0;
}


// The pointer arithmetic method is generally more efficient than the array indexing method. By avoiding overhead associated with index calculations, it minimizes computational steps, making it faster, especially for larger strings.
// Code Clarity: While both implementations are clear, the pointer arithmetic version may be preferred among experienced C programmers for its conciseness and performance.


