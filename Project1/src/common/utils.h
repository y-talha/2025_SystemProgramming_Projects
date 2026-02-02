#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

// Function to safely convert size in KB to bytes for display
long long convert_kb_to_bytes(long long kb);

// Function to convert size in bytes to KB for display
long long convert_bytes_to_kb(long long bytes);

// Function to print a formatted header
void print_header(const char *title);

#endif // UTILS_H
