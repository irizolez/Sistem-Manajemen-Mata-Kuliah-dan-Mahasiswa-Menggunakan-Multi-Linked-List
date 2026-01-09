# Sistem Manajemen Mata Kuliah dan Mahasiswa Menggunakan Multi-Linked List

Sistem pengelolaan data mata kuliah dan mahasiswa yang mengimplementasikan struktur data Multi-Linked List untuk menangani relasi many-to-many antara mata kuliah dan mahasiswa.

## Ilustrasi Struktur Data

![Multi-Linked List Structure](MLLIllust.png)

## Deskripsi Proyek

Proyek ini merupakan implementasi struktur data Multi-Linked List (MLL) untuk mengelola hubungan antara:
- **Parent**: Data Mata Kuliah (MK)
- **Child**: Data Mahasiswa
- **Relasi**: Hubungan pengambilan mata kuliah oleh mahasiswa

## Fitur Utama

### Manajemen Mata Kuliah (Parent)
- Tambah mata kuliah baru
- Hapus mata kuliah
- Cari mata kuliah berdasarkan kode
- Tampilkan semua mata kuliah
- Tampilkan mata kuliah yang tidak memiliki mahasiswa

### Manajemen Mahasiswa (Child)
- Tambah mahasiswa baru
- Hapus mahasiswa
- Cari mahasiswa berdasarkan NIM
- Tampilkan semua mahasiswa
- Tampilkan mahasiswa yang tidak mengambil mata kuliah

### Manajemen Relasi
- Tambah relasi mata kuliah-mahasiswa
- Hapus relasi
- Edit relasi
- Cek keberadaan relasi
- Tampilkan mahasiswa yang mengambil mata kuliah tertentu
- Tampilkan mata kuliah yang diambil oleh mahasiswa tertentu
- Hitung jumlah mahasiswa per mata kuliah
- Hitung jumlah mata kuliah per mahasiswa

## Struktur Data

### Data Mata Kuliah (Parent)
```cpp
struct mk {
    string kodeMK;      // Kode mata kuliah
    string namaMK;      // Nama mata kuliah
    int SKS;            // Jumlah SKS
    int kapasitas;      // Kapasitas mahasiswa
    string dosen;       // Nama dosen pengampu
};
```

### Data Mahasiswa (Child)
```cpp
struct mhs {
    string NIM;         // Nomor Induk Mahasiswa
    string nama;        // Nama mahasiswa
    string prodi;       // Program studi
    int angkatan;       // Tahun angkatan
    string status;      // Status mahasiswa
};
```

### Node Relasi
```cpp
struct elmRelasi {
    addressParent parent;    // Pointer ke mata kuliah
    addressChild child;      // Pointer ke mahasiswa
    addressRelasi next;      // Pointer ke relasi berikutnya
};
```

## Cara Kompilasi dan Menjalankan

### Menggunakan Code::Blocks
1. Buka file `TubesSTD.cbp` di Code::Blocks
2. Build dan jalankan proyek

### Menggunakan g++ (Command Line)
```bash
g++ main.cpp MLL.cpp -o TubesSTD
./TubesSTD
```

## Menu Aplikasi

```
1.  Tambah Parent (MK)
2.  Tambah Child (Mahasiswa)
3.  Tambah Relasi MK-Mhs
4.  Hapus Parent (MK)
5.  Hapus Child (Mahasiswa)
6.  Hapus Relasi
7.  Cari Parent
8.  Cari Child
9.  Cek Relasi
10. Tampilkan Semua Parent
11. Tampilkan Semua Child
12. Tampilkan Child dari MK tertentu
13. Tampilkan Parent dari Mahasiswa tertentu
14. Tampilkan Semua Parent beserta Child-nya
15. Tampilkan Semua Child beserta Parent-nya
16. Hitung jumlah Child dari suatu Parent
17. Hitung jumlah Parent dari suatu Child
18. List Child tanpa Parent
19. List Parent tanpa Child
20. Edit Relasi
0.  Keluar
```

## File Struktur

```
TubesSTD/
├── main.cpp              # File utama program
├── MLL.h                 # Header file untuk struktur data dan deklarasi fungsi
├── MLL.cpp               # Implementasi fungsi-fungsi MLL
├── MLLIllust.png         # Ilustrasi struktur Multi-Linked List
├── TubesSTD.cbp          # Project file Code::Blocks
└── README.md             # Dokumentasi proyek
```

## Teknologi yang Digunakan

- **Bahasa**: C++
- **IDE**: Code::Blocks
- **Struktur Data**: Multi-Linked List (MLL)

## Kontributor

Proyek Tugas Besar Struktur Data

## Lisensi

Proyek ini dibuat untuk keperluan akademik.
