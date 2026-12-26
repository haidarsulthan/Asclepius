#include <iostream>
#include "alurBooking.h"
#include "user.h"
using namespace std;

/* I.S. : s terdefinisi.  F.S. : true jika s tidak kosong dan hanya berisi digit. */
static bool hanyaAngka(string s) {
    bool ok = !s.empty();
    size_t i = 0;
    while (i < s.length() && ok) {
        if (!(s[i] >= '0' && s[i] <= '9')) {
            ok = false;
        }
        i++;
    }
    return ok;
}

/* I.S. : prompt terdefinisi.  F.S. : mengembalikan input dengan huruf kecil diubah menjadi huruf besar. */
static string bacaIdBesar(string prompt) {
    string s = bacaInput(prompt);
    size_t i;
    for (i = 0; i < s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - 32);
        }
    }
    return s;
}

void prosesBooking(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK,
                string idPasien, PilihanKeluhan pilihan) {
    string alasan = "", idTujuan, idDokter = "", idBaru = "", input;
    NodeKeluhan *kel;
    NodeLayanan *lay;
    NodeDokter *dok = NULL;
    SlotJadwal slot[MAKS_SLOT];
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menit = 0, jumlahSlot = 0, i, nomor = 0, hasil, nomorUrut = 0;
    bool lanjut = true, batal = false, valid;

    cout << "\n=== BOOKING JADWAL PERIKSA ===" << endl;
    kel = searchKeluhan(rootK, pilihan.kodeKeluhan);
    if (kel != NULL) {
        idTujuan = tentukanLayananTujuan(rootL, rootD, kel->info.idLayanan, alasan);
    } else {
        idTujuan = pilihan.idLayanan;
    }
    lay = searchLayanan(rootL, idTujuan);
    if (lay == NULL || lay->info.status != "aktif") {
        cout << "Layanan tujuan sedang tidak tersedia. Silakan hubungi Admin." << endl;
        lanjut = false;
    }

    if (lanjut) {
        cout << "Layanan tujuan : " << lay->info.nama << endl;
        if (!alasan.empty()) {
            cout << "Info sistem    : " << alasan << ", Anda diarahkan ke layanan dasar." << endl;
        }
        cout << "Dokter tersedia:" << endl;
        if (tampilDokterPerLayanan(rootD, idTujuan, true) == 0) {
            cout << "   (belum ada dokter aktif)" << endl;
            lanjut = false;
        }
    }

    if (lanjut) {
        valid = false;
        while (!valid && !batal) {
            idDokter = bacaIdBesar("ID dokter (0 = batal): ");
            if (idDokter == "0") {
                batal = true;
            } else {
                dok = searchDokter(rootD, idDokter);
                if (dok == NULL || dok->info.idLayanan != idTujuan || dok->info.status != "aktif") {
                    cout << "ID dokter tidak ada dalam daftar dokter yang tersedia." << endl;
                } else {
                    valid = true;
                }
            }
        }
    }

    if (lanjut && !batal) {
        ambilWaktuSekarang(hariIni, menit);
        jumlahSlot = cariSlotTersedia(LD, idDokter, hariIni, menit, slot, MAKS_SLOT);
        if (jumlahSlot == 0) {
            cout << "Jadwal belum tersedia untuk " << dok->info.nama << " dalam "
                << HORIZON_HARI << " hari ke depan." << endl;
            lanjut = false;
        } else {
            cout << "\nJadwal tersedia (" << HORIZON_HARI << " hari mulai " << formatTanggal(hariIni) << "):" << endl;
            for (i = 0; i < jumlahSlot; i++) {
                cout << (i + 1) << ". " << namaHari(hariDalamMinggu(slot[i].tanggal)) << ", "
                    << formatTanggal(slot[i].tanggal) << " | "
                    << formatJam(slot[i].jamMulai) << "-" << formatJam(slot[i].jamSelesai)
                    << " | sisa kuota " << slot[i].sisaKuota << endl;
            }
        }
    }

    if (lanjut && !batal) {
        valid = false;
        while (!valid && !batal) {
            input = bacaInput("Nomor jadwal (0 = batal): ");
            if (input == "0") {
                batal = true;
            } else if (input.length() > 4 || !hanyaAngka(input)) {
                cout << "Masukkan nomor yang tertera pada daftar." << endl;
            } else {
                nomor = stoi(input);
                if (nomor < 1 || nomor > jumlahSlot) {
                    cout << "Nomor di luar daftar." << endl;
                } else {
                    valid = true;
                }
            }
        }
    }

    if (lanjut && !batal) {
        i = nomor - 1;
        cout << "\n--- Ringkasan booking ---" << endl;
        cout << "Dokter   : " << dok->info.nama << " (" << dok->info.idDokter << ")" << endl;
        cout << "Layanan  : " << lay->info.nama << endl;
        cout << "Tanggal  : " << namaHari(hariDalamMinggu(slot[i].tanggal)) << ", " << formatTanggal(slot[i].tanggal) << endl;
        cout << "Jam      : " << formatJam(slot[i].jamMulai) << "-" << formatJam(slot[i].jamSelesai) << endl;
        if (kel != NULL) {
            cout << "Keluhan  : " << kel->info.nama << endl;
        }
        if (!bacaYaTidak("Konfirmasi booking?")) {
            batal = true;
        }
    }

    if (lanjut && !batal) {
        ambilWaktuSekarang(hariIni, menit);
        hasil = buatBookingBaru(LD, rootD, rootL, idDokter, slot[i].idJadwal, idPasien, hariIni, menit,
                                slot[i].tanggal, pilihan.kodeKeluhan, pilihan.catatan, idBaru, nomorUrut);
        if (hasil == 0) {
            cout << "Booking berhasil. ID booking: " << idBaru << ", nomor urut: " << nomorUrut << endl;
            cout << "Kunjungan: " << formatTanggal(slot[i].tanggal) << " pukul "
                << formatJam(slot[i].jamMulai) << "-" << formatJam(slot[i].jamSelesai) << endl;
        } else if (hasil == 1) {
            cout << "Booking gagal: jadwal tersebut sudah tidak tersedia." << endl;
        } else if (hasil == 2) {
            cout << "Booking gagal: kuota pada tanggal tersebut sudah penuh." << endl;
        } else if (hasil == 3) {
            cout << "Booking gagal: Anda sudah memiliki booking aktif pada layanan dan tanggal yang sama." << endl;
        } else if (hasil == 4) {
            cout << "Booking gagal: kapasitas ID booking penuh." << endl;
        } else {
            cout << "Booking gagal: dokter atau layanan sedang tidak aktif." << endl;
        }
    } else if (batal) {
        cout << "Booking dibatalkan." << endl;
    }
}

int tampilPasienBooking(ListDokter LD, TreePasien rootP, TreeKeluhan rootK, string idDokter) {
    int jumlah = 0;
    int menit = 0;
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    AddrDokter D = cariElmDokter(LD, idDokter);
    AddrJadwal J;
    AddrBooking B;
    NodePasien *np;
    NodeKeluhan *nk;

    ambilWaktuSekarang(hariIni, menit);
    if (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            B = J->child.first;
            while (B != NULL) {
                if (isBookingAktif(B->info, hariIni)) {
                    np = searchPasien(rootP, B->info.idPasien);
                    nk = searchKeluhan(rootK, B->info.kodeKeluhan);
                    cout << B->info.idBooking << " | " << formatTanggal(B->info.tanggalKunjungan)
                        << " | " << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai)
                        << " | no. " << B->info.nomorUrut
                        << " | " << (np != NULL ? np->info.nama : B->info.idPasien)
                        << " | " << (nk != NULL ? nk->info.nama : B->info.kodeKeluhan)
                        << " | " << B->info.catatan << endl;
                    jumlah++;
                }
                B = B->next;
            }
            J = J->next;
        }
    }
    return jumlah;
}

int tampilRiwayatBooking(ListDokter LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPasien) {
    int jumlah = 0;
    int menit = 0;
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    AddrDokter D;
    AddrJadwal J;
    AddrBooking B;
    NodeDokter *nd;
    NodeLayanan *nl;
    NodeKeluhan *nk;
    string status;

    ambilWaktuSekarang(hariIni, menit);
    D = LD.first;
    while (D != NULL) {
        nd = searchDokter(rootD, D->idDokter);
        nl = NULL;
        if (nd != NULL) {
            nl = searchLayanan(rootL, nd->info.idLayanan);
        }
        J = D->child.first;
        while (J != NULL) {
            B = J->child.first;
            while (B != NULL) {
                if (B->info.idPasien == idPasien) {
                    nk = searchKeluhan(rootK, B->info.kodeKeluhan);
                    status = B->info.status;
                    if (status == "aktif" && selisihHari(B->info.tanggalKunjungan, hariIni) < 0) {
                        status = "aktif (tanggal terlewati)";
                    }
                    cout << B->info.idBooking << " | " << formatTanggal(B->info.tanggalKunjungan)
                        << " (" << namaHari(J->info.hari) << ") "
                        << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai) << " | ";
                    if (nd != NULL) {
                        cout << nd->info.nama;
                    } else {
                        cout << D->idDokter;
                    }
                    cout << " | ";
                    if (nl != NULL) {
                        cout << nl->info.nama;
                    } else {
                        cout << "-";
                    }
                    cout << " | ";
                    if (nk != NULL) {
                        cout << nk->info.nama;
                    } else {
                        cout << B->info.kodeKeluhan;
                    }
                    cout << " | no. " << B->info.nomorUrut << " | " << status << endl;
                    jumlah++;
                }
                B = B->next;
            }
            J = J->next;
        }
        D = D->next;
    }
    return jumlah;
}

void prosesBatalBooking(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPasien) {
    string id;
    int jumlah, hasil, menit = 0;
    Tanggal hariIni = buatTanggal(1, 1, 2000);

    cout << "\n=== BATALKAN BOOKING ===" << endl;
    cout << "ID | tanggal | jam | dokter | layanan | keluhan | no. urut | status" << endl;
    jumlah = tampilRiwayatBooking(LD, rootD, rootL, rootK, idPasien);
    if (jumlah == 0) {
        cout << "Anda belum memiliki booking." << endl;
    } else {
        id = bacaIdBesar("ID booking yang dibatalkan (0 = batal): ");
        if (id == "0") {
            cout << "Pembatalan dibatalkan." << endl;
        } else if (bacaYaTidak("Yakin membatalkan booking " + id + "?")) {
            ambilWaktuSekarang(hariIni, menit);
            hasil = batalkanBookingPasien(LD, id, idPasien, hariIni);
            if (hasil == 0) {
                cout << "Booking berhasil dibatalkan. Data tetap tersimpan sebagai riwayat dan kuota tersedia kembali." << endl;
            } else if (hasil == 1) {
                cout << "Booking tidak ditemukan." << endl;
            } else if (hasil == 2) {
                cout << "Hanya booking berstatus aktif yang dapat dibatalkan." << endl;
            } else {
                cout << "Booking tidak dapat dibatalkan karena tanggal kunjungan sudah lewat." << endl;
            }
        } else {
            cout << "Pembatalan dibatalkan." << endl;
        }
    }
}