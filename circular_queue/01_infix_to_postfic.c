#include <stdio.h>

#define SIZE 5

typedef struct {
    int front;
    int rear;
    int jobs[SIZE];
} CircularQueue;

void initQueue(CircularQueue *q) {
    q->front = -1;
    q->rear = -1;
}

int isFull(CircularQueue *q) {
    return ((q->rear + 1) % SIZE == q->front);
}

int isEmpty(CircularQueue *q) {
    return (q->front == -1);
}

void enqueue(CircularQueue *q, int jobId) {
    if (isFull(q)) {
        printf("Queue Full! Cannot schedule Job #%d\n", jobId);
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % SIZE;
    q->jobs[q->rear] = jobId;
    printf("Scheduled Job #%d (front=%d, rear=%d)\n", jobId, q->front, q->rear);
}

void dequeue(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue Empty! No job to dispatch.\n");
        return;
    }
    int dispatched = q->jobs[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % SIZE;
    }
    printf("Dispatched Job #%d (front=%d, rear=%d)\n", dispatched, q->front, q->rear);
}

void display(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Active Job Queue: ");
    int i = q->front;
    while (1) {
        printf("[Job #%d] ", q->jobs[i]);
        if (i == q->rear) break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}

int main() {
    CircularQueue q;
    initQueue(&q);

    enqueue(&q, 101);
    enqueue(&q, 102);
    enqueue(&q, 103);
    enqueue(&q, 104);
    display(&q);

    dequeue(&q);
    dequeue(&q);
    display(&q);

    enqueue(&q, 105);
    enqueue(&q, 106);
    enqueue(&q, 107); /* Tests wrap-around and full condition */
    display(&q);

    return 0;
}
