#include <stdio.h>
FILE *fil;

void printMenu(void) {
    printf("Menu:\n");
    printf("File mode:          Records mode:\n");
    printf("0 - create file     3 - create record\n");
    printf("1 - read file       4 - read record\n");
    printf("2 - delete file     5 - edit record\n");
    printf("                    6 - sort record\n");
    printf("                    7 - paste record\n");
    printf("                    8 - delete record\n");
    printf("                    6 - sort record\n");
    printf("        9 - Exit the program\n");
    printf("        10 - inspect FileHeader\n");

}

int menuOption(void) {
    char nextSymbol, err;
    int menuOption;
    do {
        err = 1;
        if (!scanf("%d%c", &menuOption, &nextSymbol) || menuOption < 1 || menuOption > 10 || nextSymbol != '\n') {
            err = 0;
            printf("Invalid input. Please try again.\n");
            while (getchar() != '\n');
        }
    }while(err != 1);

    return menuOption;
}

typedef struct record {
    char name[40];
    float square;
    float nas;
}a,*add;

int main(void) {
    printMenu();
    printf("%d",menuOption());
    return 0;
}
