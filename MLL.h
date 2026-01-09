#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
using namespace std;

/* =========================
        DATA PARENT
   ========================= */

struct mk {
    string kodeMK;
    string namaMK;
    int SKS;
    int kapasitas;
    string dosen;
};
typedef mk infotypeParent;

typedef struct elmParent *addressParent;

struct elmParent {
    infotypeParent info;
    addressParent next;
};

struct ListParent {
    addressParent first;
};


/* =========================
        DATA CHILD
   ========================= */

struct mhs {
    string NIM;
    string nama;
    string prodi;
    int angkatan;
    string status;
};
typedef mhs infotypeChild;

typedef struct elmChild *addressChild;

struct elmChild {
    infotypeChild info;
    addressChild next;
};

struct ListChild {
    addressChild first;
};


/* =========================
        DATA RELASI
   ========================= */

typedef struct elmRelasi *addressRelasi;

struct elmRelasi {
    addressParent parent;
    addressChild child;
    addressRelasi next;
};

struct ListRelasi {
    addressRelasi first;
};

// INIT LIST
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
void createListRelasi(ListRelasi &LR);

// ALLOC
addressParent allocateParent(infotypeParent x);
addressChild allocateChild(infotypeChild x);
addressRelasi allocateRelasi(addressParent P, addressChild C);

// a
void insertElementParent(ListParent &LP, infotypeParent x);

// b
void insertElementChild(ListChild &LC, infotypeChild x);

// c
void insertElementRelasi(ListRelasi &LR, ListParent LP, ListChild LC,
                         string kodeMK, string NIM);

// d
void deleteElementParent(ListParent &LP, ListRelasi &LR, string kodeMK);

// e
void deleteElementChild(ListChild &LC, ListRelasi &LR, string NIM);

// f
void deleteElementRelation(ListRelasi &LR, string kodeMK, string NIM);

// g
addressParent findElementParent(ListParent LP, string kodeMK);

// h
addressChild findElementChild(ListChild LC, string NIM);

// i
bool isRelated(ListRelasi LR, string kodeMK, string NIM);

// j
void showAllDataParent(ListParent LP);

// k
void showAllDataChild(ListChild LC);

// l
void showChildOfParent(ListRelasi LR, string kodeMK);

// m
void showParentOfChild(ListRelasi LR, string NIM);

// n
void showParentWithChild(ListParent LP, ListRelasi LR);

// o
void showChildWithParent(ListChild LC, ListRelasi LR);

// p
int countChildOfParent(ListRelasi LR, string kodeMK);

// q
int countParentOfChild(ListRelasi LR, string NIM);

// r
void listChildTanpaParent(ListChild LC, ListRelasi LR);

// s
void listParentTanpaChild(ListParent LP, ListRelasi LR);

// t
void editRelasi(ListRelasi &LR,
                string oldKodeMK, string oldNIM,
                string newKodeMK, string newNIM);

#endif // MLL_H_INCLUDED
