#include "BST.h"
void createBST(adrNode &root){
    root = nullptr;
}
adrNode allocatenodeBST(string nim, adrmahasiswa m){
    adrNode p = new nodeBst;
    p->mhs = m;
    p->nim = nim;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}
void deallocateBST(adrNode &p){
    delete p;
    p = nullptr;
}
void insertBST(adrNode &root, adrNode p){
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
    if (root == nullptr || root->left == nullptr){
        return root;
    }
    return findminBST(root->left);
}
adrNode findmaxBST(adrNode root){
    if (root == nullptr || root->right == nullptr){
        return root;
    }
    return findmaxBST(root->right);
}
adrNode deleteBST(adrNode root, string nim){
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
    if (root != nullptr){
        inorderBST(root->left);
        cout << " " << root->nim;
        inorderBST(root->right);
    }
}
void preorderBST(adrNode root){
    if (root != nullptr){
        cout << " " << root->nim;
        preorderBST(root->left);
        preorderBST(root->right);
    }
}
void postorderBST(adrNode root){
    if (root != nullptr){
        postorderBST(root->left);
        postorderBST(root->right);
        cout << " " << root->nim;

    }
}
int heightBST(adrNode root){
    if (root == nullptr){
        return 0;
    }
    return 1 + max(heightBST(root->left), heightBST(root->right));
}
int countnodeBST(adrNode root){
    if (root == nullptr){
        return 0;
    } else {
        return 1 + countnodeBST(root->left) + countnodeBST(root->right);
    }
}
