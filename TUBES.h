#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

#define MAKS_SHIFT 4     // beban maksimal per asisten
#define DURASI 120

/*                                     INFOTYPE            */
/*---------------------------------------------------------------------------------------*/
// INFOTYPE SHIFT //
typedef struct infotypeShift {
    string kodeShift;
    string mataKuliah;
    string hari;
    string jam;
    string ruang;
    int kebutuhan;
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
string hurufBesar(string s);
string namaHari(int n);
string namaMatkul(int n);
bool jamValid(string jam);
int waktuMulai(string hari, string jam);

// INSERT DAN SEARCH //
void insertAsprak(ListAsprak &L, adrAsisten p);
bool insertShift(ListShift &S, adrBST &root, infotypeShift x);
void insertBST(adrBST &root, adrBST nodeBaru);
void insertRelasi(adrAsisten A, adrRelasi r);        // insert TERURUT hari & jam
adrAsisten cariAsprak(ListAsprak L, int NIM);
adrShift searchBST(adrBST root, string kodeShift);
adrRelasi cariRelasi(adrAsisten A, adrShift S);

// CHECKING //
bool kuasai(adrAsisten A, string mk);
int hitungShift(adrAsisten A);
int hitungAsisten(ListAsprak L, adrShift S);
bool bentrok(adrAsisten A, adrShift S);
bool ruanganBentrok(ListShift S, infotypeShift x);
bool bebanPenuh(adrAsisten A);
string cekStatus(ListAsprak L, adrAsisten A, adrShift S);

// RELASI //
// I.S. S terdefinisi. F.S. angkatan paling senior di S jadi Koordinator.
void aturKoordinator(ListAsprak L, adrShift S);
// I.S. L, root terdefinisi. F.S. relasi dibuat jika lolos; hasil "BISA"/alasan.
string connectAsistenToShift(ListAsprak &L, adrBST root, long long NIM, string kodeShift);
// I.S. A, S terdefinisi. F.S. relasi A ke S terhapus; false jika tidak ada.
bool hapusRelasi(adrAsisten A, adrShift S);
// I.S. L, root terdefinisi. F.S. asisten lepas dari shift; false jika gagal.
bool lepasAsisten(ListAsprak &L, adrBST root, long long NIM, string kodeShift);
// I.S. asisten ada di shift lama. F.S. pindah ke shift baru, atau tetap jika ditolak.
string gantiShift(ListAsprak &L, adrBST root, long long NIM, string lama, string baru);

// HAPUS //
// I.S. L terdefinisi. F.S. asisten dan relasinya terhapus; false jika tidak ada.
bool hapusAsprak(ListAsprak &L, long long NIM);
// I.S. S, root, L terdefinisi. F.S. shift, relasi, dan node BST terhapus.
bool hapusShift(ListShift &S, adrBST &root, ListAsprak &L, string kodeShift);

// BST //
// I.S. root tidak kosong. F.S. mengembalikan node terkiri.
adrBST minBST(adrBST root);
// I.S. root tidak kosong. F.S. mengembalikan node terkanan.
adrBST maxBST(adrBST root);
// I.S. root terdefinisi. F.S. node berkode tsb terhapus.
void deleteBST(adrBST &root, string kodeShift);
// I.S. root terdefinisi. F.S. kode tampil secara pre/in/post-order.
void preOrder(adrBST root);
void inOrder(adrBST root);
void postOrder(adrBST root);
// I.S. root terdefinisi. F.S. tinggi pohon (jumlah level).
int tinggiBST(adrBST root);
// I.S. root terdefinisi. F.S. jumlah node.
int jumlahNode(adrBST root);

// TAMPIL //
// I.S. A terdefinisi. F.S. data satu asisten tampil.
void tampilAsisten(adrAsisten A);
// I.S. S terdefinisi. F.S. data satu shift tampil (tanpa ganti baris).
void tampilShift(adrShift S);
// I.S. L terdefinisi. F.S. semua asisten beserta shiftnya tampil.
void tampilAsistenDenganShift(ListAsprak L);
// I.S. L, S terdefinisi. F.S. asisten di shift S tampil.
void tampilAsistenDiShift(ListAsprak L, adrShift S);
// I.S. root, L terdefinisi. F.S. semua shift beserta asistennya tampil.
void tampilShiftDenganAsisten(adrBST root, ListAsprak L);
// I.S. A terdefinisi. F.S. tabel status semua shift untuk A tampil (status di awal, ruang posisi ke-2).
void tampilStatusShift(adrBST root, ListAsprak L, adrAsisten A);
// I.S. root, L terdefinisi. F.S. shift dicari lewat BST, asistennya tampil.
void cariShiftDanAsisten(adrBST root, ListAsprak L, string kodeShift);
// I.S. root, L terdefinisi. F.S. shift yang kurang asisten tampil.
void tampilShiftKurang(adrBST root, ListAsprak L);
// I.S. L terdefinisi. F.S. asisten dengan beban paling sedikit tampil.
void tampilBebanMin(ListAsprak L);

// DUMMY //
void isiDummyShift(ListShift &S, adrBST &root);
void isiDummyAsprak(ListAsprak &L);
void isiDummyRelasi(ListAsprak &L, adrBST root);


#endif // TUBES_H_INCLUDED
