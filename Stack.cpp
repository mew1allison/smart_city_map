#include <iostream>
using namespace std;

// ---------- Stack of cities (Trip History / Return Route) ----------
struct StackNode {
    int city;
    StackNode* next;
};

class Stack {
private:
    StackNode* top;

public:
    Stack() {
        top = NULL;
    }

    void push(int city) {
        StackNode* node = new StackNode;
        node->city = city;
        node->next = top;
        top = node;
    }

    int pop() {
        StackNode* temp = top;
        int city = temp->city;
        top = top->next;
        delete temp;
        return city;
    }

    bool isEmpty() {
        return top == NULL;
    }
};

// ---------- Stack of closed roads (Undo Last Road Closure) ----------
struct ClosedRoad {
    int from;
    int to;
    int distance;
    int speed;
    int fare;
    char mode[10];
};

struct RoadNode {
    ClosedRoad road;
    RoadNode* next;
};

class RoadStack {
private:
    RoadNode* top;

public:
    RoadStack() {
        top = NULL;
    }

    void push(ClosedRoad road) {
        RoadNode* node = new RoadNode;
        node->road = road;
        node->next = top;
        top = node;
    }

    ClosedRoad pop() {
        RoadNode* temp = top;
        ClosedRoad road = temp->road;
        top = top->next;
        delete temp;
        return road;
    }

    bool isEmpty() {
        return top == NULL;
    }
};
