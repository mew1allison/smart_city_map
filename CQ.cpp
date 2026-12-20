const int MAX_STOPS = 10;

class CircularQueue {
private:
    int data[MAX_STOPS];
    int front;
    int rear;
    int count;

public:
    CircularQueue() {
        front = 0;
        rear = MAX_STOPS - 1;
        count = 0;
    }

    void enqueue(int city) {      // call only when queue is not full
        rear = (rear + 1) % MAX_STOPS;
        data[rear] = city;
        count++;
    }

    int dequeue() {               // call only when queue is not empty
        int city = data[front];
        front = (front + 1) % MAX_STOPS;
        count--;
        return city;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_STOPS;
    }
};
