#ifndef LEAK_DETECTOR_H
#define LEAK_DETECTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stddef.h>
#include "utils.h"

// Maximum number of tracked allocations
#define MAX_TRACKED_ALLOCATIONS 1024

// Structure to track a single memory allocation
typedef struct {
    void *ptr;
    size_t size;
    const char *file;
    int line;
    int is_freed; // 0 if allocated, 1 if freed
} AllocationInfo;

// Global array to track all allocations
extern AllocationInfo tracked_allocs[MAX_TRACKED_ALLOCATIONS];
extern int allocation_count;

// Function prototypes for tracking
void* tracked_malloc(size_t size, const char *file, int line);
void tracked_free(void *ptr, const char *file, int line);
void print_leak_report(void);

// Macro definitions for usage
#define MALLOC(size) tracked_malloc(size, __FILE__, __LINE__)
#define FREE(ptr) tracked_free(ptr, __FILE__, __LINE__)

#endif // LEAK_DETECTOR_H
