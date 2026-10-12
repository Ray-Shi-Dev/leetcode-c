#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 30005

/* Complete this */
typedef struct {
    // Initialize variables in minStackCreate instead of here
    int top_index;
    int min_index;

    int Stack[MAX_SIZE];
    int Min_stack[MAX_SIZE];

} MinStack;

MinStack* minStackCreate() {
    // Allocate memory for the MinStack object
    MinStack* obj = (MinStack*)malloc(sizeof(MinStack));

    // Initialize indices
    obj->top_index = -1;
    obj->min_index = -1;

    return obj;
}

void minStackPush(MinStack* obj, int val) {
    //(1) stack is full
    if (obj->top_index >= MAX_SIZE - 1)
    {
        return;
    }

    //(2.1) stack isn't full - for answer stack
    //part one, add the new number
    obj->top_index++;
    obj->Stack[obj->top_index] = val;

    //(2.2) stack isn't full - for answer stack for min stack
    // if it's the first value or New smallest apearred (use <= to handle duplicate minimums)
    if (obj->min_index == -1 || val <= obj->Min_stack[obj->min_index]) {
        obj->min_index++;
        obj->Min_stack[obj->min_index] = val;
    }
}

void minStackPop(MinStack* obj) {
    if (obj->top_index == -1) //if the stack is already empty
    {
        return;
    }

    //if the smallest value is popped
    if (obj->Stack[obj->top_index] == obj->Min_stack[obj->min_index])
    {
        obj->min_index--;
    }

    // Always pop from the main stack
    obj->top_index--;
}

int minStackTop(MinStack* obj) {
    if (obj->top_index < 0)
    {
        // Return -1 to prevent compilation errors when expecting an int return
        return -1;
    }
    else {
        return obj->Stack[obj->top_index];
    }
}

int minStackGetMin(MinStack* obj) {
    // Return the top value of Min_stack
    return obj->Min_stack[obj->min_index];
}

void minStackFree(MinStack* obj) {
    // Free the dynamically allocated memory
    free(obj);
}
