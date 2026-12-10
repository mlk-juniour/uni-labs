#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QUEUE_SIZE 10

typedef struct Queue
{
    char elements [QUEUE_SIZE];
    int handle;
} MyQueue;

void initQueue(MyQueue* queue);

int enqueue(MyQueue* queue, char value);

int dequeue(MyQueue* queue, char* out);

int isVowel(char symbol);

void filerLess(MyQueue* queue,MyQueue* newQueue, int symbol);

char leastElement(MyQueue* queue);

void removeVowels(MyQueue* queue);

void printQueue(MyQueue* queue);

int main(void) {
    
    int wantedValue;
    MyQueue queue;
    initQueue(&queue);
    MyQueue newQueue;
    initQueue(&newQueue);

    srand(time(NULL));

    for (int i = 0; i < QUEUE_SIZE; i++) {
        enqueue(&queue, (char)(48 + rand()%79));
    }

    printf("Initial queue -->\n");
    printQueue(&queue);

    printf("\n");

    printf("Your wanted value -> \n");
    scanf("%d", &wantedValue);

    filerLess(&queue,&newQueue,wantedValue);

    printf("Queue with elements less than inputted -->\n");
    printQueue(&newQueue);

    printf("The least element in the new queue --> | %c - %d | \n", leastElement(&newQueue), (int)leastElement(&newQueue));


    printf("\n");

    removeVowels(&queue);
    printf("Initial queue without vowels -->\n");
    printQueue(&queue);


    return 0;
}

void initQueue(MyQueue* queue) {
    queue->handle = 0;
}

int enqueue(MyQueue* queue, char value) {
    if (queue->handle < QUEUE_SIZE) {
        queue->elements[queue->handle] = value;
        queue->handle++;
        return 1;
    }
    return 0;
}

int dequeue(MyQueue* queue, char* out) {
    if (queue->handle == 0) {
        return 0;
    }
    *out = queue->elements[0];
    for (int i = 0; i < queue->handle-1; i++) {
        if (queue->handle != 0) {
            queue->elements[i] = queue->elements[i+1];
        }
    }
    queue->handle--;
    return 1;
}

int isVowel(char symbol) {
    symbol = (char)tolower(symbol);
    if (symbol == 'a' || symbol == 'e' || symbol == 'i' || symbol == 'o' || symbol == 'u' || symbol == 'y') return 1;
    return 0;
}

void filerLess(MyQueue* queue,MyQueue* newQueue, int symbol) {
    for (int i = 0; i < queue->handle; i++) {
        if ((int)queue->elements[i] < symbol) {
            enqueue(newQueue,queue->elements[i]);
        }
    }
}

char leastElement(MyQueue* queue) {
    char leastElement = 127;
    for (int i = 0; i < queue->handle; i++) {
        if (queue->elements[i] < leastElement) {
            leastElement = queue->elements[i];
        }
    }
    return leastElement;
}

void removeVowels(MyQueue* queue) {
    char symbol;
    int n = queue->handle;
    for (int i = 0; i < n; i++) {
        dequeue(queue,&symbol);
        if (!isVowel(symbol)) {
            enqueue(queue,symbol);
        }
    }
}

void printQueue(MyQueue* queue) {
    for (int i = 0; i < queue->handle; i++) {
        printf("%c - %d | ", queue->elements[i], (int) queue->elements[i]);
    }
    printf("\n");
}