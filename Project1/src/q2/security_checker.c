#include <stdio.h>   
#include <string.h>
#include <ctype.h>   // for isalnum()

#include "security_checker.h"
#include "recommender.h"     // recommendation for -r mode

static int issue_counter = 0;
static int has_size_check = 0; // size check flag for integer overflow (SIZE_MAX)

int contains_unsafe_function(const char *line, const char *unsafe_function_name){
    
    char *position = strstr(line, unsafe_function_name);

    if (position == NULL) {
        return 0;   // function name not found
    }

    // Check the character before the function name
    // If it is a letter, digit or '_', then this is part of another identifier (e.g. fgets, snprintf)
    if (position != line) {
        char prev = *(position - 1);
        if (isalnum(prev) || prev == '_') {
            return 0;   // false positive
        }
    }

    return 1;   // real unsafe function call found
}

void print_total_issues() {
    // Print the number of total security issues found.
    if(issue_counter!=0){
        printf("\nTotal %d security issues found\n", issue_counter);
    }
}

void reset() {   // RESET for each file
    issue_counter = 0;
    has_size_check = 0;
}

void check_line(const char *line, int line_number, char mode){

    if (mode == 's'){  // MODE -s
        
        // The following if conditions detect unsafe functions in a line, print a message and increment issue counter by 1.

        if (contains_unsafe_function(line, "strcpy(")) {
            
            printf("Line %d: strcpy() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "strcat(")) {
            
            printf("Line %d: strcat() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "sprintf(")) {
            
            printf("Line %d: sprintf() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "gets(")) {
            
            printf("Line %d: gets() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "scanf(")) {
            
            printf("Line %d: scanf() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "gmtime(")) {
            
            printf("Line %d: gmtime() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "localtime(")) {
            
            printf("Line %d: localtime() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "ctime(")) {
            
            printf("Line %d: ctime() used\n", line_number);
            issue_counter++;
        }

        if (contains_unsafe_function(line, "asctime(")) {
            
            printf("Line %d: asctime() used\n", line_number);
            issue_counter++;
        }
                

    } // end of mode 's'

    
    
    else if(mode == 'r'){  // MODE -r
        
        // The following if conditions detect unsafe functions in a line,     
        // and forward them to the recommendation module.

        if(contains_unsafe_function(line, "strcpy(")){
            print_recommendation("strcpy", line_number);
        }

        if (contains_unsafe_function(line, "strcat(")) {
            print_recommendation("strcat", line_number);
        }

        if (contains_unsafe_function(line, "sprintf(")) {
            print_recommendation("sprintf", line_number);
        }

        if (contains_unsafe_function(line, "gets(")) {   
            print_recommendation("gets", line_number);
        }

        if (contains_unsafe_function(line, "scanf(")) {
            print_recommendation("scanf", line_number);
        }

        if (contains_unsafe_function(line, "gmtime(")) {
            print_recommendation("gmtime", line_number);
        }

        if (contains_unsafe_function(line, "localtime(")) {
            print_recommendation("localtime", line_number);
        }

        if (contains_unsafe_function(line, "ctime(")) {
            print_recommendation("ctime", line_number);
        }

        if (contains_unsafe_function(line, "asctime(")) {
            print_recommendation("asctime", line_number);
        }

    } // end of mode 'r'


    
    else if(mode == 'x'){  // MODE -x

        // Integer Overflow

        if (strstr(line,"if")!=NULL && strstr(line, "SIZE_MAX") != NULL) {  // if there are "if" and "SIZE_MAX" in one of the previous lines , set the flag value to 1
            has_size_check = 1;
        }

        
        char *malloc_position = strstr(line, "malloc(");           // Find the position of "malloc(" in the line
            
        if (malloc_position != NULL) {
            char *multiply_sign = strchr(malloc_position, '*');    // Find the multiplication sign "*" after "malloc("
                
            if(multiply_sign!=NULL){
                // if a SIZE_MAX string was not found in the previous lines, there could be an integer overflow risk
                if (has_size_check == 0) {
                    printf("Line %d: Potential integer overflow in malloc (no SIZE_MAX check found)\n", line_number);
                } 
                else { // safe 

                    has_size_check = 0;   // Set the flag value to 0 for the next malloc
                }
            }

        }
            
        //}
        // end of Integer Overflow


        //  Format String Vulnerabilities 

        // printf
        if (contains_unsafe_function(line, "printf(")) {
            
            char *printf_position = strstr(line, "printf(");   // Find the position of "printf(" in the line

            if(printf_position!=NULL){
                char *first_character = printf_position + 7 ;      // Find first character after paranthesis '('

                 if (*first_character != '\0') { // Check if the string is ended or not
                    
                    while (*first_character == ' ' || *first_character == '\t') {  // Skip empty spaces
                        first_character++;
                        if (*first_character == '\0') break;   // End of the string
                    }

                    if(*first_character != '"'){   // If the first character is not a quotation mark, there is a possible format string vulnerability
                        printf("Line %d: Possible format string vulnerability (printf)\n", line_number);
                    }
                } 

            }

        }

        // fprintf     
        if (contains_unsafe_function(line, "fprintf(")) {
            
            char *fprintf_position = strstr(line, "fprintf(" );     // Find the position of "fprintf(" in the line

            if(fprintf_position!=NULL){

                char *first_comma = strchr(fprintf_position, ',');   // Find the first comma after fprintf(

                if(first_comma!=NULL){

                    char *after_comma = first_comma + 1 ;                   // Find the first character after comma
                    
                    if(*after_comma!='\0'){                                 // Check if the string is ended or not
                        
                        while(*after_comma == ' ' || *after_comma == '\t'){     // Skip empty spaces
                            after_comma++;
                            if(*after_comma=='\0') break;                         // End of the string   
                        }
                        
                        if (*after_comma != '"') {  // If the first character after the comma is not a quotation mark, there is a possible format string vulnerability
                            printf("Line %d: Possible format string vulnerability (fprintf)\n", line_number);
                        }

                    }

                }

            }

        }
        // end of Format String Vulnerabilities


        //  Command Injection 
        if (contains_unsafe_function(line, "system(")) {  // If the line includes "system(" , there is a possible command injection risk.
            
            printf("Line %d: Possible command injection risk (system)\n", line_number);
        }

        if (contains_unsafe_function(line, "popen(")) {   // If the line includes "popen(" , there is a possible command injection risk.
            
            printf("Line %d: Possible command injection risk (popen)\n", line_number);
        }
        // end of Command Injection




    } // end of mode 'x'


}