#include <iostream>
using namespace std;

// 1. Definisi Node menggunakan struct (tanpa class)
struct Node {
    int data;
    Node* next;
};

// 2. Fungsi untuk menyisipkan node di awal (insert from the beginning)
// Menggunakan referensi pointer (Node*& head) agar pointer head di main ikut terupdate
void insertBeginning(Node*& head, int value) {
    Node* newNode = new Node(); // Alokasi memori untuk node baru
    newNode->data = value;      // Isi data
    newNode->next = head;       // Hubungkan ke node yang sebelumnya di awal
    head = newNode;             // Pindahkan head ke node baru
}

// 3. Fungsi untuk menampilkan isi linked list (show output)
void showList(Node* head) {
    if (head == nullptr) {
        cout << "Linked List kosong!" << endl;
        return;
    }

    Node* current = head;
    cout << "Isi Linked List: ";
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << " -> NULL" << endl;
}

int main() {
    // Inisialisasi linked list kosong
    Node* head = nullptr;

    // Menyisipkan data dari awal
    cout << "Menambahkan data 30, 20, dan 10 ke awal list...\n";
    insertBeginning(head, 30);
    insertBeginning(head, 20);
    insertBeginning(head, 10);

    // Menampilkan output list
    showList(head);

    return 0;
}
