#include <iostream>
#include <iomanip>
#include "tubes.h"
#include <string>
using namespace std;

void createListmahasiswa(listmahasiswa &L){
  /* I.S. : -
     F.S. : list mahasiswa L terbentuk dan kosong (L.first = nullptr) */
  L.first = nullptr;
}

void createListkepanitiaan(Listkepanitiaan &L){
  /* I.S. : -
     F.S. : list kepanitiaan L terbentuk dan kosong */
  L.first = nullptr;
}

void createListrelasi(ListRelasi &L){
  /* I.S. : -
     F.S. : list relasi L terbentuk dan kosong (L.first = nullptr) */
  L.first = nullptr;
}

adrmahasiswa findmahasiswa(listmahasiswa L, string nim){
  /* I.S. : telah terdefinisi list L dan  nim 
     F.S. : mengembalikan alamat mahasiswa dengan nim yang di cari atau nullptr jika tidak ditemukan */
  adrmahasiswa p = L.first;
  while(p != nullptr && p -> info.nim != nim){
    p = p -> next;
  }
  return p;
}

adrkepanitiaan findkepanitiaan(Listkepanitiaan L, string kode){
  /* I.S. : telah terdefinisi list L dan  kode 
     F.S. : mengembalikan alamat kepanitiaan dengan kode yang dicari 
          atau nullptr jika tidak ditemukan */
  adrkepanitiaan p = L.first;
  while(p != nullptr && (p -> info.kode != kode)){
    p = p -> next;
  }
  return p;
}

bool isrelasi(listmahasiswa L,string kepanitiaan, string nim){
  /* I.S. : telah terdefinisi list  L, kode kepanitiaan dan nim 
     F.S. : mengembalikan true jika mahasiswa dengan nim tersebut berelasi 
            dengan kepanitiaan berkode tersebut, selain itu false */
  adrmahasiswa p = findmahasiswa(L, nim);
  adrrelasi r = nullptr;
  if (p != nullptr){
    r = p -> relasi.first;
    while( r != nullptr && r -> info.idkepanitiaan != kepanitiaan){
      r = r -> next;
    }
  }
  return r != nullptr;
}

bool iskategori(Listkepanitiaan K, adrkepanitiaan k){
  /* I.S. : list K terdefinisi, k menunjuk salah satu kepanitiaan di K
     F.S. : mengembalikan true jika kategori k sudah muncul pada kepanitiaan sebelum k, selain itu false */
  bool ada = false;
  adrkepanitiaan a = K.first;
  while (a != k && !ada){
    if (a -> info.kategori == k -> info.kategori){
      ada = true;
    }
    a = a -> next;
  }
  return ada;
}

adrmahasiswa allocatemahasiswa(infomahasiswa x){
  /* I.S. : telah terdefinisi data mahasiswa x 
     F.S. : mengembalikan alamat elemen mahasiswa 
            baru berisi x, dengan next = nullptr dan list relasi kosong */
  adrmahasiswa p = new elmmahasiswa;
  p -> next = nullptr;
  p -> relasi.first = nullptr; 
  p ->info.nim = x.nim;
  p ->info.nama = x.nama;
  p ->info.prodi = x.prodi;
  p ->info.angkatan = x.angkatan;
  return p;
}

adrkepanitiaan allocatekepanitiaan(infokepanitiaan x){
  /* I.S. : telah terdefinisi data kepanitiaan x
     F.S. : mengembalikan alamat elemen
            kepanitiaan baru berisi x, dengan next = nullptr */
  adrkepanitiaan p = new elmkepanitiaan;
  p -> next = nullptr;
  p ->info.kode = x.kode;
  p ->info.nama_kepanitiaan = x.nama_kepanitiaan;
  p ->info.kategori = x.kategori; 
  return p;
}
adrrelasi allocaterelasi(infoRelasi x){
  /* I.S. : telah terdefinisi data relasi x
     F.S. : mengembalikan alamat elemen 
            relasi baru berisi x, dengan next dan penunjuk kepanitiaan = nullptr */
  adrrelasi p = new elmRelasi;
  p -> next = nullptr;
  p -> kepanitiaan = nullptr;
  p ->info.idkepanitiaan = x.idkepanitiaan;
  p ->info.nim = x.nim;
  p ->info.id_acara = x.id_acara;
  p ->info.divisi = x.divisi;
  p ->info.jabatan = x.jabatan;
  p ->info.point_keaktifan = x.point_keaktifan;
  return p;
}

int countmahasiswa(listmahasiswa L, string kode){
  /* I.S. : list L terdefinisi, kode terdefinisi
     F.S. : mengembalikan jumlah mahasiswa yang 
            berelasi dengan kepanitiaan berkode tersebut */
  int n = 0;
  adrmahasiswa p = L.first;
  while (p != nullptr){
    if (isrelasi(L, kode, p -> info.nim)){
      n++;
    }
    p = p -> next;
  }
  return n;
}

int countrelasi(ListRelasi L){
  /* I.S. : telah terdefinisi list relasi L, List L mungkin kosong
     F.S. : mengembalikan jumlah elemen relasi di L 
            (jumlah kepanitiaan yang diikuti seorang mahasiswa) */
  adrrelasi p = L.first;
  int count = 0;
  while(p != nullptr){
    count++;
    p = p -> next;
  }
  return count;
}

int countpoin(adrmahasiswa p){
  /* I.S. : p menunjuk elemen mahasiswa yang ada
     F.S. : mengembalikan jumlah poin keaktifan dari seluruh relasi mahasiswa p */
  int total = 0;
  adrrelasi r = p -> relasi.first;
  while (r != nullptr){
    total = total + r -> info.point_keaktifan;
    r = r -> next;
  }
  return total;
}

void deallocaterelasi(adrrelasi &p){
  /* I.S. : p menunjuk elemen relasi yang sudah dilepas dari list
     F.S. : p bernilai nullptr */
  p = nullptr;
}

void insertfirstmahasiswa(listmahasiswa &L, adrmahasiswa p){
  /* I.S. : telah terdefinisi list L, list L mungkin kosong dan p menunjuk elemen mahasiswa baru
     F.S. : p menjadi elemen pertama list L */
  if (L.first == nullptr){
    L.first = p;
  } else {
    p -> next = L.first;
    L.first = p;
  }
}

void insertfirstkepanitiaan(Listkepanitiaan &L, adrkepanitiaan p){
  /* I.S. : telah terdefinisi list L, List L mungkin kosong dan p menunjuk elemen kepanitiaan baru
     F.S. : p menjadi elemen pertama list L */
  if(L.first == nullptr){
    L.first = p;
  } else {
    p -> next = L.first;
    L.first = p;
  }
}

void insertlastrelasi(ListRelasi &R, adrrelasi r){
  /* I.S. : telah terdefinisi list relasi R, list R mungkin kosong dan r menunjuk elemen relasi baru
     F.S. : r menjadi elemen terakhir list R */
  if(R.first == nullptr){
    R.first = r;
  }else {
    adrrelasi p = R.first;
    while(p -> next != nullptr){
      p = p -> next;
    }
    p -> next = r;
  }
}

void tambahrelasi(listmahasiswa &L, Listkepanitiaan &K, string nim, string kode, string id_acara, string divisi, string jabatan, int point_keaktifan){
  /* I.S. : telah terdefinisi list L dan K dan  data relasi
     F.S. : relasi baru ditambahkan di akhir list relasi mahasiswa 
            jika mahasiswa dan kepanitiaan ada, belum berelasi, dan 
            mahasiswa belum mengikuti 3 kepanitiaan; selain itu ditampilkan pesan penolakan dan list tidak berubah */
  adrmahasiswa p = findmahasiswa(L, nim);
  adrkepanitiaan k = findkepanitiaan(K, kode);
  if (p == nullptr || k == nullptr){
    cout << "Data mahasiswa atau kepanitiaan tidak ditemukan" << endl;
  } else if (isrelasi(L, kode, nim)){
    cout << "Mahasiswa sudah terdaftar di kepanitiaan ini" << endl;
  } else if(countrelasi(p -> relasi) >= 3){
    cout << "Mahasiswa sudah terdaftar di 3 kepanitiaan" << endl;
  } else if (p != nullptr && k != nullptr){
    infoRelasi x;
    x.idkepanitiaan = kode;
    x.nim = nim;
    x.id_acara = id_acara;
    x.divisi = divisi;
    x.jabatan = jabatan;
    x.point_keaktifan = point_keaktifan;
    adrrelasi r = allocaterelasi(x);
    r -> kepanitiaan = k;
    insertlastrelasi(p -> relasi, r);
  }
}

void tambahpoin(listmahasiswa &L, string nim, string kode, int poin){
  /* I.S. : telah terdefinisi list L, nim, kode, dan poin
     F.S. : poin keaktifan relasi bertambah sebesar poin dikali bobot jabatan; jika relasi tidak ada atau poin negatif, ditampilkan pesan dan data tidak berubah */
  adrmahasiswa p = findmahasiswa(L, nim);
  adrrelasi r = nullptr;
  if (p != nullptr){
    r = p -> relasi.first;
    while (r != nullptr && r -> info.idkepanitiaan != kode){
      r = r -> next;
    }
  }
  if (r == nullptr){
    cout << "Mahasiswa tidak terdaftar di kepanitiaan ini" << endl;
  } else if (poin < 0){
    cout << "Poin tidak boleh negatif" << endl;
  } else {
    r -> info.point_keaktifan = r -> info.point_keaktifan + poin * bobotjabatan(r -> info.jabatan);
  }
}

void deletemahasiswa(listmahasiswa &L, string nim){
  /* I.S. : telah terdefinisi list L dan nim 
     F.S. : mahasiswa ber-nim tersebut terlepas dari list
            L beserta seluruh relasinya; jika tidak ditemukan, list L tidak berubah */
  adrmahasiswa q = findmahasiswa(L, nim);
  if ( q!= nullptr){
    if (q == L.first && q -> next == nullptr){
      L.first = nullptr;
    }else if (q == L.first && q -> next != nullptr){
      L.first = q -> next;
      q  -> next = nullptr;
    } else {
      adrmahasiswa r = L.first;
      while (r != nullptr && r -> next != q){
        r = r -> next;
      }
      r  -> next = q -> next;
      q -> next = nullptr;
    }
    adrrelasi temp = q -> relasi.first;
    while(temp != nullptr){
      adrrelasi r = temp;
      temp = temp -> next;
      deallocaterelasi(r);
    }
    q -> relasi.first = nullptr;
  }
}

void deletekepanitiaan(Listkepanitiaan &k, listmahasiswa &L, string kode){
  /* I.S. : telah terdefinisi list k, list L, dan kode 
     F.S. : kepanitiaan berkode tersebut terlepas dari k 
            dan relasi yang menunjuk kepanitiaan itu terhapus dari semua mahasiswa; jika tidak ditemukan, list tidak berubah */
  adrkepanitiaan r = findkepanitiaan(k, kode);
  if (r != nullptr){
    adrmahasiswa m = L.first;
    while(m!= nullptr){
      hapusrelasikode(m -> relasi, kode);
      m = m -> next;
    }
    if (r == k.first){
      k.first = r -> next;
    } else {
      adrkepanitiaan p = k.first;
      while (p != nullptr && p -> next != r){
        p = p -> next;
      }
      p -> next = r -> next;
    }
  }
}

void deleteallrelasi(ListRelasi &L){
  /* I.S. : telah terdefinisi list L dan List L mungkin kosong
     F.S. : seluruh elemen relasi terlepas dan L menjadi kosong */
  adrrelasi p = L.first;
  while(p != nullptr){
    adrrelasi temp = p;
    p = p -> next;
    deallocaterelasi(temp);
  }
  L.first = nullptr; 
}

void hapusrelasikode(ListRelasi &R, string kode){
  /* I.S. : telah terdefinisi list relasi R dan kode
     F.S. : relasi yang menunjuk kepanitiaan berkode tersebut 
            terlepas dari R; jika tidak ada, R tidak berubah */
  if (R.first != nullptr){
    if (R.first -> info.idkepanitiaan == kode){      // kasus: relasi pertama
      adrrelasi r = R.first;
      R.first = r -> next;
      deallocaterelasi(r);
    } else {
      adrrelasi prec = R.first;
      while (prec -> next != nullptr && prec -> next -> info.idkepanitiaan != kode){
        prec = prec -> next;
      }
      if (prec -> next != nullptr){                  // ketemu
        adrrelasi r = prec -> next;
        prec -> next = r -> next;
        deallocaterelasi(r);
      }
    }
  }
} 

void deleterelasi(listmahasiswa &L, string nim, string kode){
  /* I.S. : telah terdefinisi list L, nim, dan kode
     F.S. : relasi mahasiswa ber-nim tersebut dengan kepanitiaan 
            berkode tersebut terhapus; jika tidak ada, L tidak berubah */
  adrmahasiswa m = findmahasiswa(L, nim);
  if (m != nullptr){
    hapusrelasikode(m -> relasi, kode);
  }
}

void showmahasiswa(listmahasiswa L){
  /* I.S. : telah terdefinisi list L, list L mungkin kosong
     F.S. : seluruh mahasiswa beserta kepanitiaan yang diikutinya
            tampil di layar dalam bentuk tabel */
  adrmahasiswa p = L.first;
  if (p == nullptr){
    cout << "Belum ada data mahasiswa" << endl;
  }
  int nomor = 1;
  while (p != nullptr){
    cout << left
         << "[" << nomor << "]  "
         << setw(15) << p -> info.nim
         << setw(10) << p -> info.nama
         << setw(4)  << p -> info.prodi
         << setw(20) << p -> info.angkatan
         << "Total Poin: " << right << setw(3) << countpoin(p) << endl;

    adrrelasi r = p -> relasi.first;
    if (r == nullptr){
      cout << "      (Belum mengikuti kepanitiaan)" << endl;
    }
    while (r != nullptr){
      cout << left
           << "      - " << setw(20) << r -> kepanitiaan -> info.nama_kepanitiaan
           << "Divisi " << setw(10) << r -> info.divisi
           << setw(14) << r -> info.jabatan
           << right << setw(3) << r -> info.point_keaktifan << " pts" << endl;
      r = r -> next;
    }
    cout << endl;
    nomor++;
    p = p -> next;
  }
}

void showkepanitiaan(Listkepanitiaan K, listmahasiswa L){
  /* I.S. : telah terdefinisi list K dan L, mungkin kosong
     F.S. : seluruh kepanitiaan beserta mahasiswa anggotanya
            tampil di layar dalam bentuk tabel */
  string garis  = "======================================================================================";
  string pemisah = "----+------+---------------------+-----------+-----------------------------------------";
  string kosong = "    |      |                     |           | ";

  cout << endl << garis << endl;
  cout << " NO | KODE | NAMA KEPANITIAAN    | BIDANG    | ANGGOTA TERDAFTAR (NIM - NAMA)" << endl;
  cout << garis << endl;

  adrkepanitiaan k = K.first;
  if (k == nullptr){
    cout << " Belum ada data kepanitiaan" << endl;
    cout << garis << endl;
  }
  int nomor = 1;
  while (k != nullptr){
    cout << " " << left << setw(3) << nomor << "| "
         << setw(5)  << k -> info.kode << "| "
         << setw(20) << k -> info.nama_kepanitiaan << "| "
         << setw(10) << k -> info.kategori << "| ";

    bool pertama = true;
    adrmahasiswa p = L.first;
    while (p != nullptr){
      adrrelasi r = p -> relasi.first;
      while (r != nullptr){
        if (r -> kepanitiaan == k){
          if (!pertama){
            cout << kosong;
          }
          cout << "- " << p -> info.nim << " " << p -> info.nama
               << " (" << r -> info.jabatan << ")" << endl;
          pertama = false;
        }
        r = r -> next;
      }
      p = p -> next;
    }
    if (pertama){
      cout << "(belum ada anggota)" << endl;
    }

    if (k -> next == nullptr){
      cout << garis << endl;
    } else {
      cout << pemisah << endl;
    }
    nomor++;
    k = k -> next;
  }
}

int bobotjabatan(string jabatan){
  /* I.S. : telah terdefinisi jabatan
     F.S. : mengembalikan bobot keaktifan mahasiswa berdasarkan jabatan di kepanitiaan */
  int bobot = 1;
  if (jabatan == "Ketua" || jabatan == "ketua"){
    bobot = 3;
  } else if (jabatan == "Wakil Ketua" || jabatan == "wakil ketua" || jabatan == "Wakil_Ketua" || jabatan == "wakil_ketua"){
    bobot = 2;
  } else if (jabatan == "Sponsorship" || jabatan == "sponsorship"){
    bobot = 2;
  }
  return bobot;
}

bool higherrank(adrmahasiswa a, adrmahasiswa b){
  /* I.S. : a dan b menunjuk elemen mahasiswa yang ada
     F.S. : mengembalikan true jika a berperingkat di atas b, yaitu total poin a lebih besar,
            atau poinnya sama dan NIM a lebih kecil */
  return countpoin(a) > countpoin(b) ||
         (countpoin(a) == countpoin(b) && a -> info.nim < b -> info.nim);
}

void showtop5(listmahasiswa L){
  /* I.S. : telah terdefinisi list L dan list L mungkin kosong
     F.S. : paling banyak 5 mahasiswa dengan total poin tertinggi tampil berurutan dari yang terbesar */
  adrmahasiswa sebelum = nullptr;   // mahasiswa yang terakhir ditampilkan
  int urutan = 0;
  bool habis = false;

  while (urutan < 5 && !habis){
    adrmahasiswa terbaik = nullptr;
    adrmahasiswa p = L.first;
    while (p != nullptr){
      if (sebelum == nullptr || higherrank(sebelum, p)){
        if (terbaik == nullptr || higherrank(p, terbaik)){
          terbaik = p;
        }
      }
      p = p -> next;
    }

    if (terbaik == nullptr){
      habis = true;
    } else {
      urutan++;
      cout << urutan << ". " << terbaik -> info.nim << " | " << terbaik -> info.nama
           << " | total poin: " << countpoin(terbaik) << endl;
      sebelum = terbaik;
    }
  }
  if (urutan == 0){
    cout << "Belum ada data mahasiswa" << endl;
  }
}

void showterbanyakperkategori(Listkepanitiaan K, listmahasiswa L){
  /* I.S. : list K dan L terdefinisi, mungkin kosong
     F.S. : untuk setiap kategori, kepanitiaan dengan anggota terbanyak tampil di layar */
  if (K.first == nullptr){
    cout << "Belum ada data kepanitiaan" << endl;
  }
  adrkepanitiaan k = K.first;
  while (k != nullptr){
    if (!iskategori(K, k)){
      adrkepanitiaan terbanyak = k;
      int maks = countmahasiswa(L, k -> info.kode);

      adrkepanitiaan b = k -> next;
      while (b != nullptr){
        if (b -> info.kategori == k -> info.kategori && countmahasiswa(L, b -> info.kode) > maks){
          terbanyak = b;
          maks = countmahasiswa(L, b -> info.kode);
        }
        b = b -> next;
      }

      cout << k -> info.kategori << ": " << terbanyak -> info.nama_kepanitiaan
           << " (" << maks << " anggota)" << endl;
    }
    k = k -> next;
  }
}