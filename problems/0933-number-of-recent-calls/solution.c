#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10000

typedef struct {
    int data[MAX_SIZE];
    int front;
    int rear;
} RecentCounter;



/* Create an empty queue */
RecentCounter* recentCounterCreate() {
    RecentCounter* obj = (RecentCounter*)malloc(sizeof(RecentCounter));

    obj->front = 0;
    obj->rear = 0;

    return obj;
}


/* Add an element to the queue */
void enqueue(RecentCounter* obj, int value) {
    obj->data[obj->rear++] = value;
}


/* Remove the front element */
void dequeue(RecentCounter* obj) {
    if (obj->front < obj->rear) {
        obj->front++;
    }
}


/* Get the front element */
int queueFront(RecentCounter* obj) {
    return obj->data[obj->front];
}


/* Check whether the queue is empty */
int queueEmpty(RecentCounter* obj) {
    return obj->front == obj->rear;
}


/* Get the number of elements in the queue */
int queueSize(RecentCounter* obj) {
    return obj->rear - obj->front;
}




/* Complete this */
int recentCounterPing(RecentCounter* obj, int t) {
    enqueue(obj, t);

    while (!queueEmpty(obj) && queueFront(obj) < t - 3000) {
        dequeue(obj);
    }

    return queueSize(obj);
}
/***************************************************************/

void recentCounterFree(RecentCounter* obj) {
    free(obj);
}
