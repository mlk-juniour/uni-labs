#include <stdio.h>
#include <math.h>


#define MIN_VALUE 1e-15
#define MAX_VALUE 1e15
#define PI 3.14159265358979323846

// int validateParam(double parameter) {
//     char nextSymb;
//
//     if (!scanf("%lf%c",&parameter, &nextSymb) || nextSymb != '\n') {
//         while (getchar() != '\n');
//         // printf("Invalid input. Try again\n");
//         return 1;
//     }
//     return 0;
// }

typedef struct {
    double a,b,c,d;
}circuitParams;

typedef struct {
    double realNumber;
    double imaginaryNumber;
}complexNumber;

double resonance (double L,double C) {
    double resonance = 1.0/(2.0*PI*sqrt(L*C));
    return resonance;
}

circuitParams circuit1(double L,double C, double R, double W) {
    circuitParams parameters;
    parameters.a = L/C;
    parameters.b = -R/(W*C);
    parameters.c = R;
    parameters.d = W*L - 1/(W*C);
    return parameters;
}

circuitParams circuit2(double L,double C, double R, double W) {
    circuitParams parameters;
    parameters.a = L/C;
    parameters.b = R/(W*C);
    parameters.c = R;
    parameters.d = W*L - 1/(W*C);
    return parameters;
}

circuitParams circuit3(double L,double C, double R1, double R2, double W) {
    circuitParams parameters;
    parameters.a = R1*R2;
    parameters.b = R1*(W*L - 1/(W*C));
    parameters.c = R1 + R2;
    parameters.d = W*L - 1/(W*C);
    return parameters;
}

circuitParams circuit4(double L,double C, double R1, double R2, double W) {
    circuitParams parameters;
    parameters.a = R1*R2 + L/C;
    parameters.b = W*L*R1 - R2/(W*C);
    parameters.c = R1 + R2;
    parameters.d = W*L - 1/(W*C);
    return parameters;
}

complexNumber complexNum(circuitParams parameters) {
    complexNumber complexNum;

    // complexNum.realNumber = (parameters.a * parameters.c + parameters.b * parameters.d) / (pow(parameters.c,2) + pow(parameters.d,2));
    complexNum.realNumber = (parameters.a * parameters.c + parameters.b * parameters.d) / (pow(parameters.c,2) + pow(parameters.d,2));
    complexNum.imaginaryNumber = (parameters.b * parameters.c - parameters.a * parameters.d) / (pow(parameters.c,2) + pow(parameters.d,2));
    return complexNum;
}
int main(void) {
    char err, nextSymb;
    int circuit;
    double r,r1,r2,l,c,fmin,fmax,df;

    do {
        err = 0;
        printf("Choose circuit: [1,2,3,4]\n");
        if (!scanf("%d%c",&circuit, &nextSymb) || nextSymb != '\n') {
            while (getchar() != '\n');
            printf("Invalid input. Try again\n");
            err = 1;
        }
        if (circuit < 1 || circuit > 4) {
            printf("Invalid circuit. Try again\n");
            err = 1;
        }
    }while (err != 0);

    do {
        err = 0;
        printf("L [1e-15 - 1e15]:\n");
        if (!scanf("%lf%c",&l, &nextSymb) || nextSymb != '\n' || l < 0) {
            while (getchar() != '\n');
            printf("Invalid input. Try again\n");
            err = 1;
        }
        if (l < MIN_VALUE || l > MAX_VALUE) {
            printf("Invalid input. The value is out of limits\n");
            err = 1;
        }
    }while (err != 0);

    do {
        err = 0;
        printf("C [1e-15 - 1e15]:\n");
        if (!scanf("%lf%c",&c, &nextSymb) || nextSymb != '\n' || c < 0) {
            while (getchar() != '\n');
            printf("Invalid input. Try again\n");
            err = 1;
        }
        if (c < MIN_VALUE || c > MAX_VALUE) {
            printf("Invalid input. The value is out of limits\n");
            err = 1;
        }
    }while (err != 0);

    if (circuit == 3 || circuit == 4) {
        do {
            err = 0;
            printf("R1 [1e-15 - 1e15]:\n");
            if (!scanf("%lf%c",&r1, &nextSymb) || nextSymb != '\n' || r1 < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Try again\n");
                err = 1;
            }if (r1 < MIN_VALUE || r1 > MAX_VALUE) {
                printf("Invalid input. The value is out of limits\n");
                err = 1;
            }

        }while (err != 0);

        do {
            err = 0;
            printf("R2 [1e-15 - 1e15]:\n");
            if (!scanf("%lf%c",&r2, &nextSymb) || nextSymb != '\n' || r2 < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Try again\n");
                err = 1;
            }
            if (r2 < MIN_VALUE || r2 > MAX_VALUE) {
                printf("Invalid input. The value is out of limits\n");
                err = 1;
            }
        }while (err != 0);
    }
    else {
        do {
            err = 0;
            printf("R [1e-15 - 1e15]:\n");
            if (!scanf("%lf%c",&r, &nextSymb) || nextSymb != '\n' || r < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Try again\n");
                err = 1;
            }
            if (r < MIN_VALUE || r > MAX_VALUE) {
                printf("Invalid input. The value is out of limits\n");
                err = 1;
            }
        }while (err != 0);
    }

    do {
        do {
            err = 0;
            printf("fmin [1e-15 - 1e15]:\n");
            if (!scanf("%lf%c",&fmin, &nextSymb) || nextSymb != '\n' || fmin < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Try again\n");
                err = 1;
            }
            if (fmin < MIN_VALUE || fmin > MAX_VALUE) {
                printf("Invalid input. The value is out of limits\n");
                err = 1;
            }

        }while (err != 0);

        do {
            err = 0;
            printf("fmax [1e-15 - 1e15]:\n");
            if (!scanf("%lf%c",&fmax, &nextSymb) || nextSymb != '\n' || fmax < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Try again\n");
                err = 1;
            }
            if (fmin < MIN_VALUE || fmin > MAX_VALUE) {
                printf("Invalid input. The value is out of limits\n");
                err = 1;
            }
        }while (err != 0);

        if (fmin > fmax) {
            printf("Invalid input. Fmin can't be greater then Fmax\n");
        }

    }while (fmax < fmin);


    do {
        err = 0;
        printf("df [1e-15 - 1e15]:\n");
        if (!scanf("%lf%c",&df, &nextSymb) || nextSymb != '\n' || df < 0) {
            while (getchar() != '\n');
            printf("Invalid input. Try again\n");
            err = 1;
        }
        if (df < MIN_VALUE || df > MAX_VALUE) {
            printf("Invalid input. The value is out of limits\n");
            err = 1;
        }
    }while (err != 0);
    printf("\n");

    printf("resonance frequency --> %e\n", resonance(l,c));
    int i = 0;
    for (double f = fmin; f <= fmax; f+=df) {
        double w = 2.0*PI*f;
        switch (circuit) {
            case 1:
                // double real = complexNum(circuit1(l,c,r,w)).realNumber;
                printf("f%d=%.3lf    Z=%e + i * %e\n", i, f, complexNum(circuit1(l,c,r,w)).realNumber, complexNum(circuit1(l,c,r,w)).imaginaryNumber);
                break;
            case 2:
                printf("f%d=%.3lf    Z=%e + i * %e\n", i , f, complexNum(circuit2(l,c,r,w)).realNumber, complexNum(circuit2(l,c,r,w)).imaginaryNumber);
                break;
            case 3:
                printf("f%d=%.3lf    Z=%e + i * %e\n", i , f, complexNum(circuit3(l,c,r1,r2,w)).realNumber, complexNum(circuit3(l,c,r1,r2,w)).imaginaryNumber);
                break;
            case 4:
                printf("%d=%.3lf    Z=%e + i * %e\n", i , f, complexNum(circuit4(l,c,r1,r2,w)).realNumber, complexNum(circuit4(l,c,r1,r2,w)).imaginaryNumber);
                break;
        }
        i++;
    }
    
    return 0;
}
