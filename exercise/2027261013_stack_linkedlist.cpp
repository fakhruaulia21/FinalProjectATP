#include <iostream>
#include <string>
using namespace std;

// Node untuk linked list
struct Node {
    string word;
    Node* next;
};

class StackList {
private:
    Node* top;   // pointer ke node paling atas

public:
    StackList() {
        top = nullptr;
    }

    bool isEmpty() { return top == nullptr; }

    // Tambah kata ke stack (push di depan/top)
    void push(string word) {
        Node* baru = new Node;
        baru->word = word;
        baru->next = top;
        top = baru;
        cout << "[+] Kata \"" << word << "\" ditambahkan.\n";
    }

    // Undo = hapus node paling atas (LIFO)
    void undo() {
        if (isEmpty()) {
            cout << "[!] Tidak ada kata yang bisa di-undo.\n";
            return;
        }
        Node* temp = top;
        cout << "[-] Undo kata: \"" << temp->word << "\"\n";
        top = top->next;
        delete temp;
    }

    // Tampilkan isi stack
    void display() {
        if (isEmpty()) {
            cout << "[i] Stack kosong.\n";
            return;
        }
        cout << "[i] Isi stack (top -> bottom): ";
        for (Node* p = top; p != nullptr; p = p->next) {
            cout << p->word << " ";
        }
        cout << "\n";
    }

    // Destructor: bersihkan memori
    ~StackList() {
        while (top != nullptr) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

int main() {
    StackList s;
    int pilih;
    string kata;

    do {
        cout << "\n===== MENU UNDO (LINKED LIST) =====\n";
        cout << "1. Tambah kata (push)\n";
        cout << "2. Undo (pop)\n";
        cout << "3. Tampilkan stack\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "Masukkan kata: ";
                cin >> kata;
                s.push(kata);
                break;
            case 2:
                s.undo();
                break;
            case 3:
                s.display();
                break;
            case 0:
                cout << "Keluar program.\n";
                break;
            default:
                cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    return 0;
}