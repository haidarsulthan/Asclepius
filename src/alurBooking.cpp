#include <cstdio>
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

void lihatBookingLayananTanggal(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK) {
    string idLayanan, input;
    int dd = 0, mm = 0, yyyy = 0, jumlah = 0;

    cout << "\n--- Booking per layanan dan tanggal ---" << endl;
    tampilLayananAktif(rootL);
    idLayanan = bacaIdBesar("ID layanan (0 = batal): ");
    if (idLayanan == "0") {
        return;
    }
    if (searchLayanan(rootL, idLayanan) == NULL) {
        cout << "Layanan tidak ditemukan." << endl;
        return;
    }
    input = bacaInput("Tanggal (dd-mm-yyyy, 0 = batal): ");
    if (input == "0") {
        return;
    }
    if (sscanf(input.c_str(), "%d-%d-%d", &dd, &mm, &yyyy) != 3 || !isTanggalValid(dd, mm, yyyy)) {
        cout << "Tanggal tidak valid." << endl;
        return;
    }
    Tanggal t = buatTanggal(dd, mm, yyyy);
    for (AddrDokter D = LD.first; D != NULL; D = D->next) {
        NodeDokter *nd = searchDokter(rootD, D->idDokter);
        if (nd != NULL && nd->info.idLayanan == idLayanan) {
            for (AddrJadwal J = D->child.first; J != NULL; J = J->next) {
                for (AddrBooking B = J->child.first; B != NULL; B = B->next) {
                    if (tanggalSama(B->info.tanggalKunjungan, t)) {
                        NodePasien *np = searchPasien(rootP, B->info.idPasien);
                        NodeKeluhan *nk = searchKeluhan(rootK, B->info.kodeKeluhan);
                        cout << B->info.idBooking << " | " << formatJam(J->info.jamMulai) << "-"
                            << formatJam(J->info.jamSelesai) << " | no. " << B->info.nomorUrut
                            << " | " << (np != NULL ? np->info.nama : B->info.idPasien)
                            << " | " << nd->info.nama << " | " << B->info.status
                            << "\n    Keluhan: " << (nk != NULL ? nk->info.nama : B->info.kodeKeluhan)
                            << " | Catatan: " << (B->info.catatan.empty() ? "-" : B->info.catatan) << endl;
                        jumlah++;
                    }
                }
            }
        }
    }
    if (jumlah == 0) {
        cout << "Belum ada booking pada layanan dan tanggal tersebut." << endl;
    }
}

void prosesAlihkanPasien(ListDokter &LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK, string idPerujuk) {
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menit = 0, jumlahSlot, i, nomor = 0, nomorUrut = 0, hasil;
    string idBooking, idLayanan, idDokter, idBaru, input;
    AddrBooking lama = NULL;
    NodeDokter *dokLama = NULL;
    SlotJadwal slot[MAKS_SLOT];

    cout << (idPerujuk.empty() ? "\n--- Alihkan pasien ke layanan lain ---" : "\n--- Rujuk pasien ---") << endl;
    idBooking = bacaIdBesar("ID booking (0 = batal): ");
    if (idBooking == "0") {
        return;
    }
    ambilWaktuSekarang(hariIni, menit);
    for (AddrDokter D = LD.first; D != NULL && lama == NULL; D = D->next) {
        for (AddrJadwal J = D->child.first; J != NULL && lama == NULL; J = J->next) {
            lama = cariBooking(J->child, idBooking);
            if (lama != NULL) {
                dokLama = searchDokter(rootD, D->idDokter);
            }
        }
    }
    if (lama == NULL || dokLama == NULL || lama->info.status != "aktif") {
        cout << "Booking aktif tidak ditemukan." << endl;
        return;
    }
    if (!idPerujuk.empty() && dokLama->info.idDokter != idPerujuk) {
        cout << "Hanya booking pada jadwal Anda yang bisa dirujuk." << endl;
        return;
    }
    NodePasien *np = searchPasien(rootP, lama->info.idPasien);
    cout << "Pasien: " << (np != NULL ? np->info.nama : lama->info.idPasien) << endl;

    NodeKeluhan *nk = searchKeluhan(rootK, lama->info.kodeKeluhan);
    NodeLayanan *asal = searchLayanan(rootL, dokLama->info.idLayanan);
    cout << "Keluhan     : " << (nk != NULL ? nk->info.nama : lama->info.kodeKeluhan) << endl;
    cout << "Catatan     : " << (lama->info.catatan.empty() ? "-" : lama->info.catatan) << endl;
    cout << "Layanan asal: " << (asal != NULL ? asal->info.nama : dokLama->info.idLayanan) << endl;

    tampilLayananAktif(rootL);
    idLayanan = bacaIdBesar("ID layanan tujuan (0 = batal): ");
    if (idLayanan == "0") {
        return;
    }
    NodeLayanan *lay = searchLayanan(rootL, idLayanan);
    if (lay == NULL || lay->info.status != "aktif" || idLayanan == dokLama->info.idLayanan) {
        cout << "Layanan tujuan harus aktif dan berbeda dari layanan asal." << endl;
        return;
    }
    if (tampilDokterPerLayanan(rootD, idLayanan, true) == 0) {
        cout << "Belum ada dokter aktif." << endl;
        return;
    }
    idDokter = bacaIdBesar("ID dokter (0 = batal): ");
    if (idDokter == "0") {
        return;
    }
    NodeDokter *dok = searchDokter(rootD, idDokter);
    if (dok == NULL || dok->info.idLayanan != idLayanan || dok->info.status != "aktif") {
        cout << "Dokter tidak ada dalam daftar." << endl;
        return;
    }
    jumlahSlot = cariSlotTersedia(LD, idDokter, hariIni, menit, slot, MAKS_SLOT);
    if (jumlahSlot == 0) {
        cout << "Tidak ada jadwal tersedia." << endl;
        return;
    }
    for (i = 0; i < jumlahSlot; i++) {
        cout << (i + 1) << ". " << namaHari(hariDalamMinggu(slot[i].tanggal)) << ", "
            << formatTanggal(slot[i].tanggal) << " | " << formatJam(slot[i].jamMulai) << "-"
            << formatJam(slot[i].jamSelesai) << " | sisa kuota " << slot[i].sisaKuota << endl;
    }
    input = bacaInput("Nomor jadwal (0 = batal): ");
    if (input.length() <= 4 && hanyaAngka(input)) {
        nomor = stoi(input);
    }
    if (nomor < 1 || nomor > jumlahSlot) {
        cout << "Pengalihan dibatalkan." << endl;
        return;
    }
    if (!bacaYaTidak("Lanjutkan? Booking asal akan ditandai dirujuk.")) {
        cout << "Pengalihan dibatalkan." << endl;
        return;
    }
    i = nomor - 1;
    ambilWaktuSekarang(hariIni, menit);
    hasil = buatBookingBaru(LD, rootD, rootL, idDokter, slot[i].idJadwal, lama->info.idPasien,
                            hariIni, menit, slot[i].tanggal, lama->info.kodeKeluhan,
                            lama->info.catatan, idBaru, nomorUrut, idBooking);
    if (hasil == 0) {
        lama->info.status = "dirujuk";
        cout << "Berhasil. ID booking baru: " << idBaru << ", nomor urut: " << nomorUrut << endl;
    } else {
        if (hasil == 2) {
            cout << "Rujukan gagal: kuota jadwal tujuan sudah penuh.";
        } else if (hasil == 3) {
            cout << "Rujukan gagal: pasien sudah punya booking aktif di layanan dan tanggal tersebut.";
        } else if (hasil == 4) {
            cout << "Rujukan gagal: kapasitas ID booking penuh.";
        } else {
            cout << "Rujukan gagal: jadwal, dokter, atau layanan tujuan tidak tersedia.";
        }
        cout << " Booking asal tetap aktif." << endl;
    }
}

void prosesSelesaiBooking(ListDokter &LD, string idDokter) {
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menit = 0;
    AddrDokter D = cariElmDokter(LD, idDokter);
    AddrBooking P = NULL;
    string idBooking = bacaIdBesar("ID booking (0 = batal): ");

    if (idBooking == "0") {
        return;
    }
    ambilWaktuSekarang(hariIni, menit);
    if (D != NULL) {
        for (AddrJadwal J = D->child.first; J != NULL && P == NULL; J = J->next) {
            P = cariBooking(J->child, idBooking);
        }
    }
    if (P == NULL || P->info.status != "aktif") {
        cout << "Booking aktif tidak ditemukan pada jadwal Anda." << endl;
    } else if (selisihHari(P->info.tanggalKunjungan, hariIni) > 0) {
        cout << "Tanggal kunjungan belum tiba." << endl;
    } else if (bacaYaTidak("Tandai " + idBooking + " selesai?")) {
        P->info.status = "selesai";
        cout << "Booking ditandai selesai." << endl;
    }
}

int tampilRiwayatDokter(ListDokter LD, TreePasien rootP, string idDokter) {
    int jumlah = 0;
    AddrDokter D = cariElmDokter(LD, idDokter);
    if (D != NULL) {
        for (AddrJadwal J = D->child.first; J != NULL; J = J->next) {
            for (AddrBooking B = J->child.first; B != NULL; B = B->next) {
                NodePasien *np = searchPasien(rootP, B->info.idPasien);
                cout << B->info.idBooking << " | " << formatTanggal(B->info.tanggalKunjungan)
                    << " | " << (np != NULL ? np->info.nama : B->info.idPasien)
                    << " | " << B->info.status << " | " << B->info.catatan
                    << (B->info.idBookingAsal.empty() ? "" : " | rujukan dari " + B->info.idBookingAsal) << endl;
                jumlah++;
            }
        }
    }
    return jumlah;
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
                    cout << " | no. " << B->info.nomorUrut << " | " << status
                        << (B->info.idBookingAsal.empty() ? "" : " | rujukan dari " + B->info.idBookingAsal) << endl;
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

/* I.S. : data klinik terdefinisi; idPasien kosong = semua pasien.
   F.S. : booking pada layanan idLayanan yang lolos saringan ditampilkan; mengembalikan jumlahnya. */
static int tampilBookingSatuLayanan(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeKeluhan rootK,
                                    string idLayanan, bool hanyaRiwayat, string idPasien, Tanggal hariIni) {
    int jumlah = 0;
    for (AddrDokter D = LD.first; D != NULL; D = D->next) {
        NodeDokter *nd = searchDokter(rootD, D->idDokter);
        if (nd != NULL && nd->info.idLayanan == idLayanan) {
            for (AddrJadwal J = D->child.first; J != NULL; J = J->next) {
                for (AddrBooking B = J->child.first; B != NULL; B = B->next) {
                    bool cocokPasien = idPasien.empty() || B->info.idPasien == idPasien;
                    bool cocokRiwayat = !hanyaRiwayat || !isBookingAktif(B->info, hariIni);
                    if (cocokPasien && cocokRiwayat) {
                        NodePasien *np = searchPasien(rootP, B->info.idPasien);
                        NodeKeluhan *nk = searchKeluhan(rootK, B->info.kodeKeluhan);
                        string status = B->info.status;
                        if (status == "aktif" && !isBookingAktif(B->info, hariIni)) {
                            status = "aktif (tanggal terlewati)";
                        }
                        cout << "  " << B->info.idBooking << " | " << formatTanggal(B->info.tanggalKunjungan)
                            << " " << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai)
                            << " | " << (np != NULL ? np->info.nama : B->info.idPasien)
                            << " | " << nd->info.nama
                            << " | " << (nk != NULL ? nk->info.nama : B->info.kodeKeluhan)
                            << " | no. " << B->info.nomorUrut << " | " << status
                            << (B->info.idBookingAsal.empty() ? "" : " | rujukan dari " + B->info.idBookingAsal)
                            << endl;
                        jumlah++;
                    }
                }
            }
        }
    }
    return jumlah;
}

/* I.S. : data klinik terdefinisi.
   F.S. : booking ditampilkan per layanan (in-order) beserta jumlahnya; total ditambah jumlah tersebut. */
static void tampilBookingPerLayanan(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL,
                                    TreeKeluhan rootK, bool hanyaRiwayat, string idPasien,
                                    Tanggal hariIni, int &total) {
    if (rootL != NULL) {
        tampilBookingPerLayanan(LD, rootP, rootD, rootL->left, rootK, hanyaRiwayat, idPasien, hariIni, total);
        cout << "\n" << rootL->info.nama << endl;
        int jumlah = tampilBookingSatuLayanan(LD, rootP, rootD, rootK, rootL->info.idLayanan,
                                            hanyaRiwayat, idPasien, hariIni);
        cout << "  Jumlah booking: " << jumlah << endl;
        total = total + jumlah;
        tampilBookingPerLayanan(LD, rootP, rootD, rootL->right, rootK, hanyaRiwayat, idPasien, hariIni, total);
    }
}

void menuLihatBooking(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK) {
    string pilih, idPasien;
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menit = 0;
    do {
        cout << "\n=== LIHAT BOOKING ===" << endl;
        cout << "1. Semua booking per layanan" << endl;
        cout << "2. Riwayat booking (sudah tidak aktif)" << endl;
        cout << "3. Booking milik satu pasien" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");
        idPasien = "";
        bool tampil = (pilih == "1" || pilih == "2");

        if (pilih == "3") {
            idPasien = bacaIdBesar("ID pasien (0 = batal): ");
            if (idPasien != "0") {
                if (searchPasien(rootP, idPasien) == NULL) {
                    cout << "Pasien tidak ditemukan." << endl;
                } else {
                    tampil = true;
                }
            }
        } else if (!tampil && pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }

        if (tampil) {
            int total = 0;
            ambilWaktuSekarang(hariIni, menit);
            tampilBookingPerLayanan(LD, rootP, rootD, rootL, rootK, pilih == "2", idPasien, hariIni, total);
            cout << "\nTotal booking: " << total << endl;
        }
    } while (pilih != "0");
}

/* I.S. : data klinik terdefinisi.
   F.S. : true jika idPasien punya minimal satu booking yang tidak "dibatalkan" pada layanan idLayanan. */
static bool pasienPernahDiLayanan(ListDokter LD, TreeDokter rootD, string idPasien, string idLayanan) {
    bool ada = false;
    for (AddrDokter D = LD.first; D != NULL && !ada; D = D->next) {
        NodeDokter *nd = searchDokter(rootD, D->idDokter);
        if (nd != NULL && nd->info.idLayanan == idLayanan) {
            for (AddrJadwal J = D->child.first; J != NULL && !ada; J = J->next) {
                for (AddrBooking B = J->child.first; B != NULL && !ada; B = B->next) {
                    ada = B->info.idPasien == idPasien && B->info.status != "dibatalkan";
                }
            }
        }
    }
    return ada;
}

/* I.S. : data klinik terdefinisi.
   F.S. : mengembalikan jumlah pasien (tanpa hitung ganda) pada layanan idLayanan. */
static int hitungPasienLayanan(TreePasien rootP, ListDokter LD, TreeDokter rootD, string idLayanan) {
    int jumlah = 0;
    if (rootP != NULL) {
        jumlah = hitungPasienLayanan(rootP->left, LD, rootD, idLayanan)
                + hitungPasienLayanan(rootP->right, LD, rootD, idLayanan);
        if (pasienPernahDiLayanan(LD, rootD, rootP->info.idPasien, idLayanan)) {
            jumlah++;
        }
    }
    return jumlah;
}

/* I.S. : data klinik terdefinisi.
   F.S. : rekap jumlah pasien tiap layanan ditampilkan urut ID layanan. */
static void tampilRekapLayanan(TreeLayanan rootL, TreePasien rootP, ListDokter LD, TreeDokter rootD) {
    if (rootL != NULL) {
        tampilRekapLayanan(rootL->left, rootP, LD, rootD);
        cout << rootL->info.idLayanan << " | " << rootL->info.nama << " | "
            << hitungPasienLayanan(rootP, LD, rootD, rootL->info.idLayanan) << " pasien" << endl;
        tampilRekapLayanan(rootL->right, rootP, LD, rootD);
    }
}

/* I.S. : rootP terdefinisi.  F.S. : mengembalikan jumlah seluruh pasien. */
static int hitungSemuaPasien(TreePasien rootP) {
    int jumlah = 0;
    if (rootP != NULL) {
        jumlah = 1 + hitungSemuaPasien(rootP->left) + hitungSemuaPasien(rootP->right);
    }
    return jumlah;
}

/* I.S. : rootP, LD terdefinisi.
   F.S. : mengembalikan jumlah pasien yang punya minimal satu booking tidak "dibatalkan" (tanpa hitung ganda). */
static int hitungPasienBerbooking(TreePasien rootP, ListDokter LD) {
    int jumlah = 0;
    if (rootP != NULL) {
        jumlah = hitungPasienBerbooking(rootP->left, LD) + hitungPasienBerbooking(rootP->right, LD);
        bool ada = false;
        for (AddrDokter D = LD.first; D != NULL && !ada; D = D->next) {
            for (AddrJadwal J = D->child.first; J != NULL && !ada; J = J->next) {
                for (AddrBooking B = J->child.first; B != NULL && !ada; B = B->next) {
                    ada = B->info.idPasien == rootP->info.idPasien && B->info.status != "dibatalkan";
                }
            }
        }
        if (ada) {
            jumlah++;
        }
    }
    return jumlah;
}

void menuLaporan(ListDokter LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, TreeKeluhan rootK) {
    string pilih;
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menit = 0;
    do {
        cout << "\n=== LAPORAN ===" << endl;
        cout << "1. Laporan pasien" << endl;
        cout << "2. Laporan dokter" << endl;
        cout << "3. Laporan layanan" << endl;
        cout << "4. Laporan jadwal" << endl;
        cout << "5. Laporan booking per layanan" << endl;
        cout << "6. Rekap jumlah pasien per layanan" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            cout << "\nID | nama | NIK | telepon" << endl;
            tampilPasien(rootP);
            cout << "Total pasien: " << hitungSemuaPasien(rootP) << endl;
        } else if (pilih == "2") {
            cout << "\nID | nama | layanan | spesialisasi | status" << endl;
            tampilDokter(rootD, rootL);
        } else if (pilih == "3") {
            cout << "\nID | nama | jenis | status" << endl;
            tampilLayanan(rootL);
        } else if (pilih == "4") {
            cout << endl;
            if (isEmptyListDokter(LD)) {
                cout << "(belum ada jadwal)" << endl;
            } else {
                tampilSemuaJadwal(LD, rootD);
            }
        } else if (pilih == "5") {
            int total = 0;
            ambilWaktuSekarang(hariIni, menit);
            tampilBookingPerLayanan(LD, rootP, rootD, rootL, rootK, false, "", hariIni, total);
            cout << "\nTotal booking: " << total << endl;
        } else if (pilih == "6") {
            cout << "\nID | layanan | jumlah pasien" << endl;
            tampilRekapLayanan(rootL, rootP, LD, rootD);
            cout << "Jumlah orang yang pernah booking: " << hitungPasienBerbooking(rootP, LD) << endl;
            cout << "Catatan: satu pasien bisa terhitung di lebih dari satu layanan," << endl;
            cout << "misalnya karena dirujuk." << endl;
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}