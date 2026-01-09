#include <iostream>
#include "MLL.h"
using namespace std;

void menu() {
    cout << "\n=========== MENU MULTILIST MK MAHASISWA ===========\n";
    cout << "1.  Tambah Parent (MK)\n";
    cout << "2.  Tambah Child (Mahasiswa)\n";
    cout << "3.  Tambah Relasi MK-Mhs\n";
    cout << "4.  Hapus Parent (MK)\n";
    cout << "5.  Hapus Child (Mahasiswa)\n";
    cout << "6.  Hapus Relasi\n";
    cout << "7.  Cari Parent\n";
    cout << "8.  Cari Child\n";
    cout << "9.  Cek Relasi\n";
    cout << "10. Tampilkan Semua Parent\n";
    cout << "11. Tampilkan Semua Child\n";
    cout << "12. Tampilkan Child dari MK tertentu\n";
    cout << "13. Tampilkan Parent dari Mahasiswa tertentu\n";
    cout << "14. Tampilkan Semua Parent beserta Child-nya\n";
    cout << "15. Tampilkan Semua Child beserta Parent-nya\n";
    cout << "16. Hitung jumlah Child dari suatu Parent\n";
    cout << "17. Hitung jumlah Parent dari suatu Child\n";
    cout << "18. List Child tanpa Parent\n";
    cout << "19. List Parent tanpa Child\n";
    cout << "20. Edit Relasi\n";
    cout << "0.  Keluar\n";
    cout << "=====================================================\n";
    cout << "Pilih menu: ";
}

int main() {

    ListParent LP;
    ListChild LC;
    ListRelasi LR;

    createListParent(LP);
    createListChild(LC);
    createListRelasi(LR);

    int pilih;

    while (true) {

        menu();
        cin >> pilih;

        if (pilih == -999) {
            cout << "Loop dihentikan. Program selesai.\n";
            break;
        }

        switch (pilih) {

        case 1: {
            infotypeParent x;
            cout << "Kode MK   : "; cin >> x.kodeMK;
            cout << "Nama MK   : "; cin.ignore(); getline(cin, x.namaMK);
            cout << "SKS       : "; cin >> x.SKS;
            cout << "Kapasitas : "; cin >> x.kapasitas;
            cout << "Dosen     : "; cin.ignore(); getline(cin, x.dosen);
            insertElementParent(LP, x);
            break;
        }

        case 2: {
            infotypeChild x;
            cout << "NIM     : "; cin >> x.NIM;
            cout << "Nama    : "; cin.ignore(); getline(cin, x.nama);
            cout << "Prodi   : "; getline(cin, x.prodi);
            cout << "Angkatan: "; cin >> x.angkatan;
            cout << "Status  : "; cin.ignore(); getline(cin, x.status);
            insertElementChild(LC, x);
            break;
        }

        case 3: {
            string kodeMK, NIM;
            cout << "Kode MK : "; cin >> kodeMK;
            cout << "NIM     : "; cin >> NIM;
            insertElementRelasi(LR, LP, LC, kodeMK, NIM);
            break;
        }

        case 4: {
            string kodeMK;
            cout << "Kode MK yang ingin dihapus: ";
            cin >> kodeMK;
            deleteElementParent(LP, LR, kodeMK);
            break;
        }

        case 5: {
            string NIM;
            cout << "NIM yang ingin dihapus: ";
            cin >> NIM;
            deleteElementChild(LC, LR, NIM);
            break;
        }

        case 6: {
            string kodeMK, NIM;
            cout << "Kode MK: "; cin >> kodeMK;
            cout << "NIM    : "; cin >> NIM;
            deleteElementRelation(LR, kodeMK, NIM);
            break;
        }

        case 7: {
            string kodeMK;
            cout << "Cari Kode MK: "; cin >> kodeMK;
            addressParent P = findElementParent(LP, kodeMK);
            if (P) cout << "Ditemukan: " << P->info.namaMK << endl;
            else cout << "Parent tidak ditemukan.\n";
            break;
        }

        case 8: {
            string NIM;
            cout << "Cari NIM: "; cin >> NIM;
            addressChild C = findElementChild(LC, NIM);
            if (C) cout << "Ditemukan: " << C->info.nama << endl;
            else cout << "Mahasiswa tidak ditemukan.\n";
            break;
        }

        case 9: {
            string kodeMK, NIM;
            cout << "Kode MK: "; cin >> kodeMK;
            cout << "NIM    : "; cin >> NIM;
            cout << (isRelated(LR, kodeMK, NIM) ?
                      "TERHUBUNG\n" : "TIDAK TERHUBUNG\n");
            break;
        }

        case 10:
            showAllDataParent(LP);
            break;

        case 11:
            showAllDataChild(LC);
            break;

        case 12: {
            string kodeMK;
            cout << "Kode MK: "; cin >> kodeMK;
            showChildOfParent(LR, kodeMK);
            break;
        }

        case 13: {
            string NIM;
            cout << "NIM: "; cin >> NIM;
            showParentOfChild(LR, NIM);
            break;
        }

        case 14:
            showParentWithChild(LP, LR);
            break;

        case 15:
            showChildWithParent(LC, LR);
            break;

        case 16: {
            string kodeMK;
            cout << "Kode MK: "; cin >> kodeMK;
            cout << "Jumlah Child: "
                 << countChildOfParent(LR, kodeMK) << endl;
            break;
        }

        case 17: {
            string NIM;
            cout << "NIM: "; cin >> NIM;
            cout << "Jumlah Parent: "
                 << countParentOfChild(LR, NIM) << endl;
            break;
        }

        case 18:
            listChildTanpaParent(LC, LR);
            break;

        case 19:
            listParentTanpaChild(LP, LR);
            break;

        case 20: {
            string oldMK, oldNIM, newMK, newNIM;
            cout << "Kode MK Lama : "; cin >> oldMK;
            cout << "NIM Lama     : "; cin >> oldNIM;
            cout << "Kode MK Baru : "; cin >> newMK;
            cout << "NIM Baru     : "; cin >> newNIM;
            editRelasi(LR, oldMK, oldNIM, newMK, newNIM);
            break;
        }

        default:
            cout << "Input tidak dikenal.\n";
        }
    }

    return 0;
}
