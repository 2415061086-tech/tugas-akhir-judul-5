#include <iostream>
using namespace std;

struct Barang {
    int harga;
    string nama;
    Barang* left;
    Barang* right;
    Barang(int h, string n): harga(h), nama(n), left(nullptr), right(nullptr) {}
};

Barang* tambahBarang(Barang* root, int harga, string nama) {
    if (!root) return new Barang(harga, nama);
    if (harga < root->harga) root->left = tambahBarang(root->left, harga, nama);
    else if (harga > root->harga) root->right = tambahBarang(root->right, harga, nama);
    return root;
}

bool cariBarang(Barang* root, int harga) {
    if (!root) return false;
    if (root->harga == harga) return true;
    if (harga < root->harga) return cariBarang(root->left, harga);
    return cariBarang(root->right, harga);
}

void tampilInorder(Barang* root) {
    if (!root) return;
    tampilInorder(root->left);
    cout << "Nama: " << root->nama << " | Harga: Rp" << root->harga << endl;
    tampilInorder(root->right);
}

void tampilPreorder(Barang* root) {
    if (!root) return;
    cout << "Nama: " << root->nama << " | Harga: Rp" << root->harga << endl;
    tampilPreorder(root->left);
    tampilPreorder(root->right);
}

void tampilPostorder(Barang* root) {
    if (!root) return;
    tampilPostorder(root->left);
    tampilPostorder(root->right);
    cout << "Nama: " << root->nama << " | Harga: Rp" << root->harga << endl;
}

int hargaTermurah(Barang* root) {
    if (!root) return -1;
    while (root->left) root = root->left;
    return root->harga;
}

int hargaTermahal(Barang* root) {
    if (!root) return -1;
    while (root->right) root = root->right;
    return root->harga;
}

int jumlahBarang(Barang* root) {
    if (!root) return 0;
    return 1 + jumlahBarang(root->left) + jumlahBarang(root->right);
}

long long totalHarga(Barang* root) {
    if (!root) return 0;
    return root->harga + totalHarga(root->left) + totalHarga(root->right);
}

int main() {
    Barang* root = nullptr;
    int pilih, harga;
    string nama;

    do {
        cout << "\n=== SISTEM HARGA BARANG MINIMARKET ===\n";
        cout << "1. Tambah Barang\n2. Cari Barang\n3. Tampilkan Semua Barang (Inorder)\n";
        cout << "4. Tampilkan Struktur (Preorder)\n5. Reset Data (Postorder)\n";
        cout << "6. Lihat Harga Termurah\n7. Lihat Harga Termahal\n";
        cout << "8. Jumlah Barang\n9. Total Harga Barang\n10. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan nama barang: ";
            cin >> nama;
            cout << "Masukkan harga barang: Rp";
            cin >> harga;
            root = tambahBarang(root, harga, nama);
        } else if (pilih == 2) {
            cout << "Masukkan harga barang yang ingin dicari: Rp";
            cin >> harga;
            cout << (cariBarang(root, harga) ? "Barang ditemukan!\n" : "Barang tidak ditemukan.\n");
        } else if (pilih == 3) {
            cout << "\n=== Daftar Barang (Dari Termurah ke Termahal) ===\n";
            tampilInorder(root);
        } else if (pilih == 4) {
            cout << "\n=== Struktur Penyimpanan (Preorder) ===\n";
            tampilPreorder(root);
        } else if (pilih == 5) {
            cout << "\n=== Reset Data Barang (Postorder) ===\n";
            tampilPostorder(root);
        } else if (pilih == 6) {
            cout << "Harga Termurah: Rp" << hargaTermurah(root) << endl;
        } else if (pilih == 7) {
            cout << "Harga Termahal: Rp" << hargaTermahal(root) << endl;
        } else if (pilih == 8) {
            cout << "Jumlah Barang: " << jumlahBarang(root) << endl;
        } else if (pilih == 9) {
            cout << "Total Semua Harga Barang: Rp" << totalHarga(root) << endl;
        }

    } while (pilih != 10);

    cout << "Program selesai.\n";
    return 0;
}
