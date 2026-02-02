#ifndef PROC_PARSER_H
#define PROC_PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "utils.h"

// Structure to hold information about a memory segment
typedef struct {
    char name[64];
    unsigned long start_addr;
    unsigned long end_addr;
    size_t size_bytes;
    char perms[5];
} MemorySegment;

// Function prototypes
void analyze_memory_segments(void);
void list_all_segments(void);
void analyze_virtual_physical_memory(void);

#endif // PROC_PARSER_H
