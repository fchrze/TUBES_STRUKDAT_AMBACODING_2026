#include <iostream>
#include "TUBES.h"
using namespace std;

#include "TUBES.h"
#include <iostream>
using namespace std;

// CREATE CREATE MANJAA //
void createListAsisten(ListAsprak L) {
    L.first = nullptr;
}
void createListShift(ListShift S) {
    S.first == nullptr;
    S.last == nullptr;
}
void createBST(adrBST &root) {
    root = nullptr;
}

// ALLOCATE ALLOCATE ALOKASI //
infotypeShift buatShift(string kode, string mk, string hari, string jam, string ruang, int available) {
    infotypeShift x;
    x->kodeShift = kode;
    x->mataKuliah = mk;
    x->hari = hari;
    x->jam = jam;
    x->ruang= ruang;
    x->available= available;
    return x;
}

infotypeAsisten buatAsprak(int NIM, string nama, int angkatan, string mk1, string mk2, string mk3, string mk4) {
    infotypeAsisten x;
    x->NIM = NIM;
    x->nama = nama;
    x->angkatan = angkatan;
    x->MK1 = mk1;
    x->MK2 = mk2;
    x->MK3 = mk3;
    x->MK4 = mk4;
    return x;
}
adrAsisten allocateAsprak(infotypeAsisten info) {
    adrAsisten p;
    p = new elmAsisten;
    p->next = nullptr;
    p->firstClass = nullptr;
    p->info.nama = info.nama;
    p->info.angkatan = info.angkatan;
    p->info.NIM = info.NIM;
    p->info.MK1 = p->info.MK2 = p->info.MK3 = p->info.MK4 = "-";
    return p;
}
adrShift allocateShift(infotypeShift x) {
    adrShift p = new elmShift;
    p->info = x;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}
adrRelasi allocateRelasi(adrShift s, string peran) {
    adrRelasi r = new elmRelasi;
    r->peran = peran;
    r->toShift = s;
    r->next = nullptr;
    return r;
}
adrBST allocateBST(adrShift s) {
    adrBST b = new NodeBST;
    b->kodeShift = s->info.kodeShift;
    b->refShift = s;
    b->left = nullptr;
    b->right = nullptr;
    return b;
}

// INSERT INSERT ASIK //
void insertAsprak(ListAsprak &L, adrAsisten p) {
    p->next = L.first;
    L.first = p;
}
void insertBST(adrBST &root, adrBST nodeBaru) {
    if (root == nullptr) {
        root = nodeBaru;
    } else if (nodeBaru->kodeShift < root->kodeShift) {
        insertBST(root->left, nodeBaru);
    } else if (nodeBaru->kodeShift > root->kodeShift) {
        insertBST(root->right, nodeBaru);
    }
}
void insertShift(ListShift &S, adrBST &root, infotypeShift x) {
    adrShift p;
    p = allocateShift(x);
    if (S.first == nullptr) {
        S.first = p;
        S.last = p;
    } else {
        p->next = S.first;
        S.first->prev = p;
        S.first = p;
    }
    insertBST(root, allocateBST(p));
}

// FIND FIND SEARCHING SEARCHING //
adrAsisten cariAsprak(ListAsprak L, int NIM) {
    adrAsisten p;
    p = L.first;
    while (p != nullptr) {
        if (p->info.NIM == NIM) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
adrShift searchBST(adrBST root, string kodeShift) {
    if (root == nullptr) {
        return nullptr;
    }
    if (kodeShift == kodeShift) {
        return root->refShift;
    }
    if (kodeShift < root->kodeShift) {
        return searchBST(root->left, kodeShift);
    }
    return searchBST(root->right, kodeShift);
}

// CONNECT ASPRAK KE SHIFT //
void connectAsistenToShift(ListAsprak &L, adrBST root, int NIM, string kodeShift) {
    adrAsisten p_asprak;
    adrShift p_shift;
    p_asprak = cariAsprak(L, NIM);
    p_shift = searchBST(root, kodeShift);

    if (p_asprak == nullptr || p_shift == nullptr) return;
    if (p_shift->info.available <= 0) return;

    // MENYAMBUNGKAN NODE RELASI KE SUB-LIST ASISTEN PRAKTIKUM //
    adrRelasi rBaru;
    rBaru = allocateRelasi(p_shift, "Anggota");
    rBaru->next = p_asprak->firstClass;
    p_asprak->firstClass = rBaru;

    p_shift->info.available--; // AVAILABLE BERKURANG SATU SETIAP MASUK SATU //

    // MENENTUKAN ANGKATAN PALING TUA UNTUK DI SET KOORDINATOR NANTINYA //
    int angkatanTertua = 9999;
    adrAsisten scan;
    scan = L.first;
    while (scan != nullptr) {
        r = scan->firstClass;
        while (r != nullptr) {
            if (r->toShift == p_shift && scan->info.angkatan < angkatanTertua) {
                angkatanTertua = scan->info.angkatan;
            }
            r = r->next;
        }
        scan = scan->next;
    }

    // SET PERAN KOORDINATOR UNTUK YANG PALING SENIOR ANGKATANNYA, SISANYA ANGGOTA //
    scan = L.first;
    while (scan != nullptr) {
        adrRelasi r;
        r = scan->firstClass;
        while (r != nullptr) {
            if (r->toShift == p_shift) {
                r->peran = (scan->info.angkatan == angkatanTertua) ? "Koordinator" : "Anggota";
            }
            r = r->next;
        }
        scan = scan->next;
    }
}

void isiDummyShift(ListShift &S, adrBST &root) {
    insertShift(S, root, buatShift("S01", "Algoritma", "Senin", "07:00", "LabA", 4));
    insertShift(S, root, buatShift("S02", "Algoritma", "Senin", "09:00", "LabA", 4));
    insertShift(S, root, buatShift("S03", "Struktur Data", "Senin", "07:00", "LabB", 5));
    insertShift(S, root, buatShift("S04", "Struktur Data", "Selasa", "09:00", "LabB", 4));
    insertShift(S, root, buatShift("S05", "Basis Data", "Selasa", "07:00", "LabC", 5));
    insertShift(S, root, buatShift("S06", "Basis Data", "Rabu", "09:00", "LabC", 4));
    insertShift(S, root, buatShift("S07", "Sistem Operasi", "Rabu", "07:00", "LabA", 5));
    insertShift(S, root, buatShift("S08", "Jaringan Komputer", "Kamis", "09:00", "LabB", 4));
    insertShift(S, root, buatShift("S09", "Algoritma", "Kamis", "07:00", "LabC", 5));
    insertShift(S, root, buatShift("S10", "Basis Data", "Jumat", "09:00", "LabA", 5));
    insertShift(S, root, buatShift("S11", "Sistem Operasi", "Jumat", "07:00", "LabB", 4));
    insertShift(S, root, buatShift("S12", "Jaringan Komputer", "Rabu", "13:00", "LabC", 4));
}
void isiDummyAsprak(ListAsprak &L) {
    inputAsprak(L, allocateAsprak(buatAsisten(10301, "Rafi Pratama", 2023, "Algoritma", "Struktur Data")));
    inputAsprak(L, allocateAsprak(buatAsisten(10302, "Nadia Putri", 2024, "Struktur Data", "Basis Data")));
    inputAsprak(L, allocateAsprak(buatAsisten(10303, "Dimas Saputra", 2023, "Sistem Operasi", "Jaringan Komputer")));
    inputAsprak(L, allocateAsprak(buatAsisten(10304, "Aulia Rahma", 2024, "Algoritma", "Basis Data")));
    inputAsprak(L, allocateAsprak(buatAsisten(10305, "Fajar Nugroho", 2025, "Jaringan Komputer", "Algoritma")));
}
void isiDummyRelasi(ListAsprak &L, adrBST root) {
    // SHIFT STRUKDAT BARU DIISI OLEH RAFI PRATAMA (KOOR) DAN NADIA (ANGGOTA) //
    connectAsistenShift(L, root, 10301, "S03");
    connectAsistenShift(L, root, 10302, "S03");

    // SHIFT ALGORITMA BARU DIISI OLEH RAFI PRATAMA (KOOR) DAN AULIA RAHMA (ANGGOTA) //
    connectAsistenShift(L, root, 10301, "S01");
    connectAsistenShift(L, root, 10304, "S01");

    // SHIFT BASIS DATA BARU DIISI OLEH NADIA DAN AULIA RAHMA //
    connectAsistenShift(L, root, 10302, "S05");
    connectAsistenShift(L, root, 10304, "S05");

    // SHIFT SISOP DAN JARKOM BARU DIISI OLEH DIMAS //
    connectAsistenShift(L, root, 10303, "S07");
    connectAsistenShift(L, root, 10303, "S08");

    /* NOTE: SENGAJA BIARIN FAJAR GADA SAMSEK UNTUK MENGECEK
    DIA BEBAN SHIFT PALING RINGAN */
}
