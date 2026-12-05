# Kepanitiaan Acara Kampus (MLL-01 + BST)

Tugas Besar Struktur Data, Topik 9: program terminal C++ untuk mengelola data mahasiswa,
kepanitiaan acara kampus, dan keikutsertaan mahasiswa di dalamnya.

## Kelompok WhenYahIMO (IF-49-09)

| Nama | NIM |
| --- | --- |
| Airansyah Muhafiz Halizamni | 103012500332 |
| Muhammad Wildan Al Fattah | 103012500157 |

## Struktur Data

- **Multi Linked List (MLL-01)**: mahasiswa sebagai parent, kepanitiaan sebagai child,
  dan list relasi di dalam tiap mahasiswa (id acara, divisi, jabatan, poin keaktifan).
- **Binary Search Tree**: daftar mahasiswa yang pernah menjadi panitia, dengan kunci NIM.
  Mahasiswa masuk ke BST saat pertama kali terdaftar di kepanitiaan.

## Progres

- [x] Create, alokasi, dan insert mahasiswa, kepanitiaan, relasi
- [x] Cari mahasiswa/kepanitiaan dan cek relasi
- [x] Hapus mahasiswa, kepanitiaan, dan relasi tertentu
- [x] Tampil semua parent beserta child dan sebaliknya
- [x] Hitung jumlah child dari parent dan jumlah parent dari child
- [x] BST: insert, cari, hapus, traversal, min, max, tinggi, jumlah node
- [x] BST terhubung ke MLL
- [x] Tambah poin keaktifan sesuai jabatan
- [x] Tampilkan 5 mahasiswa paling aktif
- [x] Tampilkan kepanitiaan dengan anggota terbanyak per kategori
- [x] Batas maksimal 3 kepanitiaan per mahasiswa
- [x] I.S./F.S. di setiap subprogram
- [x] Menu interaktif di `main.cpp`
- [x] Data contoh saat program dibuka

## Bobot Poin Keaktifan

| Jabatan | Bobot |
| --- | --- |
| Ketua | 3 |
| Wakil Ketua | 2 |
| Sponsorship | 2 |
| Jabatan lain | 1 |

## Menu Program

| No | Menu |
| --- | --- |
| 1–3 | Tambah mahasiswa, tambah kepanitiaan, daftarkan mahasiswa ke kepanitiaan |
| 4–6 | Hapus mahasiswa, hapus kepanitiaan, hapus relasi |
| 7 | Cari data dan cek relasi |
| 8 | Tampil semua data mahasiswa dan kepanitiaan |
| 9 | Hitung jumlah kepanitiaan mahasiswa dan jumlah anggota kepanitiaan |
| 10 | Tambah poin keaktifan |
| 11 | 5 mahasiswa paling aktif |
| 12 | Kepanitiaan dengan anggota terbanyak per kategori |
| 13 | BST: traversal, minimum, maksimum, tinggi, jumlah node, cari NIM |

Input dipisah spasi dalam satu baris, jadi isian tidak boleh mengandung spasi.
Gunakan garis bawah, misalnya `Wakil_Ketua` atau `Seminar_Nasional`.

## Struktur File

| File | Isi |
| --- | --- |
| `tubes.h` | Definisi tipe MLL dan prototype subprogram |
| `tubes.cpp` | Implementasi subprogram MLL dan fitur khusus |
| `BST.h` | Definisi node BST dan prototype subprogram BST |
| `BST.cpp` | Implementasi subprogram BST |
| `data.h` | Prototype prosedur pengisian data contoh |
| `data.cpp` | Data contoh yang dimuat saat program dibuka |
| `main.cpp` | Menu interaktif di terminal |

## Cara Menjalankan

```bash
g++ main.cpp tubes.cpp BST.cpp data.cpp -o tubes
./tubes
```

Di Windows (PowerShell), jalankan dengan `.\tubes.exe`.
