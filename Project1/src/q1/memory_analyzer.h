#ifndef MEMORY_ANALYZER_H
#define MEMORY_ANALYZER_H

#include "proc_parser.h"
#include "leak_detector.h"
#include <unistd.h>
#include <signal.h>
#include <errno.h>

// Function prototypes
void run_basic_analysis(void);
void run_monitoring(int interval_seconds);
void run_leak_test_example(void);

#endif // MEMORY_ANALYZER_H
