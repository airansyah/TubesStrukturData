#include <iostream>
#include <string>
#include "data.h"
using namespace std;

int main(){
  listmahasiswa L;
  Listkepanitiaan K;
  adrNode root;
  createListmahasiswa(L);
  createListkepanitiaan(K);
  createBST(root);
  isidata(L, K, root);

  int pilihan = -1;
  string nim, kode;
  while (pilihan != 0){
    cout<< "---------------------------------------------" << endl;
    cout<< "          KEPANITIAAN ACARA KAMPUS" << endl;
    cout<< "---------------------------------------------" << endl;
    cout<< endl;
    cout<< "  DATA & RELASI" << endl;
    cout<< "   01 | Tambah mahasiswa" << endl;
    cout<< "   02 | Tambah kepanitiaan" << endl;
    cout<< "   03 | Daftarkan mahasiswa ke kepanitiaan" << endl;
    cout<< "   04 | Hapus mahasiswa" << endl;
    cout<< "   05 | Hapus kepanitiaan" << endl;
    cout<< "   06 | Hapus relasi" << endl;
    cout<< endl;
    cout<< "  INFORMASI & PENCARIAN" << endl;
    cout<< "   07 | Cari data dan cek relasi" << endl;
    cout<< "   08 | Tampilkan semua data" << endl;
    cout<< "   09 | Hitung anggota dan kepanitiaan" << endl;
    cout<< endl;
    cout<< "  POIN & LAPORAN" << endl;
    cout<< "   10 | Tambah poin keaktifan" << endl;
    cout<< "   11 | 5 mahasiswa paling aktif" << endl;
    cout<< "   12 | Kepanitiaan terbanyak per kategori" << endl;
    cout<< "   13 | BST mahasiswa (pernah jadi panitia)" << endl;
    cout<< endl;
    cout<< "  FITUR SARAN" << endl;
    cout<< "   14 | Rekomendasi kepanitiaan per prodi" << endl;
    cout<< "   15 | Calon ketua dari poin tertinggi" << endl;
    cout<< "   16 | Rekap keaktifan per angkatan" << endl;
    cout<< "---------------------------------------------" << endl;
    cout<< "  [0] Keluar        |   Pilih menu: ";
    cin >> pilihan;
    cout<< endl;

    if (pilihan == 1){
      infomahasiswa x;
      cout<< "--- TAMBAH MAHASISWA ---" << endl;
      cout<< "  NIM      : ";
      cin >> x.nim;
      cout<< "  Nama     : ";
      cin >> x.nama;
      cout<< "  Prodi    : ";
      cin >> x.prodi;
      cout<< "  Angkatan : ";
      cin >> x.angkatan;
      if (findmahasiswa(L, x.nim) != nullptr){
        cout<< "NIM sudah terdaftar" << endl;
      } else {
        insertfirstmahasiswa(L, allocatemahasiswa(x));
        cout << "Mahasiswa ditambahkan" << endl;
      }

    }else if (pilihan == 2){
      infokepanitiaan x;
      cout<< "--- TAMBAH KEPANITIAAN ---" << endl;
      cout<< "  Kode     : ";
      cin >> x.kode;
      cout<< "  Nama     : ";
      cin >> x.nama_kepanitiaan;
      cout<< "  Kategori : ";
      cin >> x.kategori;
      if (findkepanitiaan(K, x.kode) != nullptr){
        cout<< "Kode sudah dipakai" << endl;
      }else{
        insertfirstkepanitiaan(K, allocatekepanitiaan(x));
        cout<< "Kepanitiaan ditambahkan" << endl;
      }

    }else if (pilihan == 3){
      string idacara, divisi, jabatan;
      cout<< "--- DAFTARKAN MAHASISWA KE KEPANITIAAN ---" << endl;
      cout<< "  NIM      : ";
      cin >> nim;
      cout<< "  Kode     : ";
      cin >> kode;
      cout<< "  ID acara : ";
      cin >> idacara;
      cout<< "  Divisi   : ";
      cin >> divisi;
      cout<< "  Jabatan  : ";
      cin >> jabatan;
      bool isexists = isrelasi(L, kode, nim);
      tambahrelasi(L, K, nim, kode, idacara, divisi, jabatan, 0);
      if (!isexists && isrelasi(L, kode, nim)){
        cout<< "Berhasil didaftarkan" << endl;
      }
      if (isrelasi(L, kode, nim) && findBST(root, nim) == nullptr){
        insertBST(root, allocatenodeBST(nim, findmahasiswa(L, nim)));
      }

    }else if (pilihan == 4){
      cout<< "--- HAPUS MAHASISWA ---" << endl;
      cout<< "NIM: ";
      cin >> nim;
      if (findmahasiswa(L, nim) == nullptr){
        cout<< "Mahasiswa tidak ditemukan" << endl;
      }else{
        deletemahasiswa(L, nim);
        root = deleteBST(root, nim);
        cout<< "Mahasiswa beserta relasinya dihapus" << endl;
      }

    }else if (pilihan == 5){
    cout<< "--- HAPUS KEPANITIAAN ---" << endl;
      cout<< "Kode: ";
      cin >> kode;
      if (findkepanitiaan(K, kode) == nullptr){
        cout<< "Kepanitiaan tidak ditemukan" << endl;
      }else{
        deletekepanitiaan(K, L, kode);
        cout<< "Kepanitiaan beserta relasinya dihapus" << endl;
      }

    }else if (pilihan == 6){
      cout<< "--- HAPUS RELASI ---" << endl;
      cout<< "  NIM  : ";
      cin >> nim;
      cout<< "  Kode : ";
      cin >> kode;
      if (!isrelasi(L, kode, nim)){
        cout<< "Relasi tidak ditemukan" << endl;
      }else{
        deleterelasi(L, nim, kode);
        cout<< "Relasi dihapus" << endl;
      }

    }else if (pilihan == 7){
      cout<< "--- CARI DATA DAN CEK RELASI ---" << endl;
      cout<< "  NIM  : ";
      cin >> nim;
      cout<< "  Kode : ";
      cin >> kode;
      cout<< endl;
      cout<< "  Mahasiswa   : ";
      if (findmahasiswa(L, nim) != nullptr){
        cout << "ada" << endl;
      } else {
        cout<< "tidak ada" << endl;
      }
      cout<< "  Kepanitiaan : ";
      if (findkepanitiaan(K, kode) != nullptr){
        cout<< "ada" << endl;
      } else {
        cout<< "tidak ada" << endl;
      }
      cout<< "  Berelasi    : ";
      if (isrelasi(L, kode, nim)){
        cout<< "ya" << endl;
      } else {
        cout<< "tidak" << endl;
      }

    }else if (pilihan == 8){
      cout<< "\033[H\033[2J";
      showmahasiswa(L);
      showkepanitiaan(K, L);

    }else if (pilihan == 9){
      cout<< "--- HITUNG KEPANITIAAN DAN ANGGOTA ---" << endl;
      cout<< "  NIM  : ";
      cin >> nim;
      cout<< "  Kode : ";
      cin >> kode;
      cout<< endl;
      adrmahasiswa p = findmahasiswa(L, nim);
      adrkepanitiaan q = findkepanitiaan(K, kode);
      if (p != nullptr){
        cout<< "  Jumlah kepanitiaan yang diikuti " << p -> info.nama << " : " << countrelasi(p -> relasi) << endl;
      } else {
        cout<< "  Mahasiswa tidak ditemukan" << endl;
      }
      if (q != nullptr){
        cout<< "  Jumlah anggota kepanitiaan " << q -> info.nama_kepanitiaan << " : " << countmahasiswa(L, kode) << endl;
      }else{
        cout<< "  Kepanitiaan tidak ditemukan" << endl;
      }

    }else if (pilihan == 10){
      int poin;
      cout<< "--- TAMBAH POIN KEAKTIFAN ---" << endl;
      cout<< "  NIM  : ";
      cin >> nim;
      cout<< "  Kode : ";
      cin >> kode;
      cout<< "  Poin : ";
      cin >> poin;
      tambahpoin(L, nim, kode, poin);
      if (isrelasi(L, kode, nim) && poin >= 0){
        cout<< "Poin ditambahkan sesuai bobot jabatan" << endl;
      }

    }else if (pilihan == 11){
      cout<< "\033[H\033[2J";
      cout<< "\n  5 MAHASISWA PALING AKTIF\n"
          << "-------------------------------------------\n";
      showtop5(L);
      cout<< "-------------------------------------------\n\n";

    } else if (pilihan == 12){
      cout<< "\033[H\033[2J";
      cout<< "----------------------------------------------------------" << endl;
      cout<< "  KEPANITIAAN TERBANYAK PER KATEGORI" << endl;
      cout<< "----------------------------------------------------------" << endl;
      showterbanyakperkategori(K, L);
      cout<< "----------------------------------------------------------" << endl;

    }else if (pilihan == 13){
      cout<< "\033[H\033[2J";
            cout << "----------------------------------------------------------" << endl;
      cout<< "  BST MAHASISWA (PERNAH JADI PANITIA)" << endl;
      cout<< "----------------------------------------------------------" << endl;
      if (root == nullptr){
        cout<< "  BST masih kosong" << endl;
      }else {
        cout<< "  In-order    :"; inorderBST(root);   cout << endl;
        cout<< "  Pre-order   :"; preorderBST(root);  cout << endl;
        cout<< "  Post-order  :"; postorderBST(root); cout << endl;
        cout<< endl;
        cout<< "  Minimum     : " << findminBST(root) -> nim << endl;
        cout<< "  Maksimum    : " << findmaxBST(root) -> nim << endl;
        cout<< "  Tinggi      : " << heightBST(root) << endl;
        cout<< "  Jumlah node : " << countnodeBST(root) << endl;
        cout<< "----------------------------------------------------------" << endl;
        cout<<"  Cek riwayat panitia" <<endl;
        cout<< "  Masukkan NIM     : ";
        cin >> nim;
        cout<< "  Hasil            : " ;
        if (findBST(root, nim) != nullptr){
          cout << "Pernah menjadi panitia" << endl;
        } else {
          cout << "Belum pernah menjadi panitia" << endl;
        }
      }
    }else if (pilihan == 14){
      cout<< "\033[H\033[2J";
      cout<< "----------------------------------------------------------" << endl;
      cout<< "  REKOMENDASI KEPANITIAAN PER PRODI" << endl;
      cout<< "----------------------------------------------------------" << endl;
      showrekomendasi(L, K);
      cout<< "----------------------------------------------------------" << endl;

    }else if (pilihan == 15){
      cout<< "--- CALON KETUA DARI POIN TERTINGGI ---" << endl;
      cout<< "  Kode : ";
      cin >> kode;
      cout<< endl;
      if (findkepanitiaan(K, kode) == nullptr){
        cout<< "  Kepanitiaan tidak ditemukan" << endl;
      } else {
        showcalonketua(L, kode);
      }

    }else if (pilihan == 16){
      cout<< "\033[H\033[2J";
      cout<< "----------------------------------------------------------" << endl;
      cout<< "  REKAP KEAKTIFAN PER ANGKATAN" << endl;
      cout<< "----------------------------------------------------------" << endl;
      showrekapangkatan(L);
      cout<< "----------------------------------------------------------" << endl;

    }else if (pilihan != 0){
      cout<< "Menu tidak valid" << endl;
    }

    if (pilihan != 0){
      string lanjut;
      cout<< endl << "Ketik apa saja lalu Enter untuk kembali ke menu: ";
      cin >> lanjut;
    }
  }
  return 0;
}
