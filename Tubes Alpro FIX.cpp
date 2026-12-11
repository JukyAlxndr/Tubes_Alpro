#include <iostream>
#include <ionmaip>
#include <string>
using namespace std;

struct Pegawai {
    string nama;
    int grade;
    int poin[6];
    int absen[6];

    int pk;
    int totalAbsen;
    string kategori;

    long long IT, P1, P2, P3;
    long long potongan, total;
};

string bulan[6] = {
    "Jan", "Feb", "Mar", "Apr", "Mei", "Jun"
};

// Mengambil nilai indeks tunjangan berdasarkan grade
long long getIT(int grade) {
    switch (grade) {
        case 10: return 6500000;
        case 11: return 8000000;
        case 12: return 10000000;
        case 13: return 12000000;
        case 14: return 14000000;
        default: return 0;
    }
}

// Mengubah angka menjadi format rupiah
string formatRupiah(long long angka) {
    string hasil = "";
    string nilai = to_string(angka);
    int hitung = 0;

    for (int i = nilai.length() - 1; i >= 0; i--) {
        hasil = nilai[i] + hasil;
        hitung++;

        if (hitung == 3 && i != 0) {
            hasil = "." + hasil;
            hitung = 0;
        }
    }

    return hasil;
}

// Menghitung seluruh tunjangan pegawai
void hitungTunjangan(Pegawai *p) {
    p->IT = getIT(p->grade);
    p->pk = 0;
    p->totalAbsen = 0;

    for (int i = 0; i < 6; i++) {
        p->pk += p->poin[i];
        p->totalAbsen += p->absen[i];
    }

    // Menentukan kategori kinerja
    if (p->pk <= 1600) {
        p->kategori = "Dasar";
    } else if (p->pk <= 2400) {
        p->kategori = "Baik";
    } else {
        p->kategori = "Istimewa";
    }

    // Menghitung P1
    p->P1 = p->IT * 30 / 100;

    // Menghitung P2
    int poinP2 = p->pk - 1600;

    if (poinP2 < 0) {
        poinP2 = 0;
    }

    if (poinP2 > 800) {
        poinP2 = 800;
    }

    p->P2 = (long long)(poinP2 * p->IT * 70.0 / 80000);

    // Menghitung P3
    int poinP3 = p->pk - 2400;

    if (poinP3 < 0) {
        poinP3 = 0;
    }

    if (poinP3 > 400) {
        poinP3 = 400;
    }

    p->P3 = (long long)(poinP3 * p->IT * 70.0 / 80000);

    // Maksimal absen yang dihitung adalah 10 hari
    int absenHitung = p->totalAbsen;

    if (absenHitung > 10) {
        absenHitung = 10;
    }

    p->potongan = p->IT * absenHitung / 100;

    // Menghitung total tunjangan
    p->total = p->P1 + p->P2 + p->P3 - p->potongan;
}

// Menampilkan detail tunjangan
void tampilDetail(Pegawai *p) {
    int absenHitung = p->totalAbsen;

    if (absenHitung > 10) {
        absenHitung = 10;
    }

    cout << "\n===== DETAIL TUNJANGAN =====\n";
    cout << "Nama       : " << p->nama << endl;
    cout << "Grade      : " << p->grade << endl;
    cout << "PK         : " << p->pk
         << " (" << p->kategori << ")" << endl;
    cout << "P1         : Rp " << formatRupiah(p->P1) << endl;
    cout << "P2         : Rp " << formatRupiah(p->P2) << endl;
    cout << "P3         : Rp " << formatRupiah(p->P3) << endl;
    cout << "Hari absen : " << p->totalAbsen
         << " (dihitung " << absenHitung << ")" << endl;
    cout << "Potongan   : Rp " << formatRupiah(p->potongan) << endl;
    cout << "Total      : Rp " << formatRupiah(p->total) << endl;
}

// Menampilkan rekap seluruh pegawai
void tampilRekap(Pegawai data[], int n) {
    cout << "\n================ REKAP TUNJANGAN ================\n";

   cout << left
     << setw(12) << "Nama"
     << setw(8)  << "Grade"
     << setw(8)  << "PK"
     << setw(12) << "Kategori"
     << right
     << setw(16) << "P1"
     << setw(16) << "P2"
     << setw(16) << "P3"
     << setw(16) << "Potongan"
     << setw(16) << "Total" << endl;

    for (int i = 0; i < n; i++) {
    cout << left
         << setw(12) << data[i].nama
         << setw(8)  << data[i].grade
         << setw(8)  << data[i].pk
         << setw(12) << data[i].kategori
         << right
         << setw(16) << formatRupiah(data[i].P1)
         << setw(16) << formatRupiah(data[i].P2)
         << setw(16) << formatRupiah(data[i].P3)
         << setw(16) << formatRupiah(data[i].potongan)
         << setw(16) << formatRupiah(data[i].total)
         << endl;
}
}

// Menampilkan statistik unit
void tampilStatistik(Pegawai data[], int n) {
    long long totalAnggaran = 0;
    int dasar = 0, baik = 0, istimewa = 0;
    int totalHariAbsen = 0;

    int tertinggi = 0;
    int terendah = 0;

    for (int i = 0; i < n; i++) {
        totalAnggaran += data[i].total;
        totalHariAbsen += data[i].totalAbsen;

        if (data[i].kategori == "Dasar") {
            dasar++;
        } else if (data[i].kategori == "Baik") {
            baik++;
        } else {
            istimewa++;
        }

        if (data[i].total > data[tertinggi].total) {
            tertinggi = i;
        }

        if (data[i].total < data[terendah].total) {
            terendah = i;
        }
    }

    cout << "\n============= STATISTIK UNIT =============\n";
    cout << "Total anggaran : Rp "
         << formatRupiah(totalAnggaran) << endl;

    cout << "Rerata         : Rp "
         << formatRupiah(totalAnggaran / n) << endl;

    cout << "Tertinggi      : " << data[tertinggi].nama
         << " (Rp " << formatRupiah(data[tertinggi].total)
         << ")" << endl;

    cout << "Terendah       : " << data[terendah].nama
         << " (Rp " << formatRupiah(data[terendah].total)
         << ")" << endl;

    cout << "Dasar          : " << dasar << " orang" << endl;
    cout << "Baik           : " << baik << " orang" << endl;
    cout << "Istimewa       : " << istimewa << " orang" << endl;

    cout << "Total hari absen unit : "
         << totalHariAbsen << " hari" << endl;
}

// Mengurutkan pegawai menggunakan Bubble Sort
void urutkanAbsen(Pegawai data[], int n) {
    Pegawai sementara;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (data[j].totalAbsen > data[j + 1].totalAbsen) {
                sementara = data[j];
                data[j] = data[j + 1];
                data[j + 1] = sementara;
            }
        }
    }

    cout << "\n========== HASIL PENGURUTAN ==========\n";
    cout << "No\tNama\tHari Absen\n";

    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t"
             << data[i].nama << "\t"
             << data[i].totalAbsen << " hari" << endl;
    }
}

// Mencari pegawai dan mengoreksi data absen
void koreksiAbsen(Pegawai data[], int n) {
    string cari;
    int bulanKe, absenBaru;
    bool ditemukan = false;

    cout << "\nNama pegawai yang dikoreksi : ";
    cin >> cari;

    for (int i = 0; i < n; i++) {
        if (data[i].nama == cari) {
            ditemukan = true;

            cout << "Bulan ke (1 sampai 6) : ";
            cin >> bulanKe;

            if (bulanKe < 1 || bulanKe > 6) {
                cout << "Nomor bulan tidak valid.\n";
                return;
            }

            cout << "Hari absen baru : ";
            cin >> absenBaru;

            while (absenBaru < 0 || absenBaru > 22) {
                cout << "Hari tidak hadir harus 0 sampai 22.\n";
                cout << "Hari absen baru : ";
                cin >> absenBaru;
            }

            data[i].absen[bulanKe - 1] = absenBaru;

            // Menghitung ulang tunjangan
            hitungTunjangan(&data[i]);

            cout << "Data " << data[i].nama
                 << " berhasil dikoreksi.\n";

            break;
        }
    }

    if (ditemukan == false) {
        cout << "Pegawai tidak ditemukan.\n";
    }
}

int main() {
    Pegawai data[100];
    int n;

    cout << "========================================\n";
    cout << " SISTEM TUNJANGAN PEGAWAI PT PLN\n";
    cout << "========================================\n";

    cout << "Jumlah pegawai : ";
    cin >> n;

    while (n < 1 || n > 100) {
        cout << "Jumlah pegawai harus 1 sampai 100.\n";
        cout << "Jumlah pegawai : ";
        cin >> n;
    }

    // Input data pegawai
    for (int i = 0; i < n; i++) {
        cout << "\nPegawai ke-" << i + 1 << endl;

        cout << "Nama : ";
        cin >> data[i].nama;

        cout << "Grade : ";
        cin >> data[i].grade;

        while (getIT(data[i].grade) == 0) {
            cout << "Grade tidak terdaftar, silakan ulangi.\n";
            cout << "Grade : ";
            cin >> data[i].grade;
        }

        // Input poin selama 6 bulan
        for (int j = 0; j < 6; j++) {
            cout << "Poin " << bulan[j] << " : ";
            cin >> data[i].poin[j];

            while (data[i].poin[j] < 0 ||
                   data[i].poin[j] > 600) {
                cout << "Poin harus 0 sampai 600.\n";
                cout << "Poin " << bulan[j] << " : ";
                cin >> data[i].poin[j];
            }
        }

        // Input absen selama 6 bulan
        for (int j = 0; j < 6; j++) {
            cout << "Absen " << bulan[j] << " : ";
            cin >> data[i].absen[j];

            while (data[i].absen[j] < 0 ||
                   data[i].absen[j] > 22) {
                cout << "Hari tidak hadir harus 0 sampai 22.\n";
                cout << "Absen " << bulan[j] << " : ";
                cin >> data[i].absen[j];
            }
        }

        hitungTunjangan(&data[i]);
    }

    // Menampilkan detail setiap pegawai
    for (int i = 0; i < n; i++) {
        tampilDetail(&data[i]);
    }

    // Menampilkan rekap dan statistik
    tampilRekap(data, n);
    tampilStatistik(data, n);

    // Pengurutan data absen
    urutkanAbsen(data, n);

    // Koreksi data pegawai
    koreksiAbsen(data, n);

    // Menghitung ulang seluruh data
    for (int i = 0; i < n; i++) {
        hitungTunjangan(&data[i]);
    }

    // Menampilkan hasil setelah koreksi
    tampilRekap(data, n);
    tampilStatistik(data, n);

    cout << "\nProgram selesai.\n";

    return 0;
}
