#include <stdio.h>
#include <conio.h>
#include <math.h>
#define MIN_EPSILON 1e-15
#define MAX_EPSILON 1e-3
#define LOWER_LIMIT -1e3
#define UPPER_LIMIT 1e3
#define PROMPT_LENGTH 35
#define GAP 1e-2
#define NUM_FUNCTIONS 2

int validate_int_number(int lower_limit, int upper_limit, const char * prompt);
double validate_number(double lower_limit, double upper_limit, const char * prompt);
void validate_interval(double *lower, double *higher, int function_index, double eps);
int localize_root(double (*fpr)(double), double *lower, double *higher, double gap);
double bisection_solve(double (*fpr)(double), double lower, double higher, double eps);
double newton_solve(double (*fpr)(double), double lower, double higher, double eps, char *solved);
double (*func_dispatcher(int *choice))(double);
double func_one(double x);
double func_two(double x);
double func_derivative(double x, double (*fpr)(double));

double y;
double (*dispatch_table[])(double) = {func_one, func_two};

int main() {
    char solved = 1, epsilon_prompt[PROMPT_LENGTH], y_prompt[PROMPT_LENGTH];
    double epsilon=1, root, lower, higher, tempor, (*func_pointer)(double) = NULL;
    int function_index, decimal_places, chosen, method, min_decimal_places = (int)ceil(-log10(MAX_EPSILON)), max_decimal_places = (int)ceil(-log10(MIN_EPSILON));
    do {
        printf("This program calculates the roots of a nonlinear equation\ncos(y/x)-2*sin(1/x)+1/x = 0\nsin(log(x)) - cos(log(x)) + y *log(x) = 0\n");
        printf("");
        snprintf(y_prompt, sizeof y_prompt, "y = (from %g to %g): ", LOWER_LIMIT, UPPER_LIMIT);
        y = validate_number(LOWER_LIMIT, UPPER_LIMIT, y_prompt);
        snprintf(epsilon_prompt, sizeof epsilon_prompt, "decimal places = (from %d to %d): ", min_decimal_places, max_decimal_places);
        decimal_places = validate_int_number(min_decimal_places, max_decimal_places, epsilon_prompt);
        func_pointer = func_dispatcher(&function_index);
        epsilon = pow(10, -decimal_places);
        validate_interval(&lower, &higher, function_index, epsilon);
        method = validate_int_number(1, 2, "Choose method\n1. Bisection\n2. Newton\n");
        do {
            solved = 0;
            if (function_index == 1 && lower < MIN_EPSILON) {
                if (higher <= MIN_EPSILON) {
                    printf("No root found in the given interval.\n");
                    goto tryagain;
                }
                lower = MIN_EPSILON;
            }
            else if (function_index == 0 && lower <= 0 && higher >= 0) {
                tempor = -MIN_EPSILON;
                if (localize_root(func_pointer, &lower, &tempor, GAP)||(func_pointer(lower) * func_pointer(tempor) < 0)) {
                    higher = tempor;
                }
                else {
                    tempor = MIN_EPSILON;
                    if (localize_root(func_pointer, &tempor, &higher, GAP)||(func_pointer(tempor) * func_pointer(higher) < 0)) {
                        lower = tempor;
                    }
                    else {
                        printf("No root found in the given interval.\n");
                        goto tryagain;
                    }
                }
            }
            if (method == 1) {
                if (func_pointer(lower) * func_pointer(higher) > 0) {
                    if (localize_root(func_pointer, &lower, &higher, GAP)) {
                        root = bisection_solve(func_pointer, lower, higher, epsilon);
                        solved = 1;
                    }
                    else {
                        printf("No root found in the given interval.\n");
                        goto tryagain;
                    }
                }
                else {
                    root = bisection_solve(func_pointer, lower, higher, epsilon);
                    solved = 1;
                }
            }
            else {
                root = newton_solve(func_pointer, lower, higher, epsilon, &solved);
            }
            if (solved) {
                printf("x = %.*lf\n", decimal_places, root);
                printf("f(x) = %.*lf\n", decimal_places, func_pointer(root));
            }
            else {
                printf("Newton's method did not converge from that guess. Try another initial guess.\n");
                tryagain:
                chosen = validate_int_number(1, 2, "Choose different interval (1) or start new calculation (2)?\n");
                if (chosen == 1) {
                    validate_interval(&lower, &higher, function_index, epsilon);
                }
                else {
                    solved = 1;
                }
            }
        } while (!solved);
    printf("Press Enter to continue or S to stop\n");
    } while (getch()!=83);
    return 0;
}

double validate_number(double lower_limit, double upper_limit, const char * prompt) {
    double value;
    char next_symbol;
    char valid = 0;
    while (!valid) {
        printf("%s", prompt);
        if (scanf("%lf%c", &value, &next_symbol) == 2
        && next_symbol == '\n') {
            if(value >= lower_limit && value <= upper_limit){
            valid = 1;
            }
            else{
                printf("Invalid input. Value must be a number between %g and %g.\n", lower_limit, upper_limit);
            }
        }
        else{
        printf("Invalid input. Value must be a number\n");
        while (getchar() != '\n');
        }
    }
    return value;
}

int validate_int_number(int lower_limit, int upper_limit, const char * prompt) {
    int value;
    char next_symbol;
    char valid = 0;
    while (!valid) {
        printf("%s", prompt);
        if (scanf("%d%c", &value, &next_symbol) == 2
        && next_symbol == '\n') {
            if(value >= lower_limit && value <= upper_limit){
            valid = 1;
            }
            else{
                printf("Invalid input. Value must be number between %d and %d.\n", (int)lower_limit, (int)upper_limit);
            }
        }
        else{
        printf("Invalid input. Value must be an integer number\n");
        while (getchar() != '\n');
        }
    }
    return value;
}

void validate_interval(double *lower, double *higher, int function_index, double eps) {
    char lower_bound_prompt[PROMPT_LENGTH], upper_bound_prompt[PROMPT_LENGTH];
    snprintf(lower_bound_prompt, sizeof lower_bound_prompt, "a = (from %g to %g): ", LOWER_LIMIT, UPPER_LIMIT-GAP);
    *lower = validate_number(LOWER_LIMIT, UPPER_LIMIT-GAP, lower_bound_prompt);
    snprintf(upper_bound_prompt, sizeof upper_bound_prompt, "b = (from %g to %g): ", *lower + GAP, UPPER_LIMIT);
    *higher = validate_number(*lower + GAP-MIN_EPSILON, UPPER_LIMIT, upper_bound_prompt);
}

int localize_root(double (*fpr)(double), double *lower, double *higher, double gap) {
    double region = (*higher - *lower), x;
    char flag = 0;
    do{
        region /= 2.0;
        x = *lower;
        while (x < *higher-region) {
            if ((*fpr)(x+region) * (*fpr)(x) < 0) {
                flag = 1;
                break;
            }
            x += region;
        }
    } while (!flag && gap < region);
    if (flag) {
        *lower = x;
        *higher = x + region;
        return 1;
    }
    return 0;
}

double bisection_solve(double (*fpr)(double), double lower, double higher, double eps) {
    double x = (lower + higher) / 2.0;
    while (fabs(higher - lower) > eps) {
        x = (lower + higher) / 2.0;
        ((*fpr)(lower) * (*fpr)(x) > 0) ? (lower = x) : (higher = x);
    }
    return x;
}

double newton_solve(double (*fpr)(double), double lower, double higher, double eps, char *solved) {
    const int max_iterations = 1000;double x = higher;
    double delta;
    int iteration = 0;
    do {
        double dfx = func_derivative(x, fpr);
        if (fabs(dfx) < MIN_EPSILON) {
            *solved = 0;
            return 0;
        }
        delta = fpr(x) / dfx;
        x = x - delta;
        if (x < lower || x > higher) {
            *solved = 0;
            return 0;
        }
        iteration++;
        if (iteration >= max_iterations) {
            *solved = 0;
            return 0;
        }
    } while (fabs(delta) > eps);
    *solved = 1;
    return x;
}

double (*func_dispatcher(int *choice))(double){
    char *message = "Choose the function\n1. cos(y/x)-2*sin(1/x)+1/x = 0\n2. sin(log(x)) - cos(log(x)) + y *log(x) = 0\n";
    *choice = validate_int_number(1, NUM_FUNCTIONS, message)-1;
    return dispatch_table[*choice];
}

double func_one(double x){
    return (cos(y/x)-2*sin(1.0/x)+1.0/x);
}

double func_two(double x){
    return sin(log(x)) - cos(log(x)) + y *log(x);
}

double func_derivative(double x, double (*fpr)(double)) {
    static const double SQRT_DBL_EPSILON = 1.4901161193847656e-8;
    double delta = SQRT_DBL_EPSILON * fmax(fabs(x), 1.0);
    return ((*fpr)(x + delta) - (*fpr)(x)) / delta;
}