#include <stdio.h>
#include <stdlib.h>
#include "String.h"

int main() {
    // 1. Test str_create with data
    printf("--- Testing str_create ---\n");
    const unsigned char *initial_data = (const unsigned char *)"Hello World";
    String s1 = str_create(20, 11, initial_data);
    
    // 2. Test str_to_c (to see if our creation worked)
    char *c_str1 = str_to_c(s1);
    printf("String 1: %s (Length: %zu)\n", c_str1, str_length(s1));
    free(c_str1); // Remember: str_to_c requires us to free the returned pointer

    // 3. Test str_reverse (Note: header says it returns a NEW String)
    printf("\n--- Testing str_reverse ---\n");
    String s1_rev = str_reverse(s1);
    char *c_str_rev = str_to_c(s1_rev);
    printf("Reversed: %s\n", c_str_rev);
    free(c_str_rev);

    // 4. Test str_char_at (Forward and Backward indices)
    printf("\n--- Testing str_char_at ---\n");
    printf("Char at index 0:  %c\n", (char)str_char_at(s1, 0));  // 'H'
    printf("Char at index -1: %c\n", (char)str_char_at(s1, -1)); // 'd'
    if (str_char_at(s1, 50) == STR_ERROR) {
        printf("Index 50 correctly returned STR_ERROR\n");
    }

    // 5. Test str_concat
    printf("\n--- Testing str_concat ---\n");
    String s2 = str_create(5, 5, (const unsigned char *)" Rocks");
    str_concat(s1, s2); // Appends " Rocks" to "Hello World"
    char *c_str_concat = str_to_c(s1);
    printf("Concatenated: %s\n", c_str_concat);
    free(c_str_concat);

    // 6. Test str_substring
    printf("\n--- Testing str_substring ---\n");
    // Extract "World" from "Hello World Rocks" (indices 6 to 10)
    String sub = str_substring(s1, 6, 10);
    if (sub) {
        char *c_sub = str_to_c(sub);
        printf("Substring [6..10]: %s\n", c_sub);
        free(c_sub);
        str_destroy(sub);
    }

    // 7. Test str_compare
    printf("\n--- Testing str_compare ---\n");
    String alpha = str_create(0, 3, (const unsigned char *)"abc");
    String beta = str_create(0, 3, (const unsigned char *)"def");
    printf("Comparing 'abc' to 'def': %d\n", str_compare(alpha, beta)); // Should be negative

    // 8. Cleanup
    printf("\n--- Cleaning up memory ---\n");
    str_destroy(s1);
    str_destroy(s1_rev);
    str_destroy(s2);
    str_destroy(alpha);
    str_destroy(beta);

    printf("Tests completed successfully.\n");
    return 0;
}
