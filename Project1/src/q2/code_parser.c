#include <stdio.h>   // FILE, fopen, fgets 
#include <stdlib.h>

#include "code_parser.h"
#include "security_checker.h"


void parse_file(const char *file_name, char mode){

    FILE *fp;          // file pointer
    char line[1000];   // max length of a line
    int line_number=1;

    fp = fopen(file_name, "r");

    if(fp==NULL){             // if the file cannot be opened
        perror(file_name);
        return;
    }

    reset();  // RESET security states

    printf("\n\n-------------------------------------\n");
    printf("%s\n\n", file_name);        // Print the file name at the beginning


    // read all lines in the file
    while(fgets(line, sizeof(line), fp) != NULL){
        check_line(line, line_number, mode);       // analyze the current line for security vulnerabilities according to the selected mode
        line_number++;
    }

    if(mode=='s'){
        print_total_issues();
    }

    printf("-----------END OF THE FILE-----------\n");

    fclose(fp);


}
