#ifndef TANGGAL_H
#define TANGGAL_H

#include <string>
using namespace std;

struct Tanggal {
    int dd;
    int mm;
    int yyyy;
};

/* I.S. : tahun terdefinisi.  F.S. : mengembalikan true jika tahun kabisat. */
bool isKabisat(int tahun);

/* I.S. : bulan 1..12, tahun terdefinisi.  F.S. : mengembalikan jumlah hari pada bulan tersebut. */
int jumlahHariBulan(int bulan, int tahun);

/* I.S. : dd, mm, yyyy terdefinisi.  F.S. : true jika kombinasi merupakan tanggal kalender yang valid. */
bool isTanggalValid(int dd, int mm, int yyyy);

/* I.S. : dd, mm, yyyy terdefinisi.  F.S. : mengembalikan Tanggal berisi nilai tersebut (tanpa validasi). */
Tanggal buatTanggal(int dd, int mm, int yyyy);

/* I.S. : a dan b terdefinisi.  F.S. : true jika kedua tanggal sama. */
bool tanggalSama(Tanggal a, Tanggal b);

/* I.S. : t valid.  F.S. : mengembalikan jumlah hari sejak 01-01-1970 (boleh negatif). */
int hariKeEpoch(Tanggal t);

/* I.S. : hari = jumlah hari sejak 01-01-1970.  F.S. : mengembalikan Tanggal yang sesuai. */
Tanggal epochKeTanggal(int hari);

/* I.S. : t valid, n boleh negatif.  F.S. : mengembalikan tanggal t digeser n hari. */
Tanggal tambahHari(Tanggal t, int n);

/* I.S. : a dan b valid.  F.S. : mengembalikan a - b dalam hari (positif jika a setelah b). */
int selisihHari(Tanggal a, Tanggal b);

/* I.S. : t valid.  F.S. : mengembalikan 1 = Senin ... 7 = Minggu. */
int hariDalamMinggu(Tanggal t);

/* I.S. : hari 1..7.  F.S. : mengembalikan nama hari; string kosong jika di luar rentang. */
string namaHari(int hari);

/* I.S. : t valid.  F.S. : mengembalikan "dd-mm-yyyy". */
string formatTanggal(Tanggal t);

/* I.S. : menit = menit sejak 00:00 (0..1439).  F.S. : mengembalikan "HH:MM". */
string formatJam(int menit);

/* I.S. : s terdefinisi.
F.S. : jika s berformat "HH:MM" yang valid, menit berisi HH*60+MM dan mengembalikan true;
          jika tidak, menit tidak berubah dan mengembalikan false. */
bool parseJam(string s, int &menit);

/* I.S. : sembarang.
F.S. : hariIni berisi tanggal lokal sistem, menitSekarang berisi menit sejak 00:00.
   Catatan: SATU-SATUNYA tempat yang memakai pustaka waktu (keputusan K1). */
void ambilWaktuSekarang(Tanggal &hariIni, int &menitSekarang);

#endif