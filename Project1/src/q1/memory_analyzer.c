#include "memory_analyzer.h"

// Flag to control monitoring loop
volatile sig_atomic_t keep_monitoring = 1;

/**
 * @brief Signal handler for graceful termination of monitoring.
 */
void signal_handler(int signum) {
    if (signum == SIGINT) {
        keep_monitoring = 0;
        printf("\nMonitoring stopped by user (Ctrl+C).\n");
    }
}

/**
 * @brief Runs the basic memory analysis features (1.1, 1.2, 1.3).
 */
void run_basic_analysis(void) {
    analyze_memory_segments();
    list_all_segments();
    analyze_virtual_physical_memory();
}

/**
 * @brief Runs memory monitoring at a specified interval.
 * @param interval_seconds The delay in seconds between updates.
 */
void run_monitoring(int interval_seconds) {
    signal(SIGINT, signal_handler);
    printf("\n--- Starting Memory Monitoring (Interval: %d seconds). Press Ctrl+C to stop. ---\n", interval_seconds);

    while (keep_monitoring) {
        run_basic_analysis();
        if (keep_monitoring) {
            printf("\n--- Waiting for next update... ---\n");
            sleep(interval_seconds);
        }
    }
}

/**
 * @brief Runs the memory leak detection example as required by the assignment.
 * This function simulates a memory leak scenario.
 */
void run_leak_test_example(void) {
    print_header("1.4 Memory Leak Detection Test");
    
    // Usage example:
    printf("// Example Usage:\n");
    printf("char *p1 = MALLOC(100);\n");
    printf("char *p2 = MALLOC(200);\n");
    printf("FREE(p1);\n");
    printf("// p2 not freed -> LEAK!\n");

    char *p1 = MALLOC(100); // Line 1
    char *p2 = MALLOC(200); // Line 2

	(void)p2; // Suppress unused warning, we keep this to cause a leak

    FREE(p1);               // Line 3
    // p2 not freed -> LEAK!
    
    // To match the example output line numbers (10, 11, 12 in the prompt's main.c) 
    // we would need this code block in main.c, but for modularity, we use current lines.

    print_leak_report();
}
