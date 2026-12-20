#include <iostream>
#include "TUBES.h"
using namespace std;

int main()
{
    ListAsprak L;
    ListShift S;
    infotypeAsisten info;
    infotypeShift infoShift;
    int inputPilihan;
    adrBST root;

    createListShift(S);
    createListAsisten(L);
    createBST(root)



    cout << "           JADWAL ASISTENSI PRAKTIKUM" << endl;
    cout << "|-----------------------------------------------|" << endl;
    cout << "|   1 > Input ASPRAK" << endl;                                 // Input biodata asprak //
    cout << "|   2 > Input jadwal to ASPRAK" << endl;                       // Input jadwal tersedia ke ASPRAK //
    cout << "|   3 > Input jadwal baru" << endl;                            // Input jadwal baru kemudian di masukkan ke List Shift //
    cout << "|   4 > Update jadwal ASPRAK" << endl;                         // Update jadwal ASPRAK //
    cout << "|   5 > Remove jadwal ASPRAK" << endl;                         // Menghapus jadwal ASPRAK //
    cout << "|   6 > Lihat jadwal ASPRAK" << endl;                          // Menampilkan informasi ASPRAK dengan SHIFT, berdasarkan jadwal paling awal sampai paling akhir //
    cout << "|   7 > Exit" << endl;                                         // Keluar aplikasi //
    cout << "|-----------------------------------------------|" << endl;
    cout << "|     > ";
    cin >> inputPilihan;

    if (inputPilihan == 1) {
        infotypeAsisten info;
        int tambahMK, i;
        adrAsisten p;
        string mataKuliah;
        i = 1;

        cout << "             INPUT ASISTEN PRAKTIKUM" << endl;
        cout << "|-----------------------------------------------|" << endl;
        cout << "| > Nama: ";
        getline(cin >> ws, info.nama);
        cout << "| > NIM: ";
        cin >> info.NIM;
        cout << "| > Angkatan: ";
        cin >> info.angkatan;
        p = allocateAsprak(info);
        cout << "| > Mata kuliah dikuasai " << i << ": ";
        cin >> mataKuliah;
        allocateMK(p, mataKuliah);
        cout << endl << "Tambah MK dikuasai ( 1 [yes]/ 0 [No] ): ";
        cin >> tambahMK;
        while (tambahMK != 0) {
            cout << "| > Mata kuliah dikuasai " << i << ": ";
            cin >> mataKuliah;
            allocateMK(p, mataKuliah);
            cout << endl << "Tambah MK dikuasai ( 1 [yes]/ 0 [No] ): ";
            cin >> tambahMK;
        }
        insertAsprak(ListAsprak &L, p);
    } else if (inputPilihan == 2) {
        // NANTI //
    } else if (inputPilihan == 3){

    } else if (inputPilihan == 4) {
        // JADWAL ASPRAK (NANTI) //
    } else if (inputPilihan == 5) {

    } else if (inputPilihan == 6) {

    } else if (inputPilihan == 7) {
        cout << "             DAFTAR JADWAL PRAKTIKUM" << endl;
        cout << "|-----------------------------------------------|" << endl;

    }
}
