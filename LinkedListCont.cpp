#include <iostream>
using namespace std;

void InsertAtIndex (node*& head, int value, int index) {
    if (index < 0) {
        cout << "Index tidak valid!" << endl;
        return;
    }

    if (index == 0) {
        insertBeginning(head, value);
        return;
    }

    node* newNode = new node;
    newNode->data = value;

    node* current = head;
    for (int i = 0; i < index - 1 && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Index melebihi panjang linked list!" << endl;
        delete newNode;
        return;
    }

    newNode->next = current->next;
    current->next = newNode;
}