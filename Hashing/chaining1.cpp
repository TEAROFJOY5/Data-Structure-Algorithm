
#include<iostream>
using namespace std;

#define SIZE 10

struct Node
{
    int data;
    Node* next;
};

int main()
{
    Node* hashTable[SIZE];

    // Initialize all positions
    for(int i=0; i<SIZE; i++)
    {
        hashTable[i] = NULL;
    }

    int n, key, index;

    cout << "Enter number of elements: ";
    cin >> n;

    for(int i=0; i<n; i++)
    {
        cout << "Enter key: ";
        cin >> key;

        index = key % SIZE;

        // Create new node
        Node* newNode = new Node;

        newNode->data = key;
        newNode->next = NULL;

        // Insert at beginning of linked list
        newNode->next = hashTable[index];

        hashTable[index] = newNode;
    }

    cout << "\nHash Table:\n";

    for(int i=0; i<SIZE; i++)
    {
        cout << i << " --> ";

        Node* temp = hashTable[i];

        while(temp != NULL)
        {
            cout << temp->data << " --> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }

    return 0;
}
