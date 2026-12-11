PANDUAN PRESENTASI PROGRAM C++
SISTEM PERHITUNGAN TUNJANGAN PEGAWAI PT PLN

1. PEMBUKAAN PRESENTASI

Program yang kelompok kami buat adalah Sistem Perhitungan Tunjangan Pegawai PT PLN menggunakan bahasa C++. Program ini menghitung tunjangan berdasarkan grade, poin kinerja selama 6 bulan, dan jumlah ketidakhadiran pegawai.

2. PENJELASAN BAGIAN CODING

A. LIBRARY

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

Penjelasan:
- iostream untuk input dan output.
- iomanip untuk manipulasi input dan output dalam kasus ini kami gunakan untuk memperbaiki output dari tabel, agar terlihat lebih rapi.
- string untuk menyimpan teks.
- using namespace std supaya tidak perlu menulis std:: terus.

B. STRUCT

struct Pegawai {
    string nama;
    int grade;
    int poin[6];
    int absen[6];
};

Penjelasan:
Struct digunakan untuk mengelompokkan data pegawai dalam satu tempat. Jadi setiap pegawai punya nama, grade, poin, dan data absen.

C. ARRAY

int poin[6];
int absen[6];

Penjelasan:
Array digunakan untuk menyimpan data poin dan absen selama 6 bulan, dari Januari sampai Juni.

D. PERCABANGAN

if (p->pk <= 1600) {
    p->kategori = "Dasar";
} else if (p->pk <= 2400) {
    p->kategori = "Baik";
} else {
    p->kategori = "Istimewa";
}

Penjelasan:
Percabangan digunakan untuk menentukan kategori kinerja pegawai berdasarkan total poin yang diperoleh.

E. PERULANGAN

for (int i = 0; i < 6; i++) {
    p->pk += p->poin[i];
}

Penjelasan:
Perulangan for digunakan untuk menjumlahkan poin dari bulan pertama sampai bulan keenam.

F. FUNCTION

long long getIT(int grade)

Penjelasan:
Function digunakan untuk memisahkan proses program menjadi beberapa bagian agar kode lebih terstruktur dan mudah digunakan kembali.

G. POINTER

void hitungTunjangan(Pegawai *p)

Penjelasan:
Pointer digunakan untuk mengakses data pegawai melalui alamat memorinya. Tanda panah digunakan untuk mengakses atribut dari struct melalui pointer.

H. BUBBLE SORT

if (data[j].totalAbsen > data[j + 1].totalAbsen) {
    sementara = data[j];
    data[j] = data[j + 1];
    data[j + 1] = sementara;
}

Penjelasan:
Bubble Sort digunakan untuk mengurutkan pegawai berdasarkan jumlah ketidakhadiran, dari yang paling sedikit sampai paling banyak.

3. PERTANYAAN YANG MUNGKIN DITANYAKAN DOSEN

1. Kenapa menggunakan array?
   Array digunakan untuk menyimpan data poin dan absen selama 6 bulan.

2. Apa perbedaan for dan while?
   For biasanya digunakan ketika jumlah pengulangan sudah diketahui. While digunakan selama kondisi tertentu masih terpenuhi.

3. Apa fungsi struct?
   Struct digunakan untuk mengelompokkan beberapa data pegawai dalam satu tipe data.

4. Apa itu pointer?
   Pointer adalah variabel yang menyimpan alamat memori variabel lain.

5. Kenapa menggunakan Bubble Sort?
   Karena program perlu mengurutkan jumlah absen dari yang paling sedikit ke paling banyak, tanpa menggunakan fungsi sort bawaan C++.

6. Kenapa absen maksimal dihitung 10 hari?
   Karena ketentuan studi kasus membatasi potongan maksimal sebesar 10% dari indeks tunjangan.

7. Apa fungsi function?
   Function digunakan untuk membagi program menjadi beberapa bagian agar lebih rapi dan mudah digunakan kembali.

4. CARA BELAJAR SEBELUM PRESENTASI

Jangan langsung menghafal semua kode. Pahami alurnya secara bertahap:

1. Pelajari satu bagian coding.
2. Pahami fungsi setiap baris.
3. Coba jelaskan ulang menggunakan bahasa sendiri.
4. Latihan menjawab pertanyaan seperti dosen.
5. Jika sudah paham, lanjut ke bagian berikutnya.
