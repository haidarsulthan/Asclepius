#ifndef BOOKING_H
#define BOOKING_H

#include <string>
#include "tanggal.h"
using namespace std;

/* Status: "aktif", "dibatalkan", "selesai", atau "dirujuk". "Booking aktif" (K6) = status "aktif" DAN tanggalKunjungan >= hariIni. */
struct Booking {
    string idBooking;
    string idPasien;       // referensi ke BST Pasien (bukan pointer)
    Tanggal tanggalBooking;
    Tanggal tanggalKunjungan;
    string kodeKeluhan;
    string catatan;
    int nomorUrut;
    string status;
    string idBookingAsal;  // diisi jika booking hasil rujukan, selain itu kosong
};

struct ElmBooking;
typedef ElmBooking* AddrBooking;

struct ElmBooking {
    Booking info;
    AddrBooking next;
};

struct ListBooking {
    AddrBooking first;
};

/* --- Primitif ADT List dasar (SLL) --- */

/* I.S. : sembarang.  F.S. : L.first = NULL. */
void createListBooking(ListBooking &L);

/* I.S. : L terdefinisi.  F.S. : true jika L kosong. */
bool isEmptyListBooking(ListBooking L);

/* I.S. : b terdefinisi.  F.S. : mengembalikan elemen baru berisi b dengan next = NULL. */
AddrBooking alokasiBooking(Booking b);

/* I.S. : P menunjuk elemen yang sudah terlepas dari list.  F.S. : memori P dibebaskan, P = NULL. */
void dealokasiBooking(AddrBooking &P);

/* I.S. : L terdefinisi, P hasil alokasi.  F.S. : P menjadi elemen pertama L. */
void insertFirstBooking(ListBooking &L, AddrBooking P);

/* --- Primitif turunan (hanya membaca list) --- */

/* I.S. : L terdefinisi.  F.S. : alamat booking dengan idBooking tersebut, NULL jika tidak ada. */
AddrBooking cariBooking(ListBooking L, string idBooking);

/* I.S. : L terdefinisi.  F.S. : jumlah seluruh elemen L (semua status). */
int jumlahBookingList(ListBooking L);

/* I.S. : L, t terdefinisi.  F.S. : jumlah booking (semua status) dengan tanggal kunjungan t. */
int jumlahBookingTanggal(ListBooking L, Tanggal t);

/* I.S. : L, t terdefinisi.  F.S. : jumlah booking pada tanggal t yang statusnya BUKAN "dibatalkan" (pemakai kuota). */
int jumlahBookingTerpakai(ListBooking L, Tanggal t);

/* I.S. : b, hariIni terdefinisi.  F.S. : true jika status "aktif" dan tanggalKunjungan >= hariIni. */
bool isBookingAktif(Booking b, Tanggal hariIni);

/* I.S. : L, hariIni terdefinisi.  F.S. : jumlah booking aktif (definisi K6) pada L. */
int jumlahBookingAktifList(ListBooking L, Tanggal hariIni);

/* I.S. : L terdefinisi.  F.S. : jumlah booking (semua status) milik idPasien. */
int jumlahBookingPasienList(ListBooking L, string idPasien);

/* I.S. : L terdefinisi.  F.S. : jumlah booking (semua status) yang memakai kode keluhan tersebut. */
int jumlahBookingKeluhanList(ListBooking L, string kode);

/* I.S. : L, idPasien, t terdefinisi.  F.S. : true jika ada booking berstatus "aktif" milik idPasien pada tanggal t. */
bool punyaBookingAktifPasienTanggal(ListBooking L, string idPasien, Tanggal t);

/* I.S. : L terdefinisi.  F.S. : nomor terbesar pada idBooking ("BK###"); 0 jika L kosong. */
int nomorBookingTerbesarList(ListBooking L);

/* I.S. : P menunjuk booking yang valid.  F.S. : status P menjadi "dibatalkan"; elemen tidak dihapus. */
void batalkanBooking(AddrBooking P);

#endif