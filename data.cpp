#include "data.h"

void isidata(listmahasiswa &L, Listkepanitiaan &K, adrNode &root){
  /* I.S. : telah terdefinisi list L, list K, dan BST root yang masih kosong
     F.S. : L, K, relasi, dan BST terisi data contoh untuk pengujian program */
  infomahasiswa m;
  infokepanitiaan k;

  // ---------- mahasiswa ----------
  m.nim = "103012500050"; m.nama = "Ani";   m.prodi = "IF"; m.angkatan = 2025;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500020"; m.nama = "Budi";  m.prodi = "IF"; m.angkatan = 2024;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500080"; m.nama = "Citra"; m.prodi = "SI"; m.angkatan = 2025;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500030"; m.nama = "Dodi";  m.prodi = "IF"; m.angkatan = 2023;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500070"; m.nama = "Eka";   m.prodi = "TI"; m.angkatan = 2024;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500010"; m.nama = "Fajar"; m.prodi = "SI"; m.angkatan = 2023;
  insertfirstmahasiswa(L, allocatemahasiswa(m));
  m.nim = "103012500090"; m.nama = "Gita";  m.prodi = "IF"; m.angkatan = 2025;
  insertfirstmahasiswa(L, allocatemahasiswa(m));

  // ---------- kepanitiaan ----------
  k.kode = "K01"; k.nama_kepanitiaan = "Seminar_Nasional"; k.kategori = "Akademik";
  insertfirstkepanitiaan(K, allocatekepanitiaan(k));
  k.kode = "K02"; k.nama_kepanitiaan = "Workshop_AI";      k.kategori = "Akademik";
  insertfirstkepanitiaan(K, allocatekepanitiaan(k));
  k.kode = "K03"; k.nama_kepanitiaan = "Lomba_Futsal";     k.kategori = "Olahraga";
  insertfirstkepanitiaan(K, allocatekepanitiaan(k));
  k.kode = "K04"; k.nama_kepanitiaan = "Fun_Run";          k.kategori = "Olahraga";
  insertfirstkepanitiaan(K, allocatekepanitiaan(k));
  k.kode = "K05"; k.nama_kepanitiaan = "Konser_Amal";      k.kategori = "Seni";
  insertfirstkepanitiaan(K, allocatekepanitiaan(k));

  // ---------- relasi (nim, kode, id acara, divisi, jabatan) ----------
  tambahrelasi(L, K, "103012500050", "K01", "A01", "Acara",  "Ketua",       0);
  tambahrelasi(L, K, "103012500050", "K03", "A03", "Humas",  "Anggota",     0);
  tambahrelasi(L, K, "103012500050", "K05", "A05", "Dana",   "Sponsorship", 0);
  tambahrelasi(L, K, "103012500020", "K01", "A01", "Dana",   "Wakil_Ketua", 0);
  tambahrelasi(L, K, "103012500020", "K02", "A02", "Acara",  "Anggota",     0);
  tambahrelasi(L, K, "103012500080", "K01", "A01", "Humas",  "Anggota",     0);
  tambahrelasi(L, K, "103012500030", "K03", "A03", "Acara",  "Ketua",       0);
  tambahrelasi(L, K, "103012500070", "K03", "A03", "Logistik", "Anggota",   0);
  tambahrelasi(L, K, "103012500070", "K04", "A04", "Acara",  "Anggota",     0);
  tambahrelasi(L, K, "103012500010", "K02", "A02", "Dana",   "Sponsorship", 0);

  // ---------- poin keaktifan (dikali bobot jabatan) ----------
  tambahpoin(L, "103012500050", "K01", 10);
  tambahpoin(L, "103012500050", "K03", 5);
  tambahpoin(L, "103012500050", "K05", 4);
  tambahpoin(L, "103012500020", "K01", 8);
  tambahpoin(L, "103012500020", "K02", 3);
  tambahpoin(L, "103012500080", "K01", 6);
  tambahpoin(L, "103012500030", "K03", 5);
  tambahpoin(L, "103012500070", "K03", 4);
  tambahpoin(L, "103012500070", "K04", 4);
  tambahpoin(L, "103012500010", "K02", 2);

  // ---------- BST: mahasiswa yang pernah jadi panitia ----------
  adrmahasiswa p = L.first;
  while (p != nullptr){
    if (p -> relasi.first != nullptr){
      insertBST(root, allocatenodeBST(p -> info.nim, p));
    }
    p = p -> next;
  }
}