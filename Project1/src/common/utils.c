#include "utils.h"

/**
 * @brief Converts size in KB to bytes.
 * @param kb Size in kilobytes.
 * @return long long Size in bytes.
 */
long long convert_kb_to_bytes(long long kb) {
    return kb * 1024;
}

/**
 * @brief Converts size in bytes to kilobytes.
 * @param bytes Size in bytes.
 * @return long long Size in kilobytes.
 */
long long convert_bytes_to_kb(long long bytes) {
    return bytes / 1024;
}

/**
 * @brief Prints a formatted section header.
 * @param title The title of the section.
 */
void print_header(const char *title) {
    printf("\n========================================\n");
    printf(" %s \n", title);
    printf("========================================\n");
}
