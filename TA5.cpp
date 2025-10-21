#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int val) : key(val), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) 
        root->left = insertNode(root->left, key);
    else if (key > root->key) 
        root->right = insertNode(root->right, key);
    return root;
}

Node* searchNode(Node* root, int key) {
    if (!root || root->key == key) return root;
    if (key < root->key) return searchNode(root->left, key);
    return searchNode(root->right, key);
}

Node* findMinNode(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (!root) return nullptr;
    if (key < root->key) root->left = deleteNode(root->left, key);
    else if (key > root->key) root->right = deleteNode(root->right, key);
    else {
        if (!root->left && !root->right) {
            delete root; return nullptr;
        } else if (!root->left) {
            Node* t = root->right; delete root; return t;
        } else if (!root->right) {
            Node* t = root->left; delete root; return t;
        } else {
            Node* succ = findMinNode(root->right);
            root->key = succ->key;
            root->right = deleteNode(root->right, succ->key);
        }
    }
    return root;
}

int main() {
    Node* root = nullptr;
    int pilih, nomor;
    do {
        cout << "\n=== Sistem Nomor Buku Perpustakaan ===\n";
        cout << "1. Tambah Nomor Buku\n";
        cout << "2. Cari Nomor Buku\n";
        cout << "3. Hapus Nomor Buku\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan nomor buku: ";
            cin >> nomor;
            root = insertNode(root, nomor);
            cout << "Nomor buku " << nomor << " berhasil ditambahkan.\n";
        } 
        else if (pilih == 2) {
            cout << "Masukkan nomor buku yang ingin dicari: ";
            cin >> nomor;
            Node* found = searchNode(root, nomor);
            if (found) cout << "Nomor buku " << nomor << " ditemukan.\n";
            else cout << "Nomor buku tidak ditemukan.\n";
        } 
        else if (pilih == 3) {
            cout << "Masukkan nomor buku yang ingin dihapus: ";
            cin >> nomor;
            root = deleteNode(root, nomor);
            cout << "Buku dengan nomor " << nomor << " sudah dihapus.\n";
        }
    } while (pilih != 4);
}