#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include "tubes.h"
typedef struct nodeBst *adrNode;
struct nodeBst{
    string nim;
    adrmahasiswa mhs;
    adrNode left,right;
};
void createBST(adrNode &root);
adrNode allocatenodeBST(string nim, adrmahasiswa m);
void insertBST(adrNode &root, adrNode p);
adrNode findBST(adrNode root, string nim);
adrNode findminBST(adrNode root);
adrNode findmaxBST(adrNode root);
adrNode deleteBST(adrNode root, string nim);
void inorderBST(adrNode root);
void preorderBST(adrNode root);
void postorderBST(adrNode root);
int heightBST(adrNode root);
int countnodeBST(adrNode root);

#endif // BST_H_INCLUDED
