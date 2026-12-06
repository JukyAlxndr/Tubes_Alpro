#include <iostream>
#include <string>
using namespace std;

struct Pegawai {
    string nama;
    int grade;
    int poin[6];
    int absen[6];
};

//Tes 

int main() {

    int jumlahPegawai;

    cout << "==================================" << endl;
    cout << " SISTEM TUNJANGAN PEGAWAI PLN" << endl;
    cout << "==================================" << endl;

    do {
        cout << "Jumlah pegawai: ";
        cin >> jumlahPegawai;

        if (jumlahPegawai < 1) {
            cout << "Minimal 1 pegawai!" << endl;
        }

    } while (jumlahPegawai < 1);

    Pegawai data[100];

    cout << "\nJumlah pegawai: " << jumlahPegawai << endl;

    return 0;
}
