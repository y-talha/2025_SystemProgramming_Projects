#include <stdio.h>
#include <string.h>

#include "recommender.h"


void print_recommendation(const char *unsafe_function_name, int line_number){
    
    printf("Line %d: %s used\n", line_number, unsafe_function_name);

    
    /* Recommendation for strcpy() */
    if (strcmp(unsafe_function_name, "strcpy") == 0) {                       // Handle the case where the unsafe function is strcpy

        printf("strcpy() does not check the destination buffer size. ");
        printf("If the source string is longer than the destination, it will cause a buffer overflow, ");
        printf("leading to crashes, data corruption, or security vulnerabilities. ");
        printf("This function is considered unsafe for handling untrusted input.\n\n");

        printf("Suggestion: Use strncpy() instead of strcpy().\n");
        printf("  Example:\n");
        printf("    // Unsafe:\n");
        printf("    strcpy(dest, src);\n");
        printf("    // Safe:\n");
        printf("    strncpy(dest, src, sizeof(dest) - 1);\n");
        printf("    dest[sizeof(dest) - 1] = '\\0';\n\n");
    }


    /* Recommendation for strcat() */ 
    else if (strcmp(unsafe_function_name, "strcat") == 0) {                  // Handle the case where the unsafe function is strcat

        printf("strcat() does not check whether the destination buffer has enough space. ");
        printf("This may cause buffer overflows when concatenating strings, leading to crashes or ");
        printf("security vulnerabilities.\n\n");

        printf("Suggestion: Use strncat() instead of strcat().\n");
        printf("  Example:\n");
        printf("    // Unsafe:\n");
        printf("    strcat(dest, src);\n");
        printf("    // Safe:\n");
        printf("    strncat(dest, src, sizeof(dest) - strlen(dest) - 1);\n\n");
    }


    /* Recommendation for sprintf() */
    else if (strcmp(unsafe_function_name, "sprintf") == 0) {                  // Handle the case where the unsafe function is sprintf

        printf("sprintf() does not perform bounds checking on the destination buffer. ");
        printf("If the formatted output exceeds the buffer size, it can cause buffer overflows ");
        printf("and security vulnerabilities.\n\n");

        printf("Suggestion: Use snprintf() instead of sprintf().\n");
        printf("  Example:\n");
        printf("    // Unsafe:\n");
        printf("    sprintf(buf, \"%%s\", input);\n");
        printf("    // Safe:\n");
        printf("    snprintf(buf, sizeof(buf), \"%%s\", input);\n\n");
    }


    /* Recommendation for gets() */
    else if (strcmp(unsafe_function_name, "gets") == 0) {                      // Handle the case where the unsafe function is gets

        printf("gets() does not check the length of the input, which can easily cause buffer overflows. ");
        printf("It can lead to crashes, data corruption, or serious security vulnerabilities. ");
        printf("This function was removed from the C11 standard because it is unsafe.\n\n");

        printf("Suggestion: Use fgets() instead of gets().\n");
        printf("  Example:\n");
        printf("    // Unsafe:\n");
        printf("    gets(buffer);\n");
        printf("    // Safe:\n");
        printf("    fgets(buffer, sizeof(buffer), stdin);\n");
        printf("    buffer[strcspn(buffer, \"\\n\")] = 0; // remove newline\n\n");
    }


    /* Recommendation for scanf() */
    else if (strcmp(unsafe_function_name, "scanf") == 0) {                      // Handle the case where the unsafe function is scanf

        printf("scanf() can cause buffer overflows when reading strings without specifying field widths. ");
        printf("This may allow attackers to overwrite memory.\n\n");

        printf("Suggestion: Use scanf() with field width specifiers or fgets().\n");
        printf("  Example:\n");
        printf("    // Unsafe:\n");
        printf("    scanf(\"%%s\", buffer);\n");
        printf("    // Safe:\n");
        printf("    scanf(\"%%99s\", buffer);\n\n");
    }


    /* Recommendation for gmtime() */
    else if (strcmp(unsafe_function_name, "gmtime") == 0) {                    // Handle the case where the unsafe function is gmtime

        printf("gmtime() returns a pointer to a static structure, which can be overwritten ");
        printf("by subsequent calls, making it unsafe in multithreaded programs.\n\n");

        printf("Suggestion: Use gmtime_r() instead of gmtime().\n\n");
    }


    /* Recommendation for localtime() */
    else if (strcmp(unsafe_function_name, "localtime") == 0) {                 // Handle the case where the unsafe function is localtime

        printf("localtime() returns a pointer to a static structure, which is not thread-safe ");
        printf("and can lead to race conditions.\n\n");

        printf("Suggestion: Use localtime_r() instead of localtime().\n\n");
    }


    /* Recommendation for ctime() */
    else if (strcmp(unsafe_function_name, "ctime") == 0) {                     // Handle the case where the unsafe function is ctime

        printf("ctime() returns a pointer to a static string and is not thread-safe. ");
        printf("Its output may be overwritten by subsequent calls.\n\n");

        printf("Suggestion: Use ctime_r() instead of ctime().\n\n");
    }

    
    /* Recommendation for asctime() */
    else if (strcmp(unsafe_function_name, "asctime") == 0) {                    // Handle the case where the unsafe function is asctime

        printf("asctime() uses a static buffer and is not thread-safe. ");
        printf("Multiple calls can overwrite the returned data.\n\n");

        printf("Suggestion: Use asctime_r() instead of asctime().\n\n");
    }

}