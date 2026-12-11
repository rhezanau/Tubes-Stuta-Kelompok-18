
#include "tokolaptop.h"

Pembeli *headP = NULL;
Laptop *headC = NULL;
Relasi *headR = NULL;

// A. INSERT PEMBELI
void insertParent() {
    Pembeli *r = new Pembeli;

    cout << "\nID Pembeli: ";
    cin >> r->id;

    Pembeli *j = headP;
    while (j != NULL) {
        if (j->id == r->id) {
            cout << "ID Pembeli sudah ada!\n";
            delete r;
            return;
        }
        j = j->next;
    }

    cout << "Nama Pembeli: ";
    cin.ignore();
    getline(cin, r->nama);

    cout << "Nomor Telepon: ";
    cin >> r->telepon;

    r->totalBelanja = 0;
    r->next = NULL;

    if (headP == NULL)
        headP = r;
    else {
        j = headP;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Pembeli berhasil ditambahkan!\n";
}

// B. INSERT LAPTOP
void insertChild() {
    Laptop *r = new Laptop;

    cout << "\nID Laptop: ";
    cin >> r->id;

    Laptop *j = headC;
    while (j != NULL) {
        if (j->id == r->id) {
            cout << "ID Laptop sudah ada!\n";
            delete r;
            return;
        }
        j = j->next;
    }

    cout << "Merek: ";
    cin >> r->merek;

    cout << "Model: ";
    cin.ignore();
    getline(cin, r->model);

    cout << "Harga: ";
    cin >> r->harga;

    cout << "Stok: ";
    cin >> r->stok;

    if (r->harga <= 0 || r->stok < 0) {
        cout << "Harga atau stok tidak valid!\n";
        delete r;
        return;
    }

    r->next = NULL;

    if (headC == NULL)
        headC = r;
    else {
        j = headC;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Laptop berhasil ditambahkan!\n";
}

// C. INSERT TRANSAKSI
void insertRelation() {
    Relasi *r = new Relasi;
    string idP, idL;

    cout << "\nID Transaksi: ";
    cin >> r->idTransaksi;

    Relasi *j = headR;
    while (j != NULL) {
        if (j->idTransaksi == r->idTransaksi) {
            cout << "ID Transaksi sudah ada!\n";
            delete r;
            return;
        }
        j = j->next;
    }

    cout << "Tanggal: ";
    cin >> r->tanggal;

    cout << "ID Pembeli: ";
    cin >> idP;

    Pembeli *p = headP;
    while (p != NULL && p->id != idP)
        p = p->next;

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        delete r;
        return;
    }

    cout << "ID Laptop: ";
    cin >> idL;

    Laptop *l = headC;
    while (l != NULL && l->id != idL)
        l = l->next;

    if (l == NULL) {
        cout << "Laptop tidak ditemukan!\n";
        delete r;
        return;
    }

    cout << "Jumlah: ";
    cin >> r->jumlah;

    if (r->jumlah <= 0 || r->jumlah > l->stok) {
        cout << "Jumlah tidak valid atau stok tidak cukup!\n";
        delete r;
        return;
    }

    r->pembeli = p;
    r->laptop = l;
    r->totalHarga = r->jumlah * l->harga;
    r->next = NULL;

    l->stok -= r->jumlah;
    p->totalBelanja += r->totalHarga;

    if (headR == NULL)
        headR = r;
    else {
        j = headR;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Transaksi berhasil ditambahkan!\n";
    cout << "Total Harga: " << r->totalHarga << endl;
}

// D. DELETE PEMBELI
void deleteParent() {
    string id;
    cout << "\nID Pembeli: ";
    cin >> id;

    Pembeli *p = headP;
    Pembeli *prev = NULL;

    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    Relasi *prevR = NULL;

    while (r != NULL) {
        if (r->pembeli == p) {
            Relasi *hapus = r;
            r = r->next;

            hapus->laptop->stok += hapus->jumlah;

            if (prevR == NULL)
                headR = r;
            else
                prevR->next = r;

            delete hapus;
        } else {
            prevR = r;
            r = r->next;
        }
    }

    if (prev == NULL)
        headP = p->next;
    else
        prev->next = p->next;

    delete p;
    cout << "Pembeli dan transaksinya berhasil dihapus!\n";
}

// E. DELETE LAPTOP
void deleteChild() {
    string id;
    cout << "\nID Laptop: ";
    cin >> id;

    Laptop *l = headC;
    Laptop *prev = NULL;

    while (l != NULL && l->id != id) {
        prev = l;
        l = l->next;
    }

    if (l == NULL) {
        cout << "Laptop tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    Relasi *prevR = NULL;

    while (r != NULL) {
        if (r->laptop == l) {
            Relasi *hapus = r;
            r = r->next;

            hapus->pembeli->totalBelanja -= hapus->totalHarga;

            if (prevR == NULL)
                headR = r;
            else
                prevR->next = r;

            delete hapus;
        } else {
            prevR = r;
            r = r->next;
        }
    }

    if (prev == NULL)
        headC = l->next;
    else
        prev->next = l->next;

    delete l;
    cout << "Laptop dan transaksinya berhasil dihapus!\n";
}

// F. DELETE TRANSAKSI
void deleteRelation() {
    string id;
    cout << "\nID Transaksi: ";
    cin >> id;

    Relasi *r = headR;
    Relasi *prev = NULL;

    while (r != NULL && r->idTransaksi != id) {
        prev = r;
        r = r->next;
    }

    if (r == NULL) {
        cout << "Transaksi tidak ditemukan!\n";
        return;
    }

    r->pembeli->totalBelanja -= r->totalHarga;
    r->laptop->stok += r->jumlah;

    if (prev == NULL)
        headR = r->next;
    else
        prev->next = r->next;

    delete r;
    cout << "Transaksi berhasil dihapus!\n";
}

// G. FIND PEMBELI
void findParent() {
    string id;
    cout << "\nID Pembeli: ";
    cin >> id;

    Pembeli *r = headP;

    while (r != NULL) {
        if (r->id == id) {
            cout << "\nID: " << r->id;
            cout << "\nNama: " << r->nama;
            cout << "\nTelepon: " << r->telepon;
            cout << "\nTotal Belanja: " << r->totalBelanja << endl;
            return;
        }
        r = r->next;
    }

    cout << "Pembeli tidak ditemukan!\n";
}

// H. FIND LAPTOP
void findChild() {
    string id;
    cout << "\nID Laptop: ";
    cin >> id;

    Laptop *r = headC;

    while (r != NULL) {
        if (r->id == id) {
            cout << "\nID: " << r->id;
            cout << "\nMerek: " << r->merek;
            cout << "\nModel: " << r->model;
            cout << "\nHarga: " << r->harga;
            cout << "\nStok: " << r->stok << endl;
            return;
        }
        r = r->next;
    }

    cout << "Laptop tidak ditemukan!\n";
}

// I. FIND RELASI
void findRelation() {
    string idP, idL;

    cout << "\nID Pembeli: ";
    cin >> idP;
    cout << "ID Laptop: ";
    cin >> idL;

    Pembeli *p = headP;
    Laptop *l = headC;

    while (p != NULL && p->id != idP)
        p = p->next;

    while (l != NULL && l->id != idL)
        l = l->next;

    if (p == NULL || l == NULL) {
        cout << "Pembeli atau laptop tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    bool ketemu = false;

    while (r != NULL) {
        if (r->pembeli == p && r->laptop == l) {
            cout << "\nID Transaksi: " << r->idTransaksi;
            cout << "\nTanggal: " << r->tanggal;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: " << r->totalHarga << endl;
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Relasi tidak ditemukan!\n";
}

// J. SHOW SEMUA PEMBELI
void showAllParent() {
    Pembeli *r = headP;

    if (r == NULL) {
        cout << "Data pembeli kosong!\n";
        return;
    }

    while (r != NULL) {
        cout << "\nID: " << r->id;
        cout << "\nNama: " << r->nama;
        cout << "\nTelepon: " << r->telepon;
        cout << "\nTotal Belanja: " << r->totalBelanja << endl;
        r = r->next;
    }
}

// K. SHOW SEMUA LAPTOP
void showAllChild() {
    Laptop *r = headC;

    if (r == NULL) {
        cout << "Data laptop kosong!\n";
        return;
    }

    while (r != NULL) {
        cout << "\nID: " << r->id;
        cout << "\nMerek: " << r->merek;
        cout << "\nModel: " << r->model;
        cout << "\nHarga: " << r->harga;
        cout << "\nStok: " << r->stok << endl;
        r = r->next;
    }
}

// L. SHOW LAPTOP DARI PEMBELI
void showChildParent() {
    string id;
    cout << "\nID Pembeli: ";
    cin >> id;

    Pembeli *p = headP;

    while (p != NULL && p->id != id)
        p = p->next;

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    bool ketemu = false;

    cout << "\nLaptop yang dibeli " << p->nama << ":\n";

    while (r != NULL) {
        if (r->pembeli == p) {
            cout << "\nID Laptop: " << r->laptop->id;
            cout << "\nModel: " << r->laptop->model;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: " << r->totalHarga << endl;
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Belum ada transaksi!\n";
}

// M. SHOW PEMBELI DARI LAPTOP
void showParentChild() {
    string id;
    cout << "\nID Laptop: ";
    cin >> id;

    Laptop *l = headC;

    while (l != NULL && l->id != id)
        l = l->next;

    if (l == NULL) {
        cout << "Laptop tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    bool ketemu = false;

    cout << "\nPembeli laptop " << l->model << ":\n";

    while (r != NULL) {
        if (r->laptop == l) {
            cout << "\nID Pembeli: " << r->pembeli->id;
            cout << "\nNama: " << r->pembeli->nama;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: " << r->totalHarga << endl;
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Belum ada pembeli!\n";
}

// N. SHOW PEMBELI BESERTA RELASINYA
void showAllParentRelation() {
    Pembeli *p = headP;

    if (p == NULL) {
        cout << "Data pembeli kosong!\n";
        return;
    }

    while (p != NULL) {
        cout << "\n========================";
        cout << "\nID Pembeli: " << p->id;
        cout << "\nNama: " << p->nama;
        cout << "\nTelepon: " << p->telepon;
        cout << "\nTotal Belanja: " << p->totalBelanja << endl;

        Relasi *r = headR;
        bool ketemu = false;

        while (r != NULL) {
            if (r->pembeli == p) {
                cout << "\nID Transaksi: " << r->idTransaksi;
                cout << "\nTanggal: " << r->tanggal;
                cout << "\nLaptop: " << r->laptop->model;
                cout << "\nJumlah: " << r->jumlah;
                cout << "\nTotal Harga: " << r->totalHarga << endl;
                ketemu = true;
            }
            r = r->next;
        }

        if (!ketemu)
            cout << "Belum ada transaksi.\n";

        p = p->next;
    }
}

// O. SHOW LAPTOP BESERTA RELASINYA
void showAllChildRelation() {
    Laptop *l = headC;

    if (l == NULL) {
        cout << "Data laptop kosong!\n";
        return;
    }

    while (l != NULL) {
        cout << "\n========================";
        cout << "\nID Laptop: " << l->id;
        cout << "\nMerek: " << l->merek;
        cout << "\nModel: " << l->model;
        cout << "\nHarga: " << l->harga;
        cout << "\nStok: " << l->stok << endl;

        Relasi *r = headR;
        bool ketemu = false;

        while (r != NULL) {
            if (r->laptop == l) {
                cout << "\nID Transaksi: " << r->idTransaksi;
                cout << "\nTanggal: " << r->tanggal;
                cout << "\nPembeli: " << r->pembeli->nama;
                cout << "\nJumlah: " << r->jumlah;
                cout << "\nTotal Harga: " << r->totalHarga << endl;
                ketemu = true;
            }
            r = r->next;
        }

        if (!ketemu)
            cout << "Belum pernah dibeli.\n";

        l = l->next;
    }
}

// P. COUNT JUMLAH CHILD DARI PEMBELI
void countChildParent() {
    string id;
    cout << "\nID Pembeli: ";
    cin >> id;

    Pembeli *p = headP;

    while (p != NULL && p->id != id)
        p = p->next;

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;
    int jumlah = 0;

    while (r != NULL) {
        if (r->pembeli == p)
            jumlah++;

        r = r->next;
    }

    cout << "Nama Pembeli: " << p->nama << endl;
    cout << "Jumlah Child yang Dibeli: " << jumlah << endl;
}
