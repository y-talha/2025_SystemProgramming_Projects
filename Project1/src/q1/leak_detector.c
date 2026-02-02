#include "leak_detector.h"

// Global tracking variables
AllocationInfo tracked_allocs[MAX_TRACKED_ALLOCATIONS];
int allocation_count = 0;
int total_allocations = 0;
int total_freed = 0;

/**
 * @brief Tracks and performs memory allocation (replacement for malloc).
 * @param size The number of bytes to allocate.
 * @param file The file where MALLOC was called.
 * @param line The line number where MALLOC was called.
 * @return void* Pointer to the allocated memory, or NULL if allocation fails or tracking limit reached.
 */
void* tracked_malloc(size_t size, const char *file, int line) {
    void *ptr = malloc(size);

    if (ptr != NULL && allocation_count < MAX_TRACKED_ALLOCATIONS) {
        tracked_allocs[allocation_count].ptr = ptr;
        tracked_allocs[allocation_count].size = size;
        tracked_allocs[allocation_count].file = file;
        tracked_allocs[allocation_count].line = line;
        tracked_allocs[allocation_count].is_freed = 0; // Not freed
        allocation_count++;
        total_allocations++;
    }

    return ptr;
}

/**
 * @brief Tracks and performs memory deallocation (replacement for free).
 * @param ptr Pointer to the memory block to be freed.
 * @param file The file where FREE was called.
 * @param line The line number where FREE was called.
 */
void tracked_free(void *ptr, const char *file, int line) {
// Suppress unused parameter warnings
    (void)file; 
    (void)line;
    if (ptr == NULL) return;

    for (int i = 0; i < allocation_count; i++) {
        if (tracked_allocs[i].ptr == ptr && tracked_allocs[i].is_freed == 0) {
            tracked_allocs[i].is_freed = 1; // Mark as freed
            total_freed++;
            free(ptr);
            return;
        }
    }
    
    // Optional: Add a check for double-free or invalid free here
}

/**
 * @brief Prints the memory leak detection report.
 * Iterates through all tracked allocations and reports those not marked as freed.
 */
void print_leak_report(void) {
    print_header("1.4 Memory Leak Report");
    
    int leaked_blocks = 0;
    
    printf("Total allocations : %d\n", total_allocations);
    printf("Total freed : %d\n", total_freed);

    // Count leaked blocks
    for (int i = 0; i < allocation_count; i++) {
        if (tracked_allocs[i].is_freed == 0) {
            leaked_blocks++;
        }
    }
    printf("Leaked blocks : %d\n", leaked_blocks);
    printf("\n");

    // Print details of leaked blocks
    if (leaked_blocks > 0) {
        int report_index = 1;
        for (int i = 0; i < allocation_count; i++) {
            if (tracked_allocs[i].is_freed == 0) {
                printf("Block #%d: %zu bytes at %p\n", report_index++, tracked_allocs[i].size, tracked_allocs[i].ptr);
                printf("Allocated at: %s:%d\n", tracked_allocs[i].file, tracked_allocs[i].line);
            }
        }
    }
}
