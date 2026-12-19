
#include "tokolaptop.h"

int main() {
    char pilihan;

    do {
        cout << "\n===== SISTEM PENJUALAN TOKO LAPTOP =====\n";
        cout << "a. Tambahkan Pembeli\n";
        cout << "b. Tambahkan Laptop\n";
        cout << "c. Tambahkan Transaksi\n";
        cout << "d. Hapus Pembeli\n";
        cout << "e. Hapus Laptop\n";
        cout << "f. Hapus Transaksi\n";
        cout << "g. Cari Pembeli\n";
        cout << "h. Cari Laptop\n";
        cout << "i. Cari Transaksi\n";
        cout << "j. Tampilkan Semua Pembeli\n";
        cout << "k. Tampilkan Semua Laptop\n";
        cout << "l. Tampilkan Laptop dari Pembeli\n";
        cout << "m. Tampilkan Pembeli dari Laptop Tertentu\n";
        cout << "n. Tampilkan Laptop Beserta Pembelinya\n";
        cout << "o. Tampilkan Pembeli Beserta Laptopnya\n";
        cout << "p. Hitung Transaksi dari Pembeli\n";
        cout << "q. Hitung Transaksi dari Laptop\n";
        cout << "r. Hitung Laptop Tanpa Transaksi\n";
        cout << "s. Hitung Pembeli Tanpa Transaksi\n";
        cout << "t. Edit Transaksi / Mengganti Laptop\n";
        cout << "x. Keluar\n";

        cout << "\nMasukkan Pilihan: ";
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
                showAllChildRelation();
                break;

            case 'o':
                showAllParentRelation();
                break;

            case 'p':
                countChildParent();
                break;

            case 'q':
                countRelationChild();
                break;

            case 'r':
                countChildTanpaRelasi();
                break;

            case 's':
                countParentTanpaRelasi();
                break;

            case 't':
                editRelation();
                break;

            case 'x':
                cout << "\nProgram selesai!\n";
                break;

            default:
                cout << "\nPilihan tidak tersedia!\n";
        }

    } while (pilihan != 'x');

    return 0;
}
