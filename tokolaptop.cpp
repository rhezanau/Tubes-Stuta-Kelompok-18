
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

    if (headP == NULL) {
        headP = r;
    } else {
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

    if (headC == NULL) {
        headC = r;
    } else {
        j = headC;
        while (j->next != NULL)
            j = j->next;
        j->next = r;
    }

    cout << "Laptop berhasil ditambahkan!\n";
}

// C. INSERT TRANSAKSI BANYAK LAPTOP
void insertRelation() {
    string idT, idP, idL;
    char lanjut;
    int totalTransaksi = 0;

    cout << "\n===== TAMBAHKAN TRANSAKSI =====\n";

    cout << "ID Transaksi: ";
    cin >> idT;

    Relasi *j = headR;
    while (j != NULL) {
        if (j->idTransaksi == idT) {
            cout << "ID Transaksi sudah digunakan!\n";
            return;
        }
        j = j->next;
    }

    cout << "Tanggal Transaksi: ";
    cin >> idL;
    string tanggal = idL;

    cout << "ID Pembeli: ";
    cin >> idP;

    Pembeli *p = headP;
    while (p != NULL && p->id != idP)
        p = p->next;

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    do {
        cout << "\nID Laptop: ";
        cin >> idL;

        Laptop *l = headC;
        while (l != NULL && l->id != idL)
            l = l->next;

        if (l == NULL) {
            cout << "Laptop tidak ditemukan!\n";
            cout << "Tambah laptop lain? (y/n): ";
            cin >> lanjut;
            continue;
        }

        cout << "Model: " << l->model << endl;
        cout << "Harga: " << l->harga << endl;
        cout << "Stok: " << l->stok << endl;

        int jumlah;

        cout << "Jumlah beli: ";
        cin >> jumlah;

        if (jumlah <= 0 || jumlah > l->stok) {
            cout << "Jumlah tidak valid atau stok tidak cukup!\n";
        } else {
            Relasi *r = new Relasi;

            r->idTransaksi = idT;
            r->tanggal = tanggal;
            r->jumlah = jumlah;
            r->totalHarga = jumlah * l->harga;
            r->pembeli = p;
            r->laptop = l;
            r->next = NULL;

            if (headR == NULL) {
                headR = r;
            } else {
                Relasi *k = headR;
                while (k->next != NULL)
                    k = k->next;
                k->next = r;
            }

            l->stok -= jumlah;
            p->totalBelanja += r->totalHarga;
            totalTransaksi += r->totalHarga;

            cout << "Laptop berhasil ditambahkan!\n";
        }

        cout << "\nTambah laptop lain? (y/n): ";
        cin >> lanjut;

    } while (lanjut == 'y' || lanjut == 'Y');

    cout << "\n===== TRANSAKSI BERHASIL =====\n";
    cout << "ID Transaksi: " << idT << endl;
    cout << "Nama Pembeli: " << p->nama << endl;
    cout << "Total Transaksi: Rp" << totalTransaksi << endl;
}

// D. DELETE PEMBELI
void deleteParent() {
    string id;

    cout << "\nID Pembeli: ";
    cin >> id;

    Pembeli *r = headP;
    Pembeli *prev = NULL;

    while (r != NULL && r->id != id) {
        prev = r;
        r = r->next;
    }

    if (r == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    Relasi *j = headR;
    Relasi *prevR = NULL;

    while (j != NULL) {
        if (j->pembeli == r) {
            Relasi *hapus = j;
            j = j->next;

            if (prevR == NULL)
                headR = j;
            else
                prevR->next = j;

            hapus->laptop->stok += hapus->jumlah;
            delete hapus;
        } else {
            prevR = j;
            j = j->next;
        }
    }

    if (prev == NULL)
        headP = r->next;
    else
        prev->next = r->next;

    delete r;

    cout << "Pembeli dan seluruh relasinya berhasil dihapus!\n";
}

// E. DELETE LAPTOP
void deleteChild() {
    string id;

    cout << "\nID Laptop: ";
    cin >> id;

    Laptop *r = headC;
    Laptop *prev = NULL;

    while (r != NULL && r->id != id) {
        prev = r;
        r = r->next;
    }

    if (r == NULL) {
        cout << "Laptop tidak ditemukan!\n";
        return;
    }

    Relasi *j = headR;
    Relasi *prevR = NULL;

    while (j != NULL) {
        if (j->laptop == r) {
            Relasi *hapus = j;
            j = j->next;

            if (prevR == NULL)
                headR = j;
            else
                prevR->next = j;

            hapus->pembeli->totalBelanja -= hapus->totalHarga;
            delete hapus;
        } else {
            prevR = j;
            j = j->next;
        }
    }

    if (prev == NULL)
        headC = r->next;
    else
        prev->next = r->next;

    delete r;

    cout << "Laptop dan seluruh relasinya berhasil dihapus!\n";
}

// F. DELETE TRANSAKSI
void deleteRelation() {
    string id;

    cout << "\nID Transaksi: ";
    cin >> id;

    Relasi *r = headR;
    Relasi *prev = NULL;
    bool ketemu = false;

    while (r != NULL) {
        if (r->idTransaksi == id) {
            Relasi *hapus = r;
            r = r->next;

            if (prev == NULL)
                headR = r;
            else
                prev->next = r;

            hapus->pembeli->totalBelanja -= hapus->totalHarga;
            hapus->laptop->stok += hapus->jumlah;

            delete hapus;
            ketemu = true;
        } else {
            prev = r;
            r = r->next;
        }
    }

    if (ketemu)
        cout << "Semua laptop dalam transaksi berhasil dihapus!\n";
    else
        cout << "Transaksi tidak ditemukan!\n";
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
            cout << "\nTotal Belanja: Rp" << r->totalBelanja << endl;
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
            cout << "\nHarga: Rp" << r->harga;
            cout << "\nStok: " << r->stok << endl;
            return;
        }
        r = r->next;
    }

    cout << "Laptop tidak ditemukan!\n";
}

// I. FIND TRANSAKSI
void findRelation() {
    string id;
    bool ketemu = false;

    cout << "\nMasukkan ID Transaksi: ";
    cin >> id;

    Relasi *r = headR;

    cout << "\n===== DATA TRANSAKSI =====\n";

    while (r != NULL) {
        if (r->idTransaksi == id) {
            if (!ketemu) {
                cout << "ID Transaksi: " << r->idTransaksi << endl;
                cout << "Tanggal: " << r->tanggal << endl;
                cout << "Nama Pembeli: " << r->pembeli->nama << endl;
                cout << "\nDaftar Laptop:\n";
            }

            cout << "-------------------------\n";
            cout << "ID Laptop: " << r->laptop->id << endl;
            cout << "Merek: " << r->laptop->merek << endl;
            cout << "Model: " << r->laptop->model << endl;
            cout << "Jumlah: " << r->jumlah << endl;
            cout << "Harga: Rp" << r->laptop->harga << endl;
            cout << "Total Harga: Rp" << r->totalHarga << endl;

            ketemu = true;
        }

        r = r->next;
    }

    if (!ketemu)
        cout << "Transaksi tidak ditemukan!\n";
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
        cout << "\nTotal Belanja: Rp" << r->totalBelanja << endl;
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
        cout << "\nHarga: Rp" << r->harga;
        cout << "\nStok: " << r->stok << endl;
        r = r->next;
    }
}

// L. SHOW LAPTOP DARI PEMBELI
void showChildParent() {
    string id;
    bool ketemu = false;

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

    cout << "\nLaptop yang dibeli " << p->nama << ":\n";

    while (r != NULL) {
        if (r->pembeli == p) {
            cout << "\nID Transaksi: " << r->idTransaksi;
            cout << "\nID Laptop: " << r->laptop->id;
            cout << "\nModel: " << r->laptop->model;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: Rp" << r->totalHarga << endl;
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Belum ada transaksi!\n";
}

// M. SHOW SETIAP PEMBELI BESERTA LAPTOPNYA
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
        cout << "\nTotal Belanja: Rp" << p->totalBelanja << endl;

        Relasi *r = headR;
        bool ketemu = false;

        while (r != NULL) {
            if (r->pembeli == p) {
                cout << "\nID Transaksi: " << r->idTransaksi;
                cout << "\nTanggal: " << r->tanggal;
                cout << "\nLaptop: " << r->laptop->model;
                cout << "\nJumlah: " << r->jumlah;
                cout << "\nTotal Harga: Rp" << r->totalHarga << endl;
                ketemu = true;
            }
            r = r->next;
        }

        if (!ketemu)
            cout << "Belum memiliki transaksi.\n";

        p = p->next;
    }
}

// N. SHOW SETIAP LAPTOP BESERTA PEMBELINYA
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
        cout << "\nHarga: Rp" << l->harga;
        cout << "\nStok: " << l->stok << endl;

        Relasi *r = headR;
        bool ketemu = false;

        while (r != NULL) {
            if (r->laptop == l) {
                cout << "\nID Transaksi: " << r->idTransaksi;
                cout << "\nTanggal: " << r->tanggal;
                cout << "\nPembeli: " << r->pembeli->nama;
                cout << "\nJumlah: " << r->jumlah;
                cout << "\nTotal Harga: Rp" << r->totalHarga << endl;
                ketemu = true;
            }
            r = r->next;
        }

        if (!ketemu)
            cout << "Belum pernah dibeli.\n";

        l = l->next;
    }
}

// O. SHOW PEMBELI DARI LAPTOP TERTENTU
void showParentChild() {
    string id;
    bool ketemu = false;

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

    cout << "\nPembeli laptop " << l->model << ":\n";

    while (r != NULL) {
        if (r->laptop == l) {
            cout << "\nID Transaksi: " << r->idTransaksi;
            cout << "\nID Pembeli: " << r->pembeli->id;
            cout << "\nNama: " << r->pembeli->nama;
            cout << "\nJumlah: " << r->jumlah;
            cout << "\nTotal Harga: Rp" << r->totalHarga << endl;
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu)
        cout << "Belum ada pembeli!\n";
}

// P. COUNT RELATION DARI PEMBELI
void countChildParent() {
    string id;
    int jumlah = 0;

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

    while (r != NULL) {
        if (r->pembeli == p)
            jumlah++;

        r = r->next;
    }

    cout << "Nama Pembeli: " << p->nama << endl;
    cout << "Jumlah Relasi: " << jumlah << endl;
}

// Q. COUNT RELATION DARI LAPTOP
void countRelationChild() {
    string id;
    int jumlah = 0;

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

    while (r != NULL) {
        if (r->laptop == l)
            jumlah++;

        r = r->next;
    }

    cout << "Model Laptop: " << l->model << endl;
    cout << "Jumlah Relasi: " << jumlah << endl;
}

// R. COUNT LAPTOP TANPA RELASI
void countChildTanpaRelasi() {
    Laptop *l = headC;
    int jumlah = 0;

    while (l != NULL) {
        Relasi *r = headR;
        bool ketemu = false;

        while (r != NULL) {
            if (r->laptop == l) {
                ketemu = true;
                break;
            }
            r = r->next;
        }

        if (!ketemu) {
            jumlah++;
            cout << "Laptop: " << l->id
                 << " - " << l->model << endl;
        }

        l = l->next;
    }

    cout << "\nJumlah laptop tanpa relasi: " << jumlah << endl;
}

// S. EDIT RELASI / MENGGANTI LAPTOP
void editRelation() {
    string idP, idT, idLama, idBaru;

    cout << "\nID Pembeli: ";
    cin >> idP;

    cout << "ID Transaksi: ";
    cin >> idT;

    cout << "ID Laptop Lama: ";
    cin >> idLama;

    cout << "ID Laptop Baru: ";
    cin >> idBaru;

    Pembeli *p = headP;

    while (p != NULL && p->id != idP)
        p = p->next;

    if (p == NULL) {
        cout << "Pembeli tidak ditemukan!\n";
        return;
    }

    Laptop *lama = headC;

    while (lama != NULL && lama->id != idLama)
        lama = lama->next;

    Laptop *baru = headC;

    while (baru != NULL && baru->id != idBaru)
        baru = baru->next;

    if (lama == NULL || baru == NULL) {
        cout << "Laptop tidak ditemukan!\n";
        return;
    }

    Relasi *r = headR;

    while (r != NULL) {
        if (r->idTransaksi == idT &&
            r->pembeli == p &&
            r->laptop == lama) {
            break;
        }
        r = r->next;
    }

    if (r == NULL) {
        cout << "Relasi transaksi tidak ditemukan!\n";
        return;
    }

    if (lama == baru) {
        cout << "Laptop baru sama dengan laptop lama!\n";
        return;
    }

    if (baru->stok < r->jumlah) {
        cout << "Stok laptop baru tidak mencukupi!\n";
        return;
    }

    lama->stok += r->jumlah;
    baru->stok -= r->jumlah;

    p->totalBelanja -= r->totalHarga;

    r->laptop = baru;
    r->totalHarga = r->jumlah * baru->harga;

    p->totalBelanja += r->totalHarga;

    cout << "\nRelasi berhasil diubah!\n";
    cout << "ID Transaksi: " << r->idTransaksi << endl;
    cout << "Laptop Baru: " << baru->model << endl;
    cout << "Jumlah: " << r->jumlah << endl;
    cout << "Total Harga Baru: Rp" << r->totalHarga << endl;
}
