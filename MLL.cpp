#include "MLL.h"
#include <iostream>
using namespace std;

/* ====================================
   CREATE LIST
==================================== */

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}


/* ====================================
   ALOKASI NODE
==================================== */

addressParent allocateParent(infotypeParent x) {
    addressParent P = new elmParent;
    P->info = x;
    P->next = NULL;
    return P;
}

addressChild allocateChild(infotypeChild x) {
    addressChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

addressRelasi allocateRelasi(addressParent P, addressChild C) {
    addressRelasi R = new elmRelasi;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}


/* ====================================
   a. INSERT PARENT
==================================== */

void insertElementParent(ListParent &LP, infotypeParent x) {
    addressParent P = allocateParent(x);

    if (LP.first == NULL)
        LP.first = P;
    else {
        addressParent Q = LP.first;
        while (Q->next != NULL)
            Q = Q->next;
        Q->next = P;
    }
}


/* ====================================
   b. INSERT CHILD
==================================== */

void insertElementChild(ListChild &LC, infotypeChild x) {
    addressChild C = allocateChild(x);

    if (LC.first == NULL)
        LC.first = C;
    else {
        addressChild Q = LC.first;
        while (Q->next != NULL)
            Q = Q->next;
        Q->next = C;
    }
}


/* ====================================
   FIND FUNCTIONS
==================================== */

addressParent findElementParent(ListParent LP, string kodeMK) {
    addressParent P = LP.first;
    while (P != NULL) {
        if (P->info.kodeMK == kodeMK)
            return P;
        P = P->next;
    }
    return NULL;
}

addressChild findElementChild(ListChild LC, string NIM) {
    addressChild C = LC.first;
    while (C != NULL) {
        if (C->info.NIM == NIM)
            return C;
        C = C->next;
    }
    return NULL;
}


/* ====================================
   c. INSERT RELASI
==================================== */

void insertElementRelasi(ListRelasi &LR, ListParent LP, ListChild LC,
                         string kodeMK, string NIM) {

    addressParent P = findElementParent(LP, kodeMK);
    addressChild  C = findElementChild(LC, NIM);

    if (P == NULL || C == NULL) return;

    addressRelasi R = allocateRelasi(P, C);

    if (LR.first == NULL)
        LR.first = R;
    else {
        addressRelasi Q = LR.first;
        while (Q->next != NULL)
            Q = Q->next;
        Q->next = R;
    }
}


/* ====================================
   f. DELETE RELATION
==================================== */

void deleteElementRelation(ListRelasi &LR, string kodeMK, string NIM) {
    addressRelasi R = LR.first;
    addressRelasi prev = NULL;

    while (R != NULL) {
        if (R->parent->info.kodeMK == kodeMK &&
            R->child->info.NIM == NIM) {

            if (prev == NULL)
                LR.first = R->next;
            else
                prev->next = R->next;

            delete R;
            return;
        }
        prev = R;
        R = R->next;
    }
}


/* ====================================
   d. DELETE PARENT
==================================== */

void deleteElementParent(ListParent &LP, ListRelasi &LR, string kodeMK) {
    addressParent P = LP.first;
    addressParent prev = NULL;

    while (P != NULL) {
        if (P->info.kodeMK == kodeMK) {

            // Hapus semua relasi yg menunjuk parent ini
            addressRelasi R = LR.first;
            addressRelasi prevR = NULL;

            while (R != NULL) {
                if (R->parent->info.kodeMK == kodeMK) {
                    if (prevR == NULL)
                        LR.first = R->next;
                    else
                        prevR->next = R->next;

                    delete R;
                    R = (prevR == NULL) ? LR.first : prevR->next;
                } else {
                    prevR = R;
                    R = R->next;
                }
            }

            // Hapus parent dari list
            if (prev == NULL)
                LP.first = P->next;
            else
                prev->next = P->next;

            delete P;
            return;
        }
        prev = P;
        P = P->next;
    }
}


/* ====================================
   e. DELETE CHILD
==================================== */

void deleteElementChild(ListChild &LC, ListRelasi &LR, string NIM) {
    addressChild C = LC.first;
    addressChild prev = NULL;

    while (C != NULL) {
        if (C->info.NIM == NIM) {

            // hapus seluruh relasi yg menunjuk child ini
            addressRelasi R = LR.first;
            addressRelasi prevR = NULL;

            while (R != NULL) {
                if (R->child->info.NIM == NIM) {
                    if (prevR == NULL)
                        LR.first = R->next;
                    else
                        prevR->next = R->next;

                    delete R;
                    R = (prevR == NULL) ? LR.first : prevR->next;
                } else {
                    prevR = R;
                    R = R->next;
                }
            }

            // remove child dari list
            if (prev == NULL)
                LC.first = C->next;
            else
                prev->next = C->next;

            delete C;
            return;
        }
        prev = C;
        C = C->next;
    }
}


/* ====================================
   i. IS RELATED?
==================================== */

bool isRelated(ListRelasi LR, string kodeMK, string NIM) {
    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent->info.kodeMK == kodeMK &&
            R->child->info.NIM == NIM)
            return true;
        R = R->next;
    }
    return false;
}


/* ====================================
   j. SHOW ALL PARENT
==================================== */

void showAllDataParent(ListParent LP) {
    cout << "\n==================== DATA MATA KULIAH ====================\n";

    addressParent P = LP.first;
    while (P != NULL) {
        cout << "+--------------------------------------------------------+\n";
        cout << "| Kode MK    : " << P->info.kodeMK << "\n";
        cout << "| Nama MK    : " << P->info.namaMK << "\n";
        cout << "| SKS        : " << P->info.SKS << "\n";
        cout << "| Kapasitas  : " << P->info.kapasitas << "\n";
        cout << "| Dosen      : " << P->info.dosen << "\n";
        P = P->next;
    }
    cout << "+--------------------------------------------------------+\n";
}



/* ====================================
   k. SHOW ALL CHILD
==================================== */

void showAllDataChild(ListChild LC) {
    cout << "\n==================== DATA MAHASISWA ====================\n";

    addressChild C = LC.first;
    while (C != NULL) {
        cout << "+--------------------------------------------------------+\n";
        cout << "| NIM        : " << C->info.NIM << "\n";
        cout << "| Nama       : " << C->info.nama << "\n";
        cout << "| Prodi      : " << C->info.prodi << "\n";
        cout << "| Angkatan   : " << C->info.angkatan << "\n";
        cout << "| Status     : " << C->info.status << "\n";
        C = C->next;
    }
    cout << "+--------------------------------------------------------+\n";
}



/* ====================================
   l. SHOW CHILD OF PARENT
==================================== */

void showChildOfParent(ListRelasi LR, string kodeMK) {
    cout << "\n=========== DAFTAR MAHASISWA UNTUK MK " << kodeMK << " ===========\n";

    addressRelasi R = LR.first;
    bool found = false;

    while (R != NULL) {
        if (R->parent->info.kodeMK == kodeMK) {
            cout << "| " << R->child->info.NIM
                 << " - " << R->child->info.nama << "\n";
            found = true;
        }
        R = R->next;
    }

    if (!found)
        cout << "(Tidak ada mahasiswa untuk MK ini)\n";

    cout << "=============================================================\n";
}



/* ====================================
   m. SHOW PARENT OF CHILD
==================================== */

void showParentOfChild(ListRelasi LR, string NIM) {
    cout << "\n=========== DAFTAR MK YANG DIAMBIL OLEH " << NIM << " ===========\n";

    addressRelasi R = LR.first;
    bool found = false;

    while (R != NULL) {
        if (R->child->info.NIM == NIM) {
            cout << "| " << R->parent->info.kodeMK
                 << " - " << R->parent->info.namaMK << "\n";
            found = true;
        }
        R = R->next;
    }

    if (!found)
        cout << "(Mahasiswa ini belum mengambil mata kuliah)\n";

    cout << "==============================================================\n";
}



/* ====================================
   n. SHOW PARENT WITH CHILDREN
==================================== */

void showParentWithChild(ListParent LP, ListRelasi LR) {
    cout << "\n=========== DATA MK BESERTA DAFTAR MAHASISWA ===========\n";

    addressParent P = LP.first;
    while (P != NULL) {

        cout << "\n[ " << P->info.kodeMK << " - " << P->info.namaMK << " ]\n";

        addressRelasi R = LR.first;
        bool found = false;

        while (R != NULL) {
            if (R->parent->info.kodeMK == P->info.kodeMK) {
                cout << "   -> " << R->child->info.NIM
                     << " - " << R->child->info.nama << "\n";
                found = true;
            }
            R = R->next;
        }

        if (!found)
            cout << "   (Tidak memiliki mahasiswa)\n";

        cout << "----------------------------------------------------------\n";
        P = P->next;
    }

    cout << "===========================================================\n";
}



/* ====================================
   o. SHOW CHILD WITH PARENTS
==================================== */

void showChildWithParent(ListChild LC, ListRelasi LR) {
    cout << "\n=========== DATA MAHASISWA BESERTA MK ===========\n";

    addressChild C = LC.first;
    while (C != NULL) {

        cout << "\n[ " << C->info.NIM << " - " << C->info.nama << " ]\n";

        addressRelasi R = LR.first;
        bool found = false;

        while (R != NULL) {
            if (R->child->info.NIM == C->info.NIM) {
                cout << "   -> " << R->parent->info.kodeMK
                     << " - " << R->parent->info.namaMK << "\n";
                found = true;
            }
            R = R->next;
        }

        if (!found)
            cout << "   (Tidak mengambil mata kuliah)\n";

        cout << "--------------------------------------------------\n";
        C = C->next;
    }

    cout << "=====================================================\n";
}



/* ====================================
   p. COUNT CHILD OF PARENT
==================================== */

int countChildOfParent(ListRelasi LR, string kodeMK) {
    int count = 0;
    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent->info.kodeMK == kodeMK)
            count++;
        R = R->next;
    }
    return count;
}


/* ====================================
   q. COUNT PARENT OF CHILD
==================================== */

int countParentOfChild(ListRelasi LR, string NIM) {
    int count = 0;
    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->child->info.NIM == NIM)
            count++;
        R = R->next;
    }
    return count;
}


/* ====================================
   r. LIST CHILD WITHOUT PARENT
==================================== */

bool isChildConnected(ListRelasi LR, string NIM) {
    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->child->info.NIM == NIM)
            return true;
        R = R->next;
    }
    return false;
}

void listChildTanpaParent(ListChild LC, ListRelasi LR) {
    cout << "\n=========== DAFTAR MAHASISWA TANPA MATA KULIAH ===========\n";

    addressChild C = LC.first;
    int total = 0;

    while (C != NULL) {

        if (!isChildConnected(LR, C->info.NIM)) {

            cout << "\n[ " << C->info.NIM << " - " << C->info.nama << " ]\n";
            cout << "   Prodi     : " << C->info.prodi << "\n";
            cout << "   Angkatan  : " << C->info.angkatan << "\n";
            cout << "   Status    : " << C->info.status << "\n";
            cout << "----------------------------------------------------------\n";

            total++;
        }

        C = C->next;
    }

    if (total == 0) {
        cout << "\n(Tidak ada mahasiswa tanpa mata kuliah)\n";
    }

    cout << "\nTotal mahasiswa tanpa parent : " << total << "\n";
    cout << "===========================================================\n";
}



/* ====================================
   s. LIST PARENT WITHOUT CHILD
==================================== */

bool isParentConnected(ListRelasi LR, string kodeMK) {
    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent->info.kodeMK == kodeMK)
            return true;
        R = R->next;
    }
    return false;
}

void listParentTanpaChild(ListParent LP, ListRelasi LR) {
    cout << "\n=========== DAFTAR MATA KULIAH TANPA MAHASISWA ===========\n";

    addressParent P = LP.first;
    int total = 0;

    while (P != NULL) {

        if (!isParentConnected(LR, P->info.kodeMK)) {

            cout << "\n[ " << P->info.kodeMK << " - " << P->info.namaMK << " ]\n";
            cout << "   SKS        : " << P->info.SKS << "\n";
            cout << "   Kapasitas  : " << P->info.kapasitas << "\n";
            cout << "   Dosen      : " << P->info.dosen << "\n";
            cout << "----------------------------------------------------------\n";

            total++;
        }

        P = P->next;
    }

    if (total == 0) {
        cout << "\n(Semua mata kuliah memiliki mahasiswa)\n";
    }

    cout << "\nTotal parent tanpa child : " << total << "\n";
    cout << "===========================================================\n";
}



/* ====================================
   t. EDIT RELATION
==================================== */

void editRelasi(ListRelasi &LR,
                string oldKodeMK, string oldNIM,
                string newKodeMK, string newNIM) {

    addressRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent->info.kodeMK == oldKodeMK &&
            R->child->info.NIM == oldNIM) {

            R->parent->info.kodeMK = newKodeMK;
            R->child->info.NIM = newNIM;
            return;
        }
        R = R->next;
    }
}
