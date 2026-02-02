#include <stdio.h>
#include <string.h> 
#include "code_parser.h"

int main(int argc, char *argv[]){

    char mode;
    
    if (argc < 3) {
        printf(" Example Usage: %s -s,-r,-x test.c \n", argv[0]);
        return 1;
    }

    // mode control (-s, -r, -x)
    if (strlen(argv[1]) != 2 || argv[1][0] != '-') {      // argv[1][0] => first character of the argv[1] string.
        printf("Invalid mode: %s\n", argv[1]);
        return 1;
    }

    mode = argv[1][1];      // second character of the argv[1] string.


    if (mode != 's' && mode != 'r' && mode != 'x') { 
        printf("Invalid mode: -%c\n", mode);
        return 1;
    }

    // support multiple files and direct them to the parser
    for(int i=2; i<argc; i++){
        parse_file(argv[i], mode);
    }
    
    return 0;


} // end of main