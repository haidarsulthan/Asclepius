#ifndef JADWAL_H
#define JADWAL_H

#include <string>
#include "booking.h"
#include "dokter.h"
#include "layanan.h"
using namespace std;

const int HORIZON_HARI = 30;  
const int MAKS_SLOT = 200;

/* ---------- Tingkat 2: Jadwal (child dari Dokter) ---------- */
struct Jadwal {
    string idJadwal;
    int hari;          // 1 = Senin ... 7 = Minggu
    int jamMulai;      // menit sejak 00:00
    int jamSelesai;
    int kuotaMaks;     // kuota per tanggal kunjungan
    string status;     // "aktif" / "nonaktif"
};

struct ElmJadwal;
typedef ElmJadwal* AddrJadwal;

struct ListJadwal {
    AddrJadwal first;
};

struct ElmJadwal {
    Jadwal info;
    AddrJadwal next;
    ListBooking child;     // pointer child MLL -> list Booking
};

/* ---------- Tingkat 1: List Dokter (induk) ---------- */
struct ElmDokter;
typedef ElmDokter* AddrDokter;

struct ListDokter {
    AddrDokter first;
};

struct ElmDokter {
    string idDokter;       // referensi ke BST Dokter (bukan pointer)
    AddrDokter next;
    ListJadwal child;      // pointer child MLL -> list Jadwal
};

struct SlotJadwal {
    Tanggal tanggal;
    string idJadwal;
    int jamMulai;
    int jamSelesai;
    int sisaKuota;
};

/* --- Primitif ADT List dasar: ListJadwal --- */

/* I.S. : sembarang.  F.S. : L.first = NULL. */
void createListJadwal(ListJadwal &L);
/* I.S. : L terdefinisi.  F.S. : true jika kosong. */
bool isEmptyListJadwal(ListJadwal L);
/* I.S. : j terdefinisi.  F.S. : elemen baru berisi j, next = NULL, child kosong. */
AddrJadwal alokasiJadwal(Jadwal j);
/* I.S. : P terlepas dari list dan child kosong.  F.S. : memori dibebaskan, P = NULL. */
void dealokasiJadwal(AddrJadwal &P);
/* I.S. : L terdefinisi, P hasil alokasi.  F.S. : P menjadi elemen terakhir L (penelusuran sampai akhir). */
void insertLastJadwal(ListJadwal &L, AddrJadwal P);
/* I.S. : L terdefinisi.  F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = NULL. */
void deleteFirstJadwal(ListJadwal &L, AddrJadwal &P);
/* I.S. : Prec menunjuk elemen list (boleh NULL).
   F.S. : elemen setelah Prec dilepas dan ditunjuk P; P = NULL jika tidak ada. */
void deleteAfterJadwal(AddrJadwal Prec, AddrJadwal &P);

/* --- Primitif ADT List dasar: ListDokter --- */

/* I.S. : sembarang.  F.S. : L.first = NULL. */
void createListDokter(ListDokter &L);
/* I.S. : L terdefinisi.  F.S. : true jika kosong. */
bool isEmptyListDokter(ListDokter L);
/* I.S. : idDokter terdefinisi.  F.S. : elemen baru, next = NULL, child kosong. */
AddrDokter alokasiElmDokter(string idDokter);
/* I.S. : P terlepas dari list dan child kosong.  F.S. : memori dibebaskan, P = NULL. */
void dealokasiElmDokter(AddrDokter &P);
/* I.S. : L terdefinisi, P hasil alokasi.  F.S. : P menjadi elemen terakhir L. */
void insertLastDokter(ListDokter &L, AddrDokter P);
/* I.S. : L terdefinisi.  F.S. : elemen pertama dilepas dan ditunjuk P (NULL jika kosong). */
void deleteFirstDokter(ListDokter &L, AddrDokter &P);
/* I.S. : Prec menunjuk elemen list (boleh NULL).  F.S. : elemen setelah Prec dilepas dan ditunjuk P. */
void deleteAfterDokter(AddrDokter Prec, AddrDokter &P);

/* --- Primitif turunan (membaca) --- */

/* I.S. : LD terdefinisi.  F.S. : elemen dokter dengan id tersebut, NULL jika tidak ada. */
AddrDokter cariElmDokter(ListDokter LD, string idDokter);
/* I.S. : L terdefinisi.  F.S. : elemen jadwal dengan id tersebut pada L, NULL jika tidak ada. */
AddrJadwal cariJadwalDiList(ListJadwal L, string idJadwal);
/* I.S. : LD terdefinisi.  F.S. : jadwal dengan id tersebut di seluruh MLL (NULL jika tidak ada);
          dok berisi elemen dokter pemiliknya (NULL jika tidak ada). */
AddrJadwal cariJadwalGlobal(ListDokter LD, string idJadwal, AddrDokter &dok);
/* I.S. : LD terdefinisi.  F.S. : nomor terbesar idJadwal ("JD###"); 0 jika belum ada. */
int nomorJadwalTerbesar(ListDokter LD);
/* I.S. : LD terdefinisi.  F.S. : nomor terbesar idBooking ("BK###") di seluruh MLL; 0 jika belum ada. */
int nomorBookingTerbesar(ListDokter LD);
/* I.S. : L terdefinisi, hari/mulai/selesai terdefinisi.
F.S. : true jika ada jadwal AKTIF (selain idKecuali) pada hari yang sama dengan rentang waktu beririsan.
          Jam sambung (selesai = mulai berikutnya) tidak dianggap bentrok. */
bool jadwalBentrok(ListJadwal L, int hari, int mulai, int selesai, string idKecuali);
/* I.S. : LD terdefinisi.  F.S. : jumlah jadwal milik dokter tersebut (0 jika tidak ada elemen dokter). */
int jumlahJadwalDokter(ListDokter LD, string idDokter);
/* I.S. : LD, hariIni terdefinisi.  F.S. : jumlah booking aktif (K6) pada seluruh jadwal dokter tersebut. */
int jumlahBookingAktifDokter(ListDokter LD, string idDokter, Tanggal hariIni);
/* I.S. : LD terdefinisi.  F.S. : jumlah booking (semua status) milik pasien di seluruh MLL. */
int jumlahBookingPasien(ListDokter LD, string idPasien);
/* I.S. : LD terdefinisi.  F.S. : jumlah booking (semua status) yang memakai kode keluhan tersebut. */
int jumlahBookingDenganKeluhan(ListDokter LD, string kode);
/* I.S. : J valid, t terdefinisi.  F.S. : kuotaMaks - booking terpakai pada tanggal t (minimal 0). */
int sisaKuota(AddrJadwal J, Tanggal t);

/* --- Operasi fitur: pengelolaan jadwal --- */

/* I.S. : input sudah divalidasi UI (hari 1..7, mulai < selesai, kuota >= 1).
F.S. : kode 0 = jadwal ditambah (insertLast; elemen dokter dibuat jika belum ada), idBaru berisi ID;
          kode 1 = bentrok; kode 2 = kapasitas ID penuh (idBaru kosong). */
int tambahJadwalDokter(ListDokter &LD, string idDokter, int hari, int mulai, int selesai, int kuota, string &idBaru);
/* I.S. : nilai baru sudah divalidasi UI.
F.S. : kode 0 = diubah; 1 = jadwal tidak ditemukan; 2 = jadwal pernah punya booking (tidak boleh diubah);
          3 = bentrok dengan jadwal aktif lain. */
int ubahJadwal(ListDokter &LD, string idJadwal, int hari, int mulai, int selesai, int kuota);
/* I.S. : statusBaru "aktif"/"nonaktif".
F.S. : kode 0 = status diubah; 1 = tidak ditemukan; 2 = ditolak, masih ada booking aktif;
          3 = ditolak, pengaktifan menimbulkan bentrok. */
int ubahStatusJadwal(ListDokter &LD, string idJadwal, string statusBaru, Tanggal hariIni);
/* I.S. : LD terdefinisi.
F.S. : kode 0 = jadwal dihapus (deleteFirst/deleteAfter + dealokasi; elemen dokter ikut dilepas jika jadwalnya habis);
          1 = tidak ditemukan; 2 = ditolak karena punya booking (status apa pun). */
int hapusJadwal(ListDokter &LD, string idJadwal);
/* I.S. : LD, rootD terdefinisi.  F.S. : menampilkan seluruh jadwal per dokter ke layar. */
void tampilSemuaJadwal(ListDokter LD, TreeDokter rootD);
void tampilJadwalMilikDokter(ListDokter LD, string idDokter);
void tampilJadwalPerLayanan(ListDokter LD, TreeDokter rootD, TreeLayanan rootL);
/* I.S. : J valid.  F.S. : detail jadwal ditampilkan. */
void tampilDetailJadwal(AddrJadwal J);
/* I.S. : LD kosong atau berisi.  F.S. : jadwal contoh DK001..DK004 ditambahkan (D17), tanpa booking. */
void isiDataAwalJadwal(ListDokter &LD);

/* --- Operasi fitur: ketersediaan dan booking --- */

/* I.S. : slot[] berkapasitas maks.
F.S. : slot terisi tanggal-tanggal tersedia milik dokter dalam 30 tanggal kalender (hariIni..hariIni+29),
        berurutan tanggal; hanya jadwal aktif, sisa kuota > 0, dan (untuk hari ini) menitSekarang < jamSelesai.
          Mengembalikan jumlah slot. */
int cariSlotTersedia(ListDokter LD, string idDokter, Tanggal hariIni, int menitSekarang, SlotJadwal slot[], int maks);

/* I.S. : seluruh parameter terdefinisi.  Semua syarat divalidasi ulang di sini.
F.S. : kode 0 = booking dibuat (insertFirst), idBaru dan nomorUrut terisi;
        1 = jadwal tidak tersedia (tidak ditemukan/nonaktif/hari tidak cocok/di luar horizon/slot lewat);
        2 = kuota penuh; 3 = pasien sudah punya booking aktif pada layanan dan tanggal yang sama;
          4 = kapasitas ID booking penuh; 5 = dokter atau layanan tidak aktif. */
int buatBookingBaru(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, string idDokter, string idJadwal,
                    string idPasien, Tanggal hariIni, int menitSekarang, Tanggal tglKunjungan,
                    string kodeKeluhan, string catatan, string &idBaru, int &nomorUrut, string idBookingAsal = "");

/* I.S. : LD terdefinisi.
F.S. : kode 0 = status booking menjadi "dibatalkan" (tidak dihapus); 1 = tidak ditemukan atau bukan milik pasien;
          2 = status bukan "aktif"; 3 = tanggal kunjungan sudah lewat. */
int batalkanBookingPasien(ListDokter &LD, string idBooking, string idPasien, Tanggal hariIni);

#endif