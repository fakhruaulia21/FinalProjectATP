#include <iostream>
#include <string>
using namespace std;

const int MAX = 5;

class StackArray {
private:
    string data[MAX];
    int top;

public:
    StackArray() {
        top = -1;   // -1 = stack kosong
    }

    bool isFull()  { return top == MAX - 1; }
    bool isEmpty() { return top == -1; }

    // Tambah kata ke stack
    void push(string word) {
        if (isFull()) {
            cout << "[!] Stack penuh! Maksimal " << MAX << " kata.\n";
            return;
        }
        data[++top] = word;
        cout << "[+] Kata \"" << word << "\" ditambahkan.\n";
    }

    // Undo = hapus kata paling akhir (LIFO)
    void undo() {
        if (isEmpty()) {
            cout << "[!] Tidak ada kata yang bisa di-undo.\n";
            return;
        }
        cout << "[-] Undo kata: \"" << data[top] << "\"\n";
        top--;
    }

    // Tampilkan isi stack
    void display() {
        if (isEmpty()) {
            cout << "[i] Stack kosong.\n";
            return;
        }
        cout << "[i] Isi stack (bottom -> top): ";
        for (int i = 0; i <= top; i++) {
            cout << data[i] << " ";
        }
        cout << "\n";
    }
};

int main() {
    StackArray s;
    int pilih;
    string kata;

    do {
        cout << "\n===== MENU UNDO (ARRAY) =====\n";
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