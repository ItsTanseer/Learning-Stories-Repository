#include <stdio.h>
#include <stdlib.h> // For exit()
#include <limits.h> // For INT_MIN, used as an error value

// Define the maximum size of the queue
#define MAX_SIZE 10

// Define the structure for the queue
struct Queue {
    int items[MAX_SIZE];
    int front; // Index of the front element
    int rear;  // Index of the rear element
    int size;  // Current number of items in the queue
};

/**
 * Initializes the queue.
 * front is set to 0, rear is set to MAX_SIZE - 1 (to make enqueue logic simpler),
 * and size is 0 (empty).
 */
void initialize(struct Queue *q) {
    q->front = 0;
    q->rear = MAX_SIZE - 1; // rear will "wrap around" to 0 on first enqueue
    q->size = 0;
}

/**
 * Checks if the queue is full.
 * Returns 1 (true) if full, 0 (false) otherwise.
 */
int isFull(struct Queue *q) {
    return q->size == MAX_SIZE;
}

/**
 * Checks if the queue is empty.
 * Returns 1 (true) if empty, 0 (false) otherwise.
 */
int isEmpty(struct Queue *q) {
    return q->size == 0;
}

/**
 * Adds (enqueues) an element to the rear of the queue.
 * Checks for queue overflow.
 */
void enqueue(struct Queue *q, int value) {
    if (isFull(q)) {
        printf("Error: Queue Overflow\n");
        return;
    }
    // Calculate the new rear index using modulo operator
    q->rear = (q->rear + 1) % MAX_SIZE;
    // Add the item to the new rear position
    q->items[q->rear] = value;
    // Increment the size
    q->size++;
    printf("%d enqueued to queue\n", value);
}

/**
 * Removes (dequeues) the front element from the queue.
 * Checks for queue underflow.
 * Returns the dequeued value, or INT_MIN if the queue was empty.
 */
int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Error: Queue Underflow\n");
        return INT_MIN; // Return a special error value
    }
    // Get the item from the front
    int item = q->items[q->front];
    // Calculate the new front index
    q->front = (q->front + 1) % MAX_SIZE;
    // Decrement the size
    q->size--;
    return item;
}

/**
 * Returns the front element of the queue without removing it.
 */
int getFront(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Error: Queue is empty\n");
        return INT_MIN;
    }
    return q->items[q->front];
}

/**
 * Returns the rear element of the queue without removing it.
 */
int getRear(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Error: Queue is empty\n");
        return INT_MIN;
    }
    return q->items[q->rear];
}

/**
 * Main function to demonstrate the queue operations.
 */
int main() {
    // Create and initialize a queue
    struct Queue myQueue;
    initialize(&myQueue);

    printf("--- Enqueuing items ---\n");
    enqueue(&myQueue, 10);
    enqueue(&myQueue, 20);
    enqueue(&myQueue, 30);

    printf("\n--- Checking front and rear ---\n");
    printf("Front element is: %d\n", getFront(&myQueue));
    printf("Rear element is: %d\n", getRear(&myQueue));

    printf("\n--- Dequeuing one item ---\n");
    printf("Dequeued: %d\n", dequeue(&myQueue)); // Should be 10

    printf("\n--- Checking new front and rear ---\n");
    printf("New front element is: %d\n", getFront(&myQueue)); // Should be 20
    printf("Rear element is: %d\n", getRear(&myQueue));     // Should be 30

    printf("\n--- Emptying the queue ---\n");
    printf("Dequeued: %d\n", dequeue(&myQueue)); // Should be 20
    printf("Dequeued: %d\n", dequeue(&myQueue)); // Should be 30

    printf("\n--- Current state ---\n");
    printf("Is queue empty? %s\n", isEmpty(&myQueue) ? "Yes" : "No");

    printf("\n--- Testing Underflow ---\n");
    dequeue(&myQueue); // This will print the "Queue Underflow" error

    return 0;
}
