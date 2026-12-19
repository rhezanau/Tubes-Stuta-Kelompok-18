
#ifndef TOKOLAPTOP_H
#define TOKOLAPTOP_H

#include <iostream>
#include <string>
using namespace std;

struct Pembeli {
    string id, nama, telepon;
    int totalBelanja;
    Pembeli *next;
};

struct Laptop {
    string id, merek, model;
    int harga, stok;
    Laptop *next;
};

struct Relasi {
    string idTransaksi, tanggal;
    int jumlah, totalHarga;
    Pembeli *pembeli;
    Laptop *laptop;
    Relasi *next;
};

extern Pembeli *headP;
extern Laptop *headC;
extern Relasi *headR;

// A-C
void insertParent();
void insertChild();
void insertRelation();

// D-F
void deleteParent();
void deleteChild();
void deleteRelation();

// G-I
void findParent();
void findChild();
void findRelation();

// J-O
void showAllParent();
void showAllChild();
void showChildParent();
void showParentChild();
void showAllChildRelation();
void showAllParentRelation();

// P-S
void countChildParent();
void countRelationChild();
void countChildTanpaRelasi();
void countParentTanpaRelasi();

// T
void editRelation();

#endif
