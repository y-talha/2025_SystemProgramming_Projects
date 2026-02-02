#ifndef SECURITY_CHECKER_H
#define SECURITY_CEHCKER_H

int contains_unsafe_function(const char *line, const char *unsafe_function_name);

void check_line(const char *line, int line_number, char mode);

void print_total_issues();

void reset();
#endif