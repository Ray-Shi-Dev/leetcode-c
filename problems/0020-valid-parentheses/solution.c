#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* Complete this */
bool isValid(char* s) {
    char stack[10005];
    int top = -1;

    for (int i = 0; s[i] != '\0'; i++) { // user s input array scanner
        char c = s[i];


        if (c == '(' || c == '[' || c == '{') { // if the first element is ([{, add them, or if they continously apear, also add them
            top = top + 1;
            stack[top] = c;
        }

        else {
            if (top == -1) { // if this trigger means there )]} apear without ({[ ahead
                return false;
            }

            if (stack[top] == '(' && c == ')') { // pop if () paired
                top = top - 1;
            }
            else if (stack[top] == '[' && c == ']') { // pop if [] paired
                top = top - 1;
            }
            else if (stack[top] == '{' && c == '}') { // pop if {} paired
                top = top - 1;
            }
            else {
                return false; // This triiger means )]} apear with ({[ ahead, but mismatch identical ones
            }
        }
    }


    if (top == -1) { // if stack's empty, then it means the everything pair perfectly
        return true;
    }
    else {
        return false;
    }
}
