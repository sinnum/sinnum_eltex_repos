#pragma once

typedef double (*calc_func)(double, double);

typedef struct {
    const char* name;          
    char symbol;          
    calc_func function;  
} MenuItem;


double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

void print_menu(MenuItem menu[], int size);