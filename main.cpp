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
    cout << "\033[H\033[2J";   // bersihkan layar, kursor ke pojok kiri atas
    cout << "===== KEPANITIAAN ACARA KAMPUS =====" << endl;
    cout << " 1. Tambah mahasiswa" << endl;
    cout << " 2. Tambah kepanitiaan" << endl;
    cout << " 3. Daftarkan mahasiswa ke kepanitiaan" << endl;
    cout << " 4. Hapus mahasiswa" << endl;
    cout << " 5. Hapus kepanitiaan" << endl;
    cout << " 6. Hapus relasi" << endl;
    cout << " 7. Cari data dan cek relasi" << endl;
    cout << " 8. Tampil semua data" << endl;
    cout << " 9. Hitung anggota dan kepanitiaan" << endl;
    cout << "10. Tambah poin keaktifan" << endl;
    cout << "11. 5 mahasiswa paling aktif" << endl;
    cout << "12. Kepanitiaan terbanyak per kategori" << endl;
    cout << "13. BST mahasiswa yang pernah jadi panitia" << endl;
    cout << " 0. Keluar" << endl;
    cout << "Pilih: ";
    cin >> pilihan;
    cout << endl;

    if (pilihan == 1){
      infomahasiswa x;
      cout << "NIM, nama, prodi, angkatan: ";
      cin >> x.nim >> x.nama >> x.prodi >> x.angkatan;
      if (findmahasiswa(L, x.nim) != nullptr){
        cout << "NIM sudah terdaftar" << endl;
      } else {
        insertfirstmahasiswa(L, allocatemahasiswa(x));
        cout << "Mahasiswa ditambahkan" << endl;
      }

    } else if (pilihan == 2){
      infokepanitiaan x;
      cout << "Kode, nama, kategori: ";
      cin >> x.kode >> x.nama_kepanitiaan >> x.kategori;
      if (findkepanitiaan(K, x.kode) != nullptr){
        cout << "Kode sudah dipakai" << endl;
      } else {
        insertfirstkepanitiaan(K, allocatekepanitiaan(x));
        cout << "Kepanitiaan ditambahkan" << endl;
      }

    } else if (pilihan == 3){
      string idacara, divisi, jabatan;
      cout << "NIM, kode, id acara, divisi, jabatan: ";
      cin >> nim >> kode >> idacara >> divisi >> jabatan;
      bool sudahada = isrelasi(L, kode, nim);
      tambahrelasi(L, K, nim, kode, idacara, divisi, jabatan, 0);
      if (!sudahada && isrelasi(L, kode, nim)){
        cout << "Berhasil didaftarkan" << endl;
      }
      if (isrelasi(L, kode, nim) && findBST(root, nim) == nullptr){
        insertBST(root, allocatenodeBST(nim, findmahasiswa(L, nim)));
      }

    } else if (pilihan == 4){
      cout << "NIM: ";
      cin >> nim;
      if (findmahasiswa(L, nim) == nullptr){
        cout << "Mahasiswa tidak ditemukan" << endl;
      } else {
        deletemahasiswa(L, nim);
        root = deleteBST(root, nim);
        cout << "Mahasiswa beserta relasinya dihapus" << endl;
      }

    } else if (pilihan == 5){
      cout << "Kode: ";
      cin >> kode;
      if (findkepanitiaan(K, kode) == nullptr){
        cout << "Kepanitiaan tidak ditemukan" << endl;
      } else {
        deletekepanitiaan(K, L, kode);
        cout << "Kepanitiaan beserta relasinya dihapus" << endl;
      }

    } else if (pilihan == 6){
      cout << "NIM, kode: ";
      cin >> nim >> kode;
      if (!isrelasi(L, kode, nim)){
        cout << "Relasi tidak ditemukan" << endl;
      } else {
        deleterelasi(L, nim, kode);
        cout << "Relasi dihapus" << endl;
      }

    } else if (pilihan == 7){
      cout << "NIM, kode: ";
      cin >> nim >> kode;
      cout << "Mahasiswa   : " << (findmahasiswa(L, nim) != nullptr ? "ada" : "tidak ada") << endl;
      cout << "Kepanitiaan : " << (findkepanitiaan(K, kode) != nullptr ? "ada" : "tidak ada") << endl;
      cout << "Berelasi    : " << (isrelasi(L, kode, nim) ? "ya" : "tidak") << endl;

    } else if (pilihan == 8){
      cout << "\033[H\033[2J";   // menu tampil data: layar dibersihkan dulu
      showmahasiswa(L);
      showkepanitiaan(K, L);

    } else if (pilihan == 9){
      cout << "NIM, kode: ";
      cin >> nim >> kode;
      adrmahasiswa p = findmahasiswa(L, nim);
      if (p != nullptr){
        cout << "Jumlah kepanitiaan " << nim << ": " << countrelasi(p -> relasi) << endl;
      }
      cout << "Jumlah anggota " << kode << ": " << countmahasiswa(L, kode) << endl;

    } else if (pilihan == 10){
      int poin;
      cout << "NIM, kode, poin: ";
      cin >> nim >> kode >> poin;
      tambahpoin(L, nim, kode, poin);
      if (isrelasi(L, kode, nim) && poin >= 0){
        cout << "Poin ditambahkan sesuai bobot jabatan" << endl;
      }

    } else if (pilihan == 11){
      cout << "\033[H\033[2J";   // menu tampil data: layar dibersihkan dulu
      showtop5(L);

    } else if (pilihan == 12){
      cout << "\033[H\033[2J";   // menu tampil data: layar dibersihkan dulu
      showterbanyakperkategori(K, L);

    } else if (pilihan == 13){
      cout << "\033[H\033[2J";   // menu tampil data: layar dibersihkan dulu
      if (root == nullptr){
        cout << "BST masih kosong" << endl;
      } else {
        cout << "In-order   :"; inorderBST(root);   cout << endl;
        cout << "Pre-order  :"; preorderBST(root);  cout << endl;
        cout << "Post-order :"; postorderBST(root); cout << endl;
        cout << "Minimum    : " << findminBST(root) -> nim << endl;
        cout << "Maksimum   : " << findmaxBST(root) -> nim << endl;
        cout << "Tinggi     : " << heightBST(root) << endl;
        cout << "Jumlah node: " << countnodeBST(root) << endl;
        cout << "Cari NIM   : ";
        cin >> nim;
        cout << (findBST(root, nim) != nullptr ? "Pernah jadi panitia" : "Belum pernah jadi panitia") << endl;
      }
    } else if (pilihan != 0){
      cout << "Menu tidak valid" << endl;
    }

    // tahan hasil di layar sampai pengguna menekan Enter
    if (pilihan != 0){
      cout << endl << "Tekan Enter untuk kembali ke menu...";
      cin.ignore(10000, '\n');
      cin.get();
    }
  }
  return 0;
}