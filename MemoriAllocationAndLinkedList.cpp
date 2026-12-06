#include <iostream>
using namespace std;  

struct node {
    int data;
    node* next;
};

void insertBeginning(node*& head, int value) {
    node* newNode = new node;
    newNode->data = value;
    newNode->next = head;
    head = newNode;
}
void insertEnd(node*& head, int value) {
    node* newNode = new node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        return;
    }

    node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void showlist(node* head) {
    if (head == nullptr) {
        cout << "Linked List Kosong!" << endl;
        return;
    }
    node* current = head;
    cout << "Isi Linked List: ";
    while (current != nullptr) {
        cout << current -> data;
        if (current -> next != nullptr){
            cout << " -> ";
        }
        current = current -> next;
    }
    cout <<" -> NULL" << endl;
}
    int main (){
        node* head = nullptr;
        cout << " Mneambahkan data 30, 20, dan 10 ke awal list...\n";
        insertBeginning(head, 30);
        insertBeginning(head, 20);
        insertBeginning(head, 10);
        showlist(head);

        insertEnd(head, 40);
        insertEnd(head, 50);
        showlist(head);
        return 0;
    }