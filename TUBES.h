#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
using namespace std;


/*                                     INFOTYPE            */
/*---------------------------------------------------------------------------------------*/
// INFOTYPE SHIFT //
typedef struct infotypeShift {
    string kodeShift;
    string mataKuliah;
    string hari;
    string jam;
    string ruang;
    int available;
};
// INFOTYPE ASPRAK //
typedef struct infotypeAsisten {
    int NIM;
    string nama;
    int angkatan;
    string MK1, MK2, MK3, MK4;
};
/*                                   ELEMEN NODE            */
/*---------------------------------------------------------------------------------------*/
// ELEMEN SHIFT //
typedef struct elmShift *adrShift;
typedef struct elmShift {
    infotypeShift info;
    adrShift next;
    adrShift prev;
};
// ELEMEN RELASI //
typedef struct elmRelasi *adrRelasi;
typedef struct elmRelasi {
    string peran;
    adrShift toShift;
    adrRelasi next;
};
// ELEMEN ASPRAK //
typedef struct elmAsisten *adrAsisten;
typedef struct elmAsisten {
    infotypeAsisten info;
    adrRelasi firstClass;
    adrAsisten next;
};
/*                                     LIST            */
/*---------------------------------------------------------------------------------------*/
// LIST ASPRAK //
typedef struct ListAsprak {
    adrAsisten first;
};
// LIST SHIFT //
typedef struct ListShift {
    adrShift first;
    adrShift last;
};
// NODE BST //
typedef struct NodeBST *adrBST;
struct NodeBST {
    string kodeShift;
    adrShift refShift;
    adrBST left;
    adrBST right;
};

/*                               FUNCTION N PROCEDURE            */
/*---------------------------------------------------------------------------------------*/
// SUBPROGRAM SIMPLE //
void createListShift(ListShift &S);
void createListAsisten(ListAsprak &L);
void createBST(adrBST &root);

// ALLOCATE DAN SUBPROGRAM PEMBANTU //
infotypeShift buatShift(string kode, string mk, string hari, string jam, string ruang, int kebutuhan);
infotypeAsisten buatAsprak(int NIM, string nama, int angkatan, string mk1, string mk2, string mk3, string mk4);
adrAsisten allocateAsprak(infotypeAsisten info);
void allocateMK(adrAsisten p, string mataKuliah);
adrShift allocateShift(infotypeShift x);
adrRelasi allocateRelasi(adrShift S, string peran);
adrBST allocateBST(adrShift S);

// INSERT DAN SEARCH //
void insertAsprak(ListAsprak &L, adrAsisten p);
void insertShift(ListShift &S, adrBST &root, infotypeShift x);
void insertBST(adrBST &root, adrBST nodeBaru);
adrAsisten cariAsprak(ListAsprak L, int NIM);
adrShift searchBST(adrBST root, string kodeShift);

// CHECKING FUNCTION //
void isEmptyAsprak(ListAsprak L);
bool checkHari(ListShift S);
bool checkJam(ListShift S);
bool chechRuangan(ListShift S);

// RELASI DAN DUMMY //
void connectAsistenToShift(ListAsprak &L, adrBST root, int NIM, string kodeShift);
void isiDummyShift(ListShift &S);
void isiDummyAsprak(ListAsprak &L);
void isiDummyRelasi(ListAsprak &L, adrBST root);


#endif // TUBES_H_INCLUDED
