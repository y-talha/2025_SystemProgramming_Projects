App 1: Advanced Process Memory Analyzer


////////////////////////////////////////////////////////////////////////////////////////////////////////////
App 2: Advanced Code Safety Analyzer

Project Description:
This project is a simple static security analyzer tool for C source code files. It scans given .c files line by line. Then, it detects security vulnerabilities, performs risk analysis and recommends safer alternatives for the unsafe functions in the source code. The potential security vulnerabilities are listed below:
    
-Use of unsafe C library functions

-Missing bounds checks

-Format string vulnerabilities

-Command injection risks

-Integer overflow in dynamic memory allocation

The program also supports scanning multiple input files


Compilation:

To compile the project, in terminal, first go to the project root directory and then simply run:

make

After compilation, the executable app2 will be created in the project root directory


Usage:

The program is executed using the following format:

./app2 <mode> <file1.c> [file2.c ...]


Supported Modes:
The program supports 3 modes for analyzing .c files:

Mode "-s": Scan mode detects unsafe function usage, shows the lines where they appear, and prints the total number of occurrences
Mode "-r": Recommendation mode explains risks and suggests safer alternatives to unsafe functions used in the .c files
Mode "-x": Extended analysis detects advanced vulnerabilities(format string vulnerabilities, command injection and integer overflow)


Examples:

Scan mode -> ./app2 -s test.c
Recommendation mode -> ./app2 -r test.c
Extended analysis -> ./app2 -x test.c
 -Multiple files -> ./app2 -r test1.c test2.c test3.c


Detected Vulnerabilities:
This program can detect a limited number of predefined vulnerabilities and security issues

Unsafe Functions (-s and -r)

strcpy()
strcat()
sprintf()
gets()
scanf()
gmtime()
localtime()
ctime()
asctime()

Extended Analysis (-x)

Format string vulnerabilities (printf, fprintf)
Command injection (system, popen)
Integer overflow in malloc calls without SIZE_MAX checks


Test Files:
Three test files are created for this program to show how it works
1-) vulnerable1.c
    Contains unsafe library functions
    -> Should trigger -s and -r modes

2-) vulnerable2.c
    Contains advanced vulnerabilities
    -> Should trigger -x mode

3-) safe_example.c
    Uses safe programming practices
    -> Should not produce any warnings for all modes

Automated Testing:

An automated test script is provided in tests folder to demonstrate the correct behavior of the program.

To run all tests for App 2, write following commands in terminal:

./tests/test_q2.sh

This script runs the analyzer on all sample files using different modes (-s, -r, -x) and prints the results to the terminal.

Expected behavior:
- vulnerable1.c triggers -s and -r modes
- vulnerable2.c triggers -x mode
- safe_example.c does not produce any warnings


Notes:

This tool performs static analysis only
It does not execute the analyzed programs, only analyzes them
Some false positives are possible due to line-based scanning



/// PROJECT STRUCTURE ///
B231202057_B231202375/ 
├── Makefile 
├── README.md 
├── src/ 
│   ├── q1/ 
│   │   ├── main.c 
│   │   ├── memory_analyzer.c 
│   │   ├── memory_analyzer.h 
│   │   ├── proc_parser.c 
│   │   ├── proc_parser.h 
│   │   ├── leak_detector.c 
│   │   └── leak_detector.h 
│   ├── q2/ 
│   │   ├── main.c 
│   │   ├── security_checker.c 
│   │   ├── security_checker.h 
│   │   ├── code_parser.c 
│   │   ├── code_parser.h 
│   |   ├── recommender.c 
│   |   └── recommender.h 
│   └── common/ 
│       ├── utils.c 
│       └── utils.h 
├── tests/ 
│   ├── test_q1.sh 
│   ├── test_q2.sh 
│   └── samples/ 
│       ├── vulnerable1.c 
│       ├── vulnerable2.c 
|       └── safe_example.c 
└── docs/ 
└── REPORT.pdf


Authors:

Emir Dirin - B231202375
Yusuf Talha Yıldırım - B231202057
