#include <iostream>
#include "TUBES.h"
using namespace std;

// NAMPILIN PESAN DAN BACA INPUT BIAR TETEP AMAN //
int bacaAngka(string pesan) {
    long long x = -1;
    cout << pesan;
    if (!(cin >> x)) {
        x = cin.eof() ? 0 : -1;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return x;
}
// UNTUK AUTO CAPITAL STRING //
string bacaKode(string pesan) {
    string s;
    cout << pesan;
    cin >> s;
    return hurufBesar(s);
}

void inputAsprak(ListAsprak &L) {
    cout << "\n\n             INPUT ASISTEN PRAKTIKUM\n";
    cout << "|-----------------------------------------------|\n\n";
    long long NIM = bacaAngka("| > NIM: ");
    if (NIM <= 0 || cariAsprak(L, NIM) != nullptr) {
        cout << "\n| ! NIM tidak valid atau sudah terdaftar\n";
    } else {
        string nama;
        cout << "| > Nama: ";
        getline(cin >> ws, nama);
        int angkatan = bacaAngka("| > Angkatan: ");
        if (angkatan < 2000) {
            cout << "\n| ! Angkatan tidak valid\n";
        } else {
            adrAsisten p = allocateAsprak(buatAsprak(NIM, nama, angkatan, "-", "-", "-", "-"));
            cout << "\n| 1.Algoritma 2.Strukdat 3.Basdat 4.Sisop 5.Jarkom\n";
            int i = 1, pilih = -1;
            while (i <= 4 && pilih != 0) {
                pilih = bacaAngka("| > MK dikuasai (0 = selesai): ");
                if (namaMatkul(pilih) != "-" && !kuasai(p, namaMatkul(pilih))) {
                    allocateMK(p, namaMatkul(pilih));
                    i++;
                } else if (pilih != 0) {
                    cout << "| ! Pilihan salah / sudah dipilih\n";
                }
            }
            insertAsprak(L, p);
            cout << "\n| Asisten berhasil ditambahkan\n";
        }
    }
}

void inputShift(ListShift &S, adrBST &root) {
    cout << "\n\n             INPUT SHIFT BARU\n";
    cout << "|-----------------------------------------------|\n\n";
    string kode = bacaKode("| > Kode (mis. S13): ");
    cout << "\n| 1.Algoritma 2.Strukdat 3.Basdat 4.Sisop 5.Jarkom\n";
    string mk = namaMatkul(bacaAngka("| > Matkul: "));
    string hari = namaHari(bacaAngka("| > Hari (1=Senin ... 5=Jumat): "));
    string jam, ruang;
    cout << "\n| > Jam mulai (HH:MM): ";
    cin >> jam;
    cout << "| > Ruang (mis. LabA): ";
    cin >> ruang;
    int kebutuhan = bacaAngka("| > Kebutuhan asisten: ");

    cout << "\n";
    if (mk == "-" || hari == "-" || !jamValid(jam) || kebutuhan <= 0) {
        cout << "| ! Data tidak valid\n";
    } else {
        infotypeShift x = buatShift(kode, mk, hari, jam, ruang, kebutuhan);
        if (ruanganBentrok(S, x)) {
            cout << "| ! Ruangan sudah dipakai di jam itu\n";
        } else if (!insertShift(S, root, x)) {
            cout << "| ! Kode shift sudah ada\n";
        } else {
            cout << "| Shift berhasil ditambahkan\n";
        }
    }
}

void menuAsprak(ListAsprak &L) {
    cout << "\n\n|  1 > Input ASPRAK\n|  2 > Hapus ASPRAK\n|  3 > Cari ASPRAK\n|  0 > Kembali\n";
    int pilih = bacaAngka("|    > ");
    if (pilih == 1) {
        inputAsprak(L);
    } else if (pilih == 2) {
        cout << "\n";
        if (hapusAsprak(L, bacaAngka("| > NIM: "))) cout << "\n| Terhapus\n";
        else cout << "\n| ! NIM tidak ditemukan\n";
    } else if (pilih == 3) {
        cout << "\n";
        adrAsisten p = cariAsprak(L, bacaAngka("| > NIM: "));
        cout << "\n";
        if (p != nullptr) tampilAsisten(p);
        else cout << "| ! NIM tidak ditemukan\n";
    }
}

void menuShift(ListShift &S, adrBST &root, ListAsprak &L) {
    cout << "\n\n|  1 > Input jadwal baru\n|  2 > Hapus jadwal\n|  3 > Cari jadwal (BST)\n|  0 > Kembali\n";
    int pilih = bacaAngka("|    > ");
    if (pilih == 1) {
        inputShift(S, root);
    } else if (pilih == 2) {
        cout << "\n";
        if (hapusShift(S, root, L, bacaKode("| > Kode shift: "))) cout << "\n| Terhapus\n";
        else cout << "\n| ! Kode tidak ditemukan\n";
    } else if (pilih == 3) {
        cout << "\n";
        cariShiftDanAsisten(root, L, bacaKode("| > Kode shift: "));
    }
}

void menuPenempatan(ListAsprak &L, adrBST root) {
    cout << "\n\n|  1 > Input jadwal ke ASPRAK\n|  2 > Update jadwal ASPRAK\n";
    cout << "|  3 > Hapus jadwal ASPRAK\n|  4 > Cek relasi\n|  0 > Kembali\n";
    int pilih = bacaAngka("|    > ");
    if (pilih >= 1 && pilih <= 4) {
        cout << "\n";
        long long NIM = bacaAngka("| > NIM: ");
        adrAsisten A = cariAsprak(L, NIM);
        if (A == nullptr) {
            cout << "\n| ! NIM tidak ditemukan\n";
        } else {
            cout << "\n";
            tampilAsisten(A);
            cout << "\n";
            if (pilih == 1) {
                if (bebanPenuh(A)) {
                    cout << "| ! Ditolak: sudah " << MAKS_SHIFT << " shift\n";
                } else {
                    cout << "STATUS     | RUANG | KODE | MATA KULIAH | HARI JAM | KUOTA\n";
                    cout << "-----------------------------------------------------------------\n";
                    tampilStatusShift(root, L, A);
                    cout << "-----------------------------------------------------------------\n\n";
                    string hasil = connectAsistenToShift(L, root, NIM, bacaKode("| > Pilih shift: "));
                    cout << "\n" << (hasil == "BISA" ? "| Berhasil ditempatkan" : "| ! Ditolak: " + hasil) << "\n";
                }
            } else if (pilih == 2) {
                string lama = bacaKode("| > Shift lama: ");
                cout << "\nSTATUS     | RUANG | KODE | MATA KULIAH | HARI JAM | KUOTA\n";
                cout << "-----------------------------------------------------------------\n";
                tampilStatusShift(root, L, A);
                cout << "-----------------------------------------------------------------\n\n";
                string hasil = gantiShift(L, root, NIM, lama, bacaKode("| > Shift baru: "));
                cout << "\n" << (hasil == "BISA" ? "| Jadwal diperbarui" : "| ! Ditolak: " + hasil) << "\n";
            } else if (pilih == 3) {
                if (lepasAsisten(L, root, NIM, bacaKode("| > Kode shift: "))) cout << "\n| Dilepas\n";
                else cout << "\n| ! Relasi tidak ditemukan\n";
            } else {
                adrShift S = searchBST(root, bacaKode("| > Kode shift: "));
                cout << "\n";
                if (S != nullptr && cariRelasi(A, S) != nullptr) {
                    cout << "| Berelasi sebagai " << cariRelasi(A, S)->peran << "\n";
                } else {
                    cout << "| Tidak berelasi\n";
                }
            }
        }
    }
}

void menuLaporan(ListAsprak L, adrBST root) {
    cout << "\n\n|  1 > ASPRAK beserta jadwalnya\n|  2 > Jadwal beserta ASPRAK-nya\n";
    cout << "|  3 > Shift yang masih kurang\n|  4 > Beban paling sedikit\n|  0 > Kembali\n";
    int pilih = bacaAngka("|    > ");
    if (pilih == 1) {
        cout << "\n\n=== DAFTAR ASPRAK BESERTA JADWALNYA ===\n\n";
        tampilAsistenDenganShift(L);
    } else if (pilih == 2) {
        cout << "\n\n=== DAFTAR JADWAL BESERTA ASPRAK-NYA ===\n\n";
        tampilShiftDenganAsisten(root, L);
    } else if (pilih == 3) {
        cout << "\n\n=== DAFTAR SHIFT YANG MASIH KURANG ===\n\n";
        tampilShiftKurang(root, L);
    } else if (pilih == 4) {
        cout << "\n\n=== ASPRAK DENGAN BEBAN PALING SEDIKIT ===\n\n";
        tampilBebanMin(L);
    }
}

void infoBST(adrBST root) {
    cout << "\n\n=== INFORMASI SHIFT DAN KODE ===\n\n";
    if (root == nullptr) {
        cout << "SHIFT kosong\n";
    } else {
        cout << "Pre-order  : ";
        preOrder(root);
        cout << "\n\nIn-order   : ";
        inOrder(root);
        cout << "\n\nPost-order : ";
        postOrder(root);
        cout << "\n\nMin: " << minBST(root)->kodeShift << " | Max: " << maxBST(root)->kodeShift;
        cout << "\nTinggi: " << tinggiBST(root) << " | Jumlah node: " << jumlahNode(root) << "\n";
    }
}

// HALAMAN UTAMA //
int main()
{
    ListAsprak L;
    ListShift S;
    adrBST root;
    int inputPilihan;

    createListShift(S);
    createListAsisten(L);
    createBST(root);

    isiDummyShift(S, root);
    isiDummyAsprak(L);
    isiDummyRelasi(L, root);

    do {
        cout << "           JADWAL ASISTENSI PRAKTIKUM\n";
        cout << "|-----------------------------------------------|\n";
        cout << "|   1 > Kelola ASPRAK\n";
        cout << "|   2 > Kelola jadwal (shift)\n";
        cout << "|   3 > Penempatan ASPRAK\n";
        cout << "|   4 > Laporan\n";
        cout << "|   5 > Info Shift\n";
        cout << "|   0 > Exit\n";
        cout << "|-----------------------------------------------|\n";
        inputPilihan = bacaAngka("|     > ");

        if (inputPilihan == 1) {
            menuAsprak(L);
            cout << "\n\n\n";
        } else if (inputPilihan == 2) {
            menuShift(S, root, L);
            cout << "\n\n\n";
        } else if (inputPilihan == 3) {
            menuPenempatan(L, root);
            cout << "\n\n\n";
        } else if (inputPilihan == 4) {
            menuLaporan(L, root);
            cout << "\n\n\n";
        } else if (inputPilihan == 5) {
            infoBST(root);
            cout << "\n\n\n";
        } else if (inputPilihan != 0) {
            cout << "\n| ! Pilihan menu tidak tersedia\n\n\n";
        }
    }
    while (inputPilihan != 0);

    return 0;
}
