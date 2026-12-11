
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
        cout << "i. Cari Transaksi\n";
        cout << "j. Tampilkan Semua Data Pembeli\n";
        cout << "k. Tampilkan Semua Data Laptop\n";
        cout << "l. Tampilkan Laptop dari Pembeli\n";
        cout << "m. Tampilkan Pembeli dari Laptop\n";
        cout << "n. Tampilkan Pembeli Beserta Relasi\n";
        cout << "o. Tampilkan Laptop Beserta Relasi\n";
        cout << "p. Hitung Jumlah Child dari Pembeli\n";
        cout << "x. Keluar\n";

        cout << "\nPilihan: ";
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

            case 'j':
                showAllParent();
                break;

            case 'k':
                showAllChild();
                break;

            case 'l':
                showChildParent();
                break;

            case 'm':
                showParentChild();
                break;

            case 'n':
                showAllParentRelation();
                break;

            case 'o':
                showAllChildRelation();
                break;

            case 'p':
                countChildParent();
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
