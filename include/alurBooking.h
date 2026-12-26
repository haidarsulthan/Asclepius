#ifndef ALURBOOKING_H
#define ALURBOOKING_H

#include <string>
#include "pilihKeluhan.h"
#include "jadwal.h"
#include "pasien.h"
using namespace std;

/* I.S. : pasien sudah memilih keluhan (pilihan terisi).
F.S. : alur lengkap: layanan tujuan -> pilih dokter -> pilih tanggal -> konfirmasi -> booking dibuat
          (atau dibatalkan pasien / ditolak validasi); pesan hasil ditampilkan. */
void prosesBooking(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK,
                string idPasien, PilihanKeluhan pilihan);

/* I.S. : data klinik terdefinisi.
   F.S. : Admin melihat booking per layanan, riwayat, atau milik satu pasien; data tidak berubah. */
void menuLihatBooking(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK);

/* I.S. : data klinik terdefinisi.
   F.S. : Admin melihat laporan yang dipilih di layar; data tidak berubah. */
void menuLaporan(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK);

/* I.S. : data klinik terdefinisi.
   F.S. : booking pada layanan dan tanggal yang dipilih ditampilkan beserta keluhannya. */
void lihatBookingLayananTanggal(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK);

/*  I.S. : data klinik terdefinisi; idPerujuk berisi ID dokter perujuk, atau kosong jika perawat.
    F.S. : jika berhasil, booking asal berstatus "dirujuk" dan booking "aktif" baru dibuat pada layanan
    lain dengan idBookingAsal terisi; jika gagal atau batal, data tidak berubah. */
void prosesAlihkanPasien(ListDokter &LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPerujuk = "");

void prosesSelesaiBooking(ListDokter &LD, string idDokter);
int tampilRiwayatDokter(ListDokter LD, TreePasien rootP, string idDokter);
int tampilPasienBooking(ListDokter LD, TreePasien rootP, TreeKeluhan rootK, string idDokter);

/* I.S. : sembarang.
F.S. : seluruh booking milik idPasien (semua status) ditampilkan satu baris per booking;
          mengembalikan jumlah booking yang ditampilkan. */
int tampilRiwayatBooking(ListDokter LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPasien);

/* I.S. : sembarang.
F.S. : riwayat ditampilkan, pasien memasukkan ID booking dan konfirmasi; booking aktif yang belum lewat
          berstatus "dibatalkan" (tidak dihapus). */
void prosesBatalBooking(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPasien);

#endif