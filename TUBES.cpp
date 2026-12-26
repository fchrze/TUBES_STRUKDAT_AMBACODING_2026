#include <iostream>
#include "TUBES.h"
using namespace std;

// CREATE CREATE MANJAA //
void createListAsisten(ListAsprak &L) {
    L.first = nullptr;
}
void createListShift(ListShift &S) {
    S.first = nullptr;
    S.last = nullptr;
}
void createBST(adrBST &root) {
    root = nullptr;
}

// ALLOCATE ALLOCATE ALOKASI //
infotypeShift buatShift(string kode, string mk, string hari, string jam, string ruang, int kebutuhann) {
    infotypeShift x;
    x.kodeShift = kode;
    x.mataKuliah = mk;
    x.hari = hari;
    x.jam = jam;
    x.ruang = ruang;
    x.kebutuhan = kebutuhann;
    return x;
}

infotypeAsisten buatAsprak(int NIM, string nama, int angkatan, string mk1, string mk2, string mk3, string mk4) {
    infotypeAsisten x;
    x.NIM = NIM;
    x.nama = nama;
    x.angkatan = angkatan;
    x.MK1 = mk1;
    x.MK2 = mk2;
    x.MK3 = mk3;
    x.MK4 = mk4;
    return x;
}
adrAsisten allocateAsprak(infotypeAsisten info) {
    adrAsisten p = new elmAsisten;
    p->info = info;
    p->firstClass = nullptr;
    p->next = nullptr;
    return p;
}
void allocateMK(adrAsisten p, string mataKuliah) {
    if (!kuasai(p, mataKuliah)) {
        if (p->info.MK1 == "-") {
            p->info.MK1 = mataKuliah;
        } else if (p->info.MK2 == "-") {
            p->info.MK2 = mataKuliah;
        } else if (p->info.MK3 == "-") {
            p->info.MK3 = mataKuliah;
        } else if (p->info.MK4 == "-") {
            p->info.MK4 = mataKuliah;
        }
    }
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
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrAsisten q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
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
bool insertShift(ListShift &S, adrBST &root, infotypeShift x) {
    bool baru = searchBST(root, x.kodeShift) == nullptr;
    if (baru) {
        adrShift p = allocateShift(x);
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
    return baru;
}
void insertRelasi(adrAsisten A, adrRelasi r) {        // insert TERURUT hari & jam
    adrRelasi q = A->firstClass;
    adrRelasi prec = nullptr;
    int waktu = waktuMulai(r->toShift->info.hari, r->toShift->info.jam);
    while (q != nullptr && waktuMulai(q->toShift->info.hari, q->toShift->info.jam) < waktu) {
        prec = q;
        q = q->next;
    }
    r->next = q;
    if (prec == nullptr) {
        A->firstClass = r;
    } else {
        prec->next = r;
    }
}
//PEMBANTU GUWECHHH//
string hurufBesar(string s) {
    for (int i = 0; i < (int) s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
    return s;
}
string namaHari(int n) {
    string hasil = "-";
    if (n == 1) hasil = "Senin";
    else if (n == 2) hasil = "Selasa";
    else if (n == 3) hasil = "Rabu";
    else if (n == 4) hasil = "Kamis";
    else if (n == 5) hasil = "Jumat";
    return hasil;
}
string namaMatkul(int n) {
    string hasil = "-";
    if (n == 1) hasil = "Algoritma";
    else if (n == 2) hasil = "Struktur Data";
    else if (n == 3) hasil = "Basis Data";
    else if (n == 4) hasil = "Sistem Operasi";
    else if (n == 5) hasil = "Jaringan Komputer";
    return hasil;
}
bool jamValid(string jam) {
    bool valid = jam.length() == 5 && jam[2] == ':';
    if (valid) {
        valid = jam[0] >= '0' && jam[0] <= '2' && jam[1] >= '0' && jam[1] <= '9'
             && jam[3] >= '0' && jam[3] <= '5' && jam[4] >= '0' && jam[4] <= '9'
             && (jam[0] < '2' || jam[1] <= '3');
    }
    return valid;
}
int waktuMulai(string hari, string jam) {
    int h = 1;
    while (h <= 5 && namaHari(h) != hari) {
        h++;
    }
    int menit = ((jam[0] - '0') * 10 + (jam[1] - '0')) * 60
              + (jam[3] - '0') * 10 + (jam[4] - '0');
    return h * 1440 + menit;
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
    if (root->kodeShift == kodeShift) {
        return root->refShift;
    }
    if (kodeShift < root->kodeShift) {
        return searchBST(root->left, kodeShift);
    }
    return searchBST(root->right, kodeShift);
}
adrRelasi cariRelasi(adrAsisten A, adrShift S) {
    adrRelasi r = A->firstClass;
    while (r != nullptr && r->toShift != S) {
        r = r->next;
    }
    return r;
}

// CEK CEK DULU BOSKYUUU//
bool kuasai(adrAsisten A, string mk) {
    return A->info.MK1 == mk || A->info.MK2 == mk || A->info.MK3 == mk || A->info.MK4 == mk;
}
int hitungShift(adrAsisten A) {
    int n = 0;
    adrRelasi r = A->firstClass;
    while (r != nullptr) {
        n++;
        r = r->next;
    }
    return n;
}
int hitungAsisten(ListAsprak L, adrShift S) {
    int n = 0;
    adrAsisten p = L.first;
    while (p != nullptr) {
        if (cariRelasi(p, S) != nullptr) {
            n++;
        }
        p = p->next;
    }
    return n;
}
bool bentrok(adrAsisten A, adrShift S) {
    bool hasil = false;
    int waktu = waktuMulai(S->info.hari, S->info.jam);
    adrRelasi r = A->firstClass;
    while (r != nullptr && !hasil) {
        int selisih = waktuMulai(r->toShift->info.hari, r->toShift->info.jam) - waktu;
        hasil = selisih < DURASI && selisih > -DURASI;
        r = r->next;
    }
    return hasil;
}
bool ruanganBentrok(ListShift S, infotypeShift x) {
    bool hasil = false;
    adrShift p = S.first;
    while (p != nullptr && !hasil) {
        int selisih = waktuMulai(p->info.hari, p->info.jam) - waktuMulai(x.hari, x.jam);
        hasil = hurufBesar(p->info.ruang) == hurufBesar(x.ruang)
             && selisih < DURASI && selisih > -DURASI;
        p = p->next;
    }
    return hasil;
}
bool bebanPenuh(adrAsisten A) {                        // fungsi khusus 2
    return hitungShift(A) >= MAKS_SHIFT;
}
string cekStatus(ListAsprak L, adrAsisten A, adrShift S) {
    string status = "BISA";
    if (cariRelasi(A, S) != nullptr) {
        status = "Diambil";
    } else if (bebanPenuh(A)) {
        status = "Maks 4";
    } else if (!kuasai(A, S->info.mataKuliah)) {
        status = "Tdk kuasai";
    } else if (hitungAsisten(L, S) >= S->info.kebutuhan) {
        status = "Penuh";
    } else if (bentrok(A, S)) {
        status = "Bentrok";
    }
    return status;
}

// RELASI //
void aturKoordinator(ListAsprak L, adrShift S) {
    adrAsisten senior = nullptr;
    adrAsisten p = L.first;
    while (p != nullptr) {
        if (cariRelasi(p, S) != nullptr
                && (senior == nullptr || p->info.angkatan < senior->info.angkatan)) {
            senior = p;
        }
        p = p->next;
    }
    p = L.first;
    while (p != nullptr) {
        adrRelasi r = cariRelasi(p, S);
        if (r != nullptr) {
            r->peran = (p == senior) ? "Koordinator" : "Anggota";
        }
        p = p->next;
    }
}
string connectAsistenToShift(ListAsprak &L, adrBST root, long long NIM, string kodeShift) {   // fungsi khusus 1
    adrAsisten A = cariAsprak(L, NIM);
    adrShift S = searchBST(root, kodeShift);
    string hasil = "NIM / kode shift tidak ditemukan";
    if (A != nullptr && S != nullptr) {
        hasil = cekStatus(L, A, S);
        if (hasil == "BISA") {
            insertRelasi(A, allocateRelasi(S, "Anggota"));
            aturKoordinator(L, S);
        }
    }
    return hasil;
}
bool hapusRelasi(adrAsisten A, adrShift S) {
    adrRelasi r = A->firstClass;
    adrRelasi prec = nullptr;
    while (r != nullptr && r->toShift != S) {
        prec = r;
        r = r->next;
    }
    bool ada = r != nullptr;
    if (ada) {
        if (prec == nullptr) {
            A->firstClass = r->next;
        } else {
            prec->next = r->next;
        }
        delete r;
    }
    return ada;
}
bool lepasAsisten(ListAsprak &L, adrBST root, long long NIM, string kodeShift) {
    adrAsisten A = cariAsprak(L, NIM);
    adrShift S = searchBST(root, kodeShift);
    bool berhasil = false;
    if (A != nullptr && S != nullptr) {
        berhasil = hapusRelasi(A, S);
        aturKoordinator(L, S);
    }
    return berhasil;
}
string gantiShift(ListAsprak &L, adrBST root, long long NIM, string lama, string baru) {
    string hasil = "Asisten tidak ada di shift lama";
    if (lepasAsisten(L, root, NIM, lama)) {
        hasil = connectAsistenToShift(L, root, NIM, baru);
        if (hasil != "BISA") {
            connectAsistenToShift(L, root, NIM, lama);   // kembalikan
        }
    }
    return hasil;
}

// PROGRAM HAPUS HAPUS //
bool hapusAsprak(ListAsprak &L, long long NIM) {
    adrAsisten p = L.first;
    adrAsisten prec = nullptr;
    while (p != nullptr && p->info.NIM != NIM) {
        prec = p;
        p = p->next;
    }
    bool ada = p != nullptr;
    if (ada) {
        while (p->firstClass != nullptr) {
            adrShift S = p->firstClass->toShift;
            hapusRelasi(p, S);
            aturKoordinator(L, S);
        }
        if (prec == nullptr) {
            L.first = p->next;
        } else {
            prec->next = p->next;
        }
        delete p;
    }
    return ada;
}
bool hapusShift(ListShift &S, adrBST &root, ListAsprak &L, string kodeShift) {
    adrShift p = searchBST(root, kodeShift);
    bool ada = p != nullptr;
    if (ada) {
        adrAsisten A = L.first;
        while (A != nullptr) {              // 1. hapus relasinya
            hapusRelasi(A, p);
            A = A->next;
        }
        deleteBST(root, kodeShift);         // 2. hapus node BST
        if (p->prev == nullptr) {           // 3. hapus elemen list
            S.first = p->next;
        } else {
            p->prev->next = p->next;
        }
        if (p->next == nullptr) {
            S.last = p->prev;
        } else {
            p->next->prev = p->prev;
        }
        delete p;
    }
    return ada;
}

// BST //
adrBST minBST(adrBST root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}
adrBST maxBST(adrBST root) {
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}
void deleteBST(adrBST &root, string kodeShift) {
    if (root != nullptr) {
        if (kodeShift < root->kodeShift) {
            deleteBST(root->left, kodeShift);
        } else if (kodeShift > root->kodeShift) {
            deleteBST(root->right, kodeShift);
        } else if (root->left != nullptr && root->right != nullptr) {   // dua anak
            adrBST ganti = minBST(root->right);
            root->kodeShift = ganti->kodeShift;
            root->refShift = ganti->refShift;
            deleteBST(root->right, root->kodeShift);
        } else {                                                        // daun / satu anak
            adrBST hapus = root;
            root = (root->left != nullptr) ? root->left : root->right;
            delete hapus;
        }
    }
}
void preOrder(adrBST root) {
    if (root != nullptr) {
        cout << root->kodeShift << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}
void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->kodeShift << " ";
        inOrder(root->right);
    }
}
void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->kodeShift << " ";
    }
}
int tinggiBST(adrBST root) {
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        tinggi = 1 + (kiri > kanan ? kiri : kanan);
    }
    return tinggi;
}
int jumlahNode(adrBST root) {
    int n = 0;
    if (root != nullptr) {
        n = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return n;
}

// TAMPIL TAMPIL //
void tampilAsisten(adrAsisten A) {
    cout << A->info.NIM << " | " << A->info.nama << " | " << A->info.angkatan
         << " | " << hitungShift(A) << "/" << MAKS_SHIFT << " shift\n";
    cout << "   MK: " << A->info.MK1;
    if (A->info.MK2 != "-") cout << ", " << A->info.MK2;
    if (A->info.MK3 != "-") cout << ", " << A->info.MK3;
    if (A->info.MK4 != "-") cout << ", " << A->info.MK4;
    cout << "\n";
}
void tampilShift(adrShift S) {
    cout << S->info.kodeShift << " | " << S->info.mataKuliah << " | " << S->info.hari
         << " " << S->info.jam << " | " << S->info.ruang;
}
void tampilAsistenDenganShift(ListAsprak L) {
    adrAsisten p = L.first;
    if (p == nullptr) {
        cout << "Belum ada asisten\n\n";
    }
    while (p != nullptr) {
        tampilAsisten(p);
        adrRelasi r = p->firstClass;
        if (r == nullptr) {
            cout << "   (Belum ada jadwal)\n";
        } else {
            while (r != nullptr) {
                cout << "   - ";
                tampilShift(r->toShift);
                cout << " (" << r->peran << ")\n";
                r = r->next;
            }
        }
        cout << "\n";
        p = p->next;
    }
}
void tampilAsistenDiShift(ListAsprak L, adrShift S) {
    adrAsisten p = L.first;
    bool ada = false;
    while (p != nullptr) {
        adrRelasi r = cariRelasi(p, S);
        if (r != nullptr) {
            cout << "   - " << p->info.nama << " (" << r->peran << ")\n";
            ada = true;
        }
        p = p->next;
    }
    if (!ada) {
        cout << "   (Belum ada asisten)\n";
    }
}
void tampilShiftDenganAsisten(adrBST root, ListAsprak L) {
    if (root != nullptr) {
        tampilShiftDenganAsisten(root->left, L);
        tampilShift(root->refShift);
        cout << " | " << hitungAsisten(L, root->refShift) << "/"
             << root->refShift->info.kebutuhan << "\n";
        tampilAsistenDiShift(L, root->refShift);
        cout << "\n";
        tampilShiftDenganAsisten(root->right, L);
    }
}
void tampilStatusShift(adrBST root, ListAsprak L, adrAsisten A) {
    if (root != nullptr) {
        tampilStatusShift(root->left, L, A);
        adrShift s = root->refShift;
        string st = cekStatus(L, A, s);
        while ((int)st.length() < 10) {
            st += " ";
        }
        string rg = s->info.ruang;
        while ((int)rg.length() < 5) {
            rg += " ";
        }
        cout << st << " | " << rg
             << " | " << s->info.kodeShift
             << " | " << s->info.mataKuliah
             << " | " << s->info.hari << " " << s->info.jam
             << " | " << hitungAsisten(L, s) << "/" << s->info.kebutuhan
             << "\n";
        tampilStatusShift(root->right, L, A);
    }
}
void cariShiftDanAsisten(adrBST root, ListAsprak L, string kodeShift) {   // fungsi khusus 3
    adrShift S = searchBST(root, kodeShift);
    cout << "\n";
    if (S == nullptr) {
        cout << "| ! Shift tidak ditemukan\n";
    } else {
        tampilShift(S);
        cout << "\nJumlah asisten: " << hitungAsisten(L, S) << "/" << S->info.kebutuhan << "\n\n";
        cout << "Asisten bertugas:\n";
        tampilAsistenDiShift(L, S);
    }
}
void tampilShiftKurang(adrBST root, ListAsprak L) {                       // fungsi khusus 4a
    if (root != nullptr) {
        tampilShiftKurang(root->left, L);
        int kurang = root->refShift->info.kebutuhan - hitungAsisten(L, root->refShift);
        if (kurang > 0) {
            tampilShift(root->refShift);
            cout << " | kurang " << kurang << "\n\n";
        }
        tampilShiftKurang(root->right, L);
    }
}
void tampilBebanMin(ListAsprak L) {                                       // fungsi khusus 4b
    if (L.first == nullptr) {
        cout << "Belum ada asisten\n\n";
    } else {
        int minimal = hitungShift(L.first);
        adrAsisten p = L.first->next;
        while (p != nullptr) {
            if (hitungShift(p) < minimal) minimal = hitungShift(p);
            p = p->next;
        }
        p = L.first;
        while (p != nullptr) {
            if (hitungShift(p) == minimal) {
                tampilAsisten(p);
                cout << "\n";
            }
            p = p->next;
        }
    }
}
// DUMMY //
void isiDummyShift(ListShift &S, adrBST &root) {
    // urutan sengaja diacak supaya BST tidak miring
    insertShift(S, root, buatShift("S06", "Basis Data", "Rabu", "09:00", "LabC", 2));
    insertShift(S, root, buatShift("S03", "Struktur Data", "Senin", "07:00", "LabB", 2));
    insertShift(S, root, buatShift("S09", "Algoritma", "Kamis", "07:00", "LabC", 2));
    insertShift(S, root, buatShift("S02", "Algoritma", "Senin", "09:00", "LabA", 2));
    insertShift(S, root, buatShift("S05", "Basis Data", "Selasa", "07:00", "LabC", 3));
    insertShift(S, root, buatShift("S08", "Jaringan Komputer", "Kamis", "09:00", "LabB", 2));
    insertShift(S, root, buatShift("S11", "Sistem Operasi", "Jumat", "07:00", "LabB", 2));
    insertShift(S, root, buatShift("S01", "Algoritma", "Senin", "07:00", "LabA", 2));
    insertShift(S, root, buatShift("S04", "Struktur Data", "Selasa", "09:00", "LabB", 2));
    insertShift(S, root, buatShift("S07", "Sistem Operasi", "Rabu", "07:00", "LabA", 2));
    insertShift(S, root, buatShift("S10", "Basis Data", "Jumat", "09:00", "LabA", 2));
    insertShift(S, root, buatShift("S12", "Jaringan Komputer", "Rabu", "13:00", "LabC", 2));
}
void isiDummyAsprak(ListAsprak &L) {
    insertAsprak(L, allocateAsprak(buatAsprak(10301, "Rafi Pratama", 2023, "Algoritma", "Struktur Data", "-", "-")));
    insertAsprak(L, allocateAsprak(buatAsprak(10302, "Nadia Putri", 2024, "Struktur Data", "Basis Data", "-", "-")));
    insertAsprak(L, allocateAsprak(buatAsprak(10303, "Dimas Saputra", 2023, "Sistem Operasi", "Jaringan Komputer", "-", "-")));
    insertAsprak(L, allocateAsprak(buatAsprak(10304, "Aulia Rahma", 2024, "Algoritma", "Basis Data", "-", "-")));
    insertAsprak(L, allocateAsprak(buatAsprak(10305, "Fajar Nugroho", 2025, "Jaringan Komputer", "Algoritma", "-", "-")));
}
void isiDummyRelasi(ListAsprak &L, adrBST root) {
    connectAsistenToShift(L, root, 10301, "S03");
    connectAsistenToShift(L, root, 10302, "S03");
    connectAsistenToShift(L, root, 10301, "S02");   // S01 bentrok dengan S03
    connectAsistenToShift(L, root, 10304, "S02");
    connectAsistenToShift(L, root, 10302, "S05");
    connectAsistenToShift(L, root, 10304, "S05");
    // Dimas 4 shift -> untuk tes batas maksimal
    connectAsistenToShift(L, root, 10303, "S07");
    connectAsistenToShift(L, root, 10303, "S08");
    connectAsistenToShift(L, root, 10303, "S11");
    connectAsistenToShift(L, root, 10303, "S12");
    /* Fajar sengaja belum punya shift, untuk cek beban paling ringan */
}
