#include <iostream>
using namespace std;

struct TripOption {
    int cost;          // total trip cost in PKR (AVL key)
    double time;       // total travel time
    char mode[10];     // Car / Train / Flight
    char route[100];   // e.g. "Islamabad -> Murree"
};

struct AVLNode {
    TripOption trip;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* node) {
        if (node == NULL)
            return 0;
        return node->height;
    }

    int balanceFactor(AVLNode* node) {
        if (node == NULL)
            return 0;
        return height(node->left) - height(node->right);
    }

    void updateHeight(AVLNode* node) {
        int l = height(node->left);
        int r = height(node->right);
        if (l > r)
            node->height = l + 1;
        else
            node->height = r + 1;
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Equal costs go to the right subtree
    AVLNode* insert(AVLNode* node, TripOption trip) {
        if (node == NULL) {
            AVLNode* newNode = new AVLNode;
            newNode->trip = trip;
            newNode->height = 1;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }

        if (trip.cost < node->trip.cost)
            node->left = insert(node->left, trip);
        else
            node->right = insert(node->right, trip);

        updateHeight(node);
        int balance = balanceFactor(node);

        // LL case
        if (balance > 1 && trip.cost < node->left->trip.cost)
            return rotateRight(node);

        // RR case
        if (balance < -1 && trip.cost >= node->right->trip.cost)
            return rotateLeft(node);

        // LR case
        if (balance > 1 && trip.cost >= node->left->trip.cost) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // RL case
        if (balance < -1 && trip.cost < node->right->trip.cost) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void inOrder(AVLNode* node) {
        if (node == NULL)
            return;
        inOrder(node->left);
        cout << node->trip.mode
             << " | Cost: " << node->trip.cost << " PKR"
             << " | Time: " << node->trip.time << " hrs"
             << " | Route: " << node->trip.route << endl;
        inOrder(node->right);
    }

    void destroy(AVLNode* node) {
        if (node == NULL)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() {
        root = NULL;
    }

    void insert(TripOption trip) {
        root = insert(root, trip);
    }

    void displayRanked() {        // cheapest to most expensive
        if (root == NULL)
            cout << "No trip options available." << endl;
        else
            inOrder(root);
    }

    void clear() {
        destroy(root);
        root = NULL;
    }
};
