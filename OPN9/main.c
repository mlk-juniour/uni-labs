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
typedef struct record {
    char name[40];
    float square;
    float nas;
}a,*add;

int main(void) {
    printMenu();
    return 0;
}
