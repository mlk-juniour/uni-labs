#include <stdio.h>
#include <string.h>
FILE *fil;

typedef struct record {
    char name[40];
    float square;
    float nas;
}a,*add;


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
        if (!scanf("%d%c", &menuOption, &nextSymbol) || menuOption < 0 || menuOption > 10 || nextSymbol != '\n') {
            err = 0;
            printf("Invalid input. Please try again.\n");
            while (getchar() != '\n');
        }
    }while(err != 1);

    return menuOption;
}

void createFile(void) {

    printf("Input your filename with .txt at the end (max 40 symbols)--> ");
    char buffer[41];
    fgets(buffer, sizeof buffer, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    fil = fopen(buffer, "w+");
    if (fil == NULL) {
        printf("Unable to open file for writing.\n");
    }
    else {
        printf("File successfully created.\n");
    }
    fputs("mama papa",fil);
    fclose(fil);
}

void readFile(void) {
    printf("Which file do you want to read --> ");
    char buffer[256];
    fgets(buffer, sizeof buffer, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    fil = fopen(buffer, "r");
    if (fil == NULL) {
        printf("Unable to open file for reading.\n");
    }
    while (fgets(buffer, sizeof buffer, fil) != NULL) {
        printf("%s", buffer);
    }
    fclose(fil);
}

void deleteFile(void) {
    printf("Which file do you want to delete --> ");
    char buffer[256];
    fgets(buffer, sizeof buffer, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    if (remove(buffer) == 0) {
        printf("File successfully deleted.\n");
    }
    else {
        printf("Unable to delete file.\n");
    }
}

void createRecord(void) {
    printf("In which file do you want to add a record --> ");
    char buffer[256];
    fgets(buffer, sizeof buffer, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    fil = fopen(buffer, "a");
    if (fil == NULL) {
        printf("Unable to open file for writing.\n");
    }
    else {
        printf("Enter the region: ");
        fgets(buffer, sizeof buffer, stdin);
        fputs(buffer, fil);
        printf("\n");

        printf("Enter the area: ");
        fgets(buffer, sizeof buffer, stdin);
        fputs(buffer, fil);
        printf("\n");

        printf("Enter the population: ");
        fgets(buffer, sizeof buffer, stdin);
        fputs(buffer, fil);
        printf("\n");

        fclose(fil);
        printf("Record successfully added.\n");
    }
}
int main(void) {
    do {
        printMenu();
        switch (menuOption()) {
            case 0:
                createFile();
                break;
            case 1:
                readFile();
                break;
            case 2:
                deleteFile();
                break;
            case 3:
                createRecord();
                break;
        }
    }while (menuOption() != 9);


    // sonya.txt
    return 0;
}
