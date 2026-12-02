
#include <iostream>
using namespace std;

const int SIZE = 10;

// Node of linked list
struct Node {
    int data;
    Node* next;
};

// Hash table
Node* hashTable[SIZE];

// Hash function
int hashFunction(int key) {
    return key % SIZE;
}

// Insert elements in sorted order
void insert(int key) {
    int index = hashFunction(key);

    Node* newNode = new Node;
    newNode->data = key;
    newNode->next = nullptr;

    // Insert at beginning if list is empty
    // or new key is smaller than first node
    if (hashTable[index] == nullptr ||
        hashTable[index]->data >= key) {

        newNode->next = hashTable[index];
        hashTable[index] = newNode;
        return;
    }

    // Find correct sorted position
    Node* temp = hashTable[index];

    while (temp->next != nullptr &&
           temp->next->data < key) {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Search for an element
bool search(int key) {
    int index = hashFunction(key);

    Node* temp = hashTable[index];

    while (temp != nullptr) {

        if (temp->data == key) {
            cout << "Element found at index: "
                 << index << endl;
            return true;
        }

        // Since list is sorted, stop early
        if (temp->data > key) {
            break;
        }

        temp = temp->next;
    }

    cout << "Element not found!" << endl;
    return false;
}

// Display hash table
void display() {
    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << " -> ";

        Node* temp = hashTable[i];

        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }
}

int main() {

    // Initialize hash table
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = nullptr;
    }

    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    // Insert elements
    for (int i = 0; i < n; i++) {
        cout << "Enter element: ";
        cin >> key;

        insert(key);
    }

    // Display table
    display();

    // Search element
    cout << "\nEnter element to search: ";
    cin >> key;

    search(key);

    return 0;
}
