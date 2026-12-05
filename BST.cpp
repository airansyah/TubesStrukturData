#include "BST.h"

void createBST(adrNode &root){
    /* I.S. : -
       F.S. : BST root terbentuk dan kosong (root = nullptr) */
    root = nullptr;
}

adrNode allocatenodeBST(string nim, adrmahasiswa m){
    /* I.S. : telah terdefinisi nim dan m menunjuk elemen mahasiswa
       F.S. : mengembalikan alamat node BST baru berkunci nim
            yang menunjuk mahasiswa m, dengan left dan right = nullptr */
    adrNode p = new nodeBst;
    p->mhs = m;
    p->nim = nim;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void deallocateBST(adrNode &p){
    /* I.S. : p menunjuk node BST yang sudah dilepas dari pohon
       F.S. : memori node dibebaskan dan p bernilai nullptr */
    delete p;
    p = nullptr;
}

void insertBST(adrNode &root, adrNode p){
    /* I.S. : telah terdefinisi root, root mungkin kosong dan p menunjuk node baru
       F.S. : p masuk ke posisi yang sesuai dengan NIM-nya;
            jika NIM sudah ada, ditampilkan pesan dan pohon tidak berubah */
    if (root == nullptr){
        root = p;
    } else if (root->nim > p->nim){
        insertBST(root->left,p);
    } else if (root->nim < p->nim){
        insertBST(root->right, p);
    } else {
        cout << "\nDuplicate Node\n";
    }
}

adrNode findBST(adrNode root, string nim){
    /* I.S. : telah terdefinisi root dan nim
       F.S. : mengembalikan alamat node dengan nim yang dicari
            atau nullptr jika tidak ditemukan */
    if (root == nullptr){
        return nullptr;
    } else if (root->nim > nim){
        return findBST(root->left,nim);
    } else if (root->nim < nim){
        return findBST(root->right,nim);
    }
    return root;
}

adrNode findminBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : mengembalikan node dengan NIM terkecil
            atau nullptr jika pohon kosong */
    if (root == nullptr || root->left == nullptr){
        return root;
    }
    return findminBST(root->left);
}

adrNode findmaxBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : mengembalikan node dengan NIM terbesar
            atau nullptr jika pohon kosong */
    if (root == nullptr || root->right == nullptr){
        return root;
    }
    return findmaxBST(root->right);
}

adrNode deleteBST(adrNode root, string nim){
    /* I.S. : telah terdefinisi root dan nim
       F.S. : node dengan nim tersebut terhapus (kasus daun, satu anak,
            atau dua anak) dan mengembalikan root yang baru; jika tidak ditemukan, pohon tidak berubah */
    if (root == nullptr){
        return nullptr;
    } else if (nim < root->nim){
        root->left = deleteBST(root->left, nim);
    } else if (nim > root->nim){
        root->right = deleteBST(root->right, nim);
    } else if (root->left == nullptr){          
        adrNode temp = root->right;
        deallocateBST(root);
        root = temp;
    } else if (root->right == nullptr){         
        adrNode temp = root->left;
        deallocateBST(root);
        root = temp;
    } else {                                    
        adrNode temp = findminBST(root->right);
        root->nim = temp->nim;
        root->mhs = temp->mhs;
        root->right = deleteBST(root->right, temp->nim);
    }
    return root;
}

void inorderBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : NIM tampil dengan urutan in-order (kiri, akar, kanan) */
    if (root != nullptr){
        inorderBST(root->left);
        cout << " " << root->nim;
        inorderBST(root->right);
    }
}

void preorderBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : NIM tampil dengan urutan pre-order (akar, kiri, kanan) */
    if (root != nullptr){
        cout << " " << root->nim;
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

void postorderBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : NIM tampil dengan urutan post-order (kiri, kanan, akar) */
    if (root != nullptr){
        postorderBST(root->left);
        postorderBST(root->right);
        cout << " " << root->nim;

    }
}

int heightBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : mengembalikan tinggi pohon (0 jika pohon kosong) */
    if (root == nullptr){
        return 0;
    }
    return 1 + max(heightBST(root->left), heightBST(root->right));
}

int countnodeBST(adrNode root){
    /* I.S. : telah terdefinisi root, root mungkin kosong
       F.S. : mengembalikan jumlah node di dalam pohon */
    if (root == nullptr){
        return 0;
    } else {
        return 1 + countnodeBST(root->left) + countnodeBST(root->right);
    }
}