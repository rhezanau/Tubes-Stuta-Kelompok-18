
#include "tokolaptop.h"

Pembeli *headP = NULL;
Laptop *headC = NULL;
Relasi *headR = NULL;

// A. TAMBAH PEMBELI
void insertParent() {
    Pembeli *r = new Pembeli;

    cout << "\nID Pembeli: ";
    cin >> r->id;
    cout << "Nama: ";
    cin.ignore();
    getline(cin, r->nama);
    cout << "Telepon: ";
    cin >> r->telepon;

    r->totalBelanja = 0;
    r->next = NULL;

    if (headP == NULL)
        headP = r;
    else {
        Pembeli *j = headP;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Pembeli berhasil ditambahkan!\n";
}

// B. TAMBAH LAPTOP
void insertChild() {
    Laptop *r = new Laptop;

    cout << "\nID Laptop: ";
    cin >> r->id;
    cout << "Merek: ";
    cin >> r->merek;
    cout << "Model: ";
    cin.ignore();
    getline(cin, r->model);
    cout << "Harga: ";
    cin >> r->harga;
    cout << "Stok: ";
    cin >> r->stok;

    r->next = NULL;

    if (headC == NULL)
        headC = r;
    else {
        Laptop *j = headC;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Laptop berhasil ditambahkan!\n";
}

// C. TAMBAH TRANSAKSI
void insertRelation() {
    string idP, idL;

    Relasi *r = new Relasi;

    cout << "\nID Transaksi: ";
    cin >> r->idTransaksi;

    Relasi *cek = headR;
    while (cek != NULL) {
        if (cek->idTransaksi == r->idTransaksi) {
            cout << "ID transaksi sudah digunakan!\n";
            delete r;
            return;
        }
        cek = cek->next;
    }

    cout << "Tanggal: ";
    cin >> r->tanggal;
    cout << "ID Pembeli: ";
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
        delete r;
        return;
    }

    cout << "Jumlah: ";
    cin >> r->jumlah;

    if (r->jumlah <= 0 || r->jumlah > l->stok) {
        cout << "Jumlah atau stok tidak valid!\n";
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
        Relasi *j = headR;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Transaksi berhasil ditambahkan!\n";
}

// D. HAPUS PEMBELI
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
    cout << "Pembeli berhasil dihapus!\n";
}

// E. HAPUS LAPTOP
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
    cout << "Laptop berhasil dihapus!\n";
}

// F. HAPUS TRANSAKSI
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

// G. CARI PEMBELI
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

// H. CARI LAPTOP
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

// I. CARI RELASI PEMBELI DAN LAPTOP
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
            cout << "\nTransaksi ditemukan!";
            cout << "\nID Transaksi: " << r->idTransaksi;
            cout << "\nTanggal: " << r->tanggal;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: " << r->totalHarga << endl;

            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Tidak ada relasi antara pembeli dan laptop!\n";
}
