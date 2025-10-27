#include <stdio.h>
#include <stdlib.h> // For exit()
#include <limits.h> // For INT_MIN, used as an error value

// Define the maximum size of the stack
#define MAX_SIZE 100

// Define the structure for the stack
struct Stack {
    int items[MAX_SIZE]; // The array to store stack items
    int top;             // The index of the top element
};

/**
 * Initializes the stack by setting its top index to -1.
 * -1 indicates that the stack is empty.
 */
void initialize(struct Stack *s) {
    s->top = -1;
}

/**
 * Checks if the stack is full.
 * Returns 1 (true) if full, 0 (false) otherwise.
 */
int isFull(struct Stack *s) {
    return s->top == MAX_SIZE - 1;
}

/**
 * Checks if the stack is empty.
 * Returns 1 (true) if empty, 0 (false) otherwise.
 */
int isEmpty(struct Stack *s) {
    return s->top == -1;
}

/**
 * Adds (pushes) an element onto the top of the stack.
 * Checks for stack overflow.
 */
void push(struct Stack *s, int value) {
    if (isFull(s)) {
        printf("Error: Stack Overflow\n");
        return; // Can't add to a full stack
    }
    // Increment top, then add the item
    s->top++;
    s->items[s->top] = value;
    printf("%d pushed to stack\n", value);
}

/**
 * Removes (pops) the top element from the stack.
 * Checks for stack underflow.
 * Returns the popped value, or INT_MIN if the stack was empty.
 */
int pop(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Error: Stack Underflow\n");
        return INT_MIN; // Return a special error value
    }
    // Get the top item, then decrement top
    int item = s->items[s->top];
    s->top--;
    return item;
}

/**
 * Returns the top element of the stack without removing it.
 * Checks if the stack is empty.
 */
int peek(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Error: Stack is empty\n");
        return INT_MIN; // Return a special error value
    }
    // Return the item at the top index
    return s->items[s->top];
}

/**
 * Main function to demonstrate the stack operations.
 */
int main() {
    // Create and initialize a stack
    struct Stack myStack;
    initialize(&myStack);

    printf("--- Pushing items ---\n");
    push(&myStack, 10);
    push(&myStack, 20);
    push(&myStack, 30);

    printf("\n--- Peeking at top ---\n");
    printf("Top element is: %d\n", peek(&myStack));

    printf("\n--- Popping items ---\n");
    printf("Popped: %d\n", pop(&myStack));
    printf("Popped: %d\n", pop(&myStack));

    printf("\n--- Current state ---\n");
    printf("Top element is now: %d\n", peek(&myStack));
    printf("Is stack empty? %s\n", isEmpty(&myStack) ? "Yes" : "No");

    printf("\n--- Emptying the stack ---\n");
    printf("Popped: %d\n", pop(&myStack));
    printf("Is stack empty? %s\n", isEmpty(&myStack) ? "Yes" : "No");

    printf("\n--- Testing Underflow ---\n");
    pop(&myStack); // This will print the "Stack Underflow" error

    return 0;
}
