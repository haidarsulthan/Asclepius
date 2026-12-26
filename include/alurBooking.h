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

void lihatBookingLayananTanggal(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL);
/* idPerujuk diisi = rujukan oleh dokter tersebut; kosong = pengalihan oleh perawat. */
void prosesAlihkanPasien(ListDokter &LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, string idPerujuk = "");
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