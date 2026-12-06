
#include "tokolaptop.h"

int main() {
    char pilihan;

    do {
        cout << "\n===== SISTEM PENGELOLAAN TOKO LAPTOP =====\n";
        cout << "a. Tambahkan Pembeli\n";
        cout << "b. Tambahkan Laptop\n";
        cout << "c. Tambahkan Transaksi\n";
        cout << "d. Hapus Pembeli\n";
        cout << "e. Hapus Laptop\n";
        cout << "f. Hapus Transaksi\n";
        cout << "g. Cari Pembeli\n";
        cout << "h. Cari Laptop\n";
        cout << "i. Cari Relasi Pembeli dan Laptop\n";
        cout << "x. Keluar\n";

        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 'a':
                insertParent();
                break;

            case 'b':
                insertChild();
                break;

            case 'c':
                insertRelation();
                break;

            case 'd':
                deleteParent();
                break;

            case 'e':
                deleteChild();
                break;

            case 'f':
                deleteRelation();
                break;

            case 'g':
                findParent();
                break;

            case 'h':
                findChild();
                break;

            case 'i':
                findRelation();
                break;

            case 'x':
                cout << "Program selesai!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 'x');

    return 0;
}
