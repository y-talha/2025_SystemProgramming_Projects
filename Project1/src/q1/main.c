#include "memory_analyzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Prints the usage information for app1.
 * @param app_name The name of the executable.
 */
void print_usage(const char *app_name) {
    fprintf(stderr, "Usage: %s [option]\n", app_name);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  (no args)          : Run basic analysis (1.1, 1.2, 1.3).\n");
    fprintf(stderr, "  --monitor <seconds>: Memory monitoring (update every <seconds>).\n");
    fprintf(stderr, "  --leak-check       : Run memory leak detection test (1.4).\n");
    fprintf(stderr, "  --all              : Run basic analysis, monitoring (default 5s), and leak check.\n");
}

int main(int argc, char *argv[]) {
    int monitor_interval = 5; // Default monitoring interval

    if (argc == 1) {
        // Basic usage
        run_basic_analysis();
    } else if (argc >= 2) {
        if (strcmp(argv[1], "--all") == 0) {
            // Run all features
            run_basic_analysis();
            run_leak_test_example();
            
            if (argc == 3) {
                 monitor_interval = atoi(argv[2]);
            }
            if (monitor_interval <= 0) monitor_interval = 5;
            run_monitoring(monitor_interval);

        } else if (strcmp(argv[1], "--monitor") == 0) {
            if (argc < 3) {
                fprintf(stderr, "Error: --monitor requires an interval in seconds.\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }
            monitor_interval = atoi(argv[2]);
            if (monitor_interval <= 0) {
                fprintf(stderr, "Error: Invalid interval. Must be a positive integer.\n");
                return EXIT_FAILURE;
            }
            run_monitoring(monitor_interval);

        } else if (strcmp(argv[1], "--leak-check") == 0) {
            // Leak testing
            run_leak_test_example();

        } else {
            fprintf(stderr, "Error: Unknown argument '%s'\n", argv[1]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
