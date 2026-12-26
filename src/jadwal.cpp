#include <iostream>
#include "jadwal.h"
#include "user.h"
using namespace std;

/* ===== ADT List dasar: ListJadwal ===== */

void createListJadwal(ListJadwal &L) {
    L.first = NULL;
}

bool isEmptyListJadwal(ListJadwal L) {
    return L.first == NULL;
}

AddrJadwal alokasiJadwal(Jadwal j) {
    AddrJadwal baru = new ElmJadwal;
    baru->info = j;
    baru->next = NULL;
    createListBooking(baru->child);
    return baru;
}

void dealokasiJadwal(AddrJadwal &P) {
    delete P;
    P = NULL;
}

void insertLastJadwal(ListJadwal &L, AddrJadwal P) {
    AddrJadwal Q;
    if (L.first == NULL) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirstJadwal(ListJadwal &L, AddrJadwal &P) {
    P = L.first;
    if (P != NULL) {
        L.first = P->next;
        P->next = NULL;
    }
}

void deleteAfterJadwal(AddrJadwal Prec, AddrJadwal &P) {
    P = NULL;
    if (Prec != NULL) {
        P = Prec->next;
        if (P != NULL) {
            Prec->next = P->next;
            P->next = NULL;
        }
    }
}

/* ===== ADT List dasar: ListDokter ===== */

void createListDokter(ListDokter &L) {
    L.first = NULL;
}

bool isEmptyListDokter(ListDokter L) {
    return L.first == NULL;
}

AddrDokter alokasiElmDokter(string idDokter) {
    AddrDokter baru = new ElmDokter;
    baru->idDokter = idDokter;
    baru->next = NULL;
    createListJadwal(baru->child);
    return baru;
}

void dealokasiElmDokter(AddrDokter &P) {
    delete P;
    P = NULL;
}

void insertLastDokter(ListDokter &L, AddrDokter P) {
    AddrDokter Q;
    if (L.first == NULL) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirstDokter(ListDokter &L, AddrDokter &P) {
    P = L.first;
    if (P != NULL) {
        L.first = P->next;
        P->next = NULL;
    }
}

void deleteAfterDokter(AddrDokter Prec, AddrDokter &P) {
    P = NULL;
    if (Prec != NULL) {
        P = Prec->next;
        if (P != NULL) {
            Prec->next = P->next;
            P->next = NULL;
        }
    }
}

/* ===== Primitif turunan ===== */

AddrDokter cariElmDokter(ListDokter LD, string idDokter) {
    AddrDokter D = LD.first;
    while (D != NULL && D->idDokter != idDokter) {
        D = D->next;
    }
    return D;
}

AddrJadwal cariJadwalDiList(ListJadwal L, string idJadwal) {
    AddrJadwal J = L.first;
    while (J != NULL && J->info.idJadwal != idJadwal) {
        J = J->next;
    }
    return J;
}

AddrJadwal cariJadwalGlobal(ListDokter LD, string idJadwal, AddrDokter &dok) {
    AddrJadwal hasil = NULL;
    AddrDokter D = LD.first;
    dok = NULL;
    while (D != NULL && hasil == NULL) {
        hasil = cariJadwalDiList(D->child, idJadwal);
        if (hasil != NULL) {
            dok = D;
        }
        D = D->next;
    }
    return hasil;
}

int nomorJadwalTerbesar(ListDokter LD) {
    int terbesar = 0;
    int nomor;
    AddrDokter D = LD.first;
    AddrJadwal J;
    while (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            if (J->info.idJadwal.length() > 2) {
                nomor = stoi(J->info.idJadwal.substr(2));
                if (nomor > terbesar) {
                    terbesar = nomor;
                }
            }
            J = J->next;
        }
        D = D->next;
    }
    return terbesar;
}

int nomorBookingTerbesar(ListDokter LD) {
    int terbesar = 0;
    int nomor;
    AddrDokter D = LD.first;
    AddrJadwal J;
    while (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            nomor = nomorBookingTerbesarList(J->child);
            if (nomor > terbesar) {
                terbesar = nomor;
            }
            J = J->next;
        }
        D = D->next;
    }
    return terbesar;
}

bool jadwalBentrok(ListJadwal L, int hari, int mulai, int selesai, string idKecuali) {
    bool bentrok = false;
    AddrJadwal P = L.first;
    while (P != NULL && !bentrok) {
        if (P->info.idJadwal != idKecuali && P->info.status == "aktif" && P->info.hari == hari
            && mulai < P->info.jamSelesai && P->info.jamMulai < selesai) {
            bentrok = true;
        }
        P = P->next;
    }
    return bentrok;
}

int jumlahJadwalDokter(ListDokter LD, string idDokter) {
    int jumlah = 0;
    AddrJadwal J;
    AddrDokter D = cariElmDokter(LD, idDokter);
    if (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            jumlah++;
            J = J->next;
        }
    }
    return jumlah;
}

int jumlahBookingAktifDokter(ListDokter LD, string idDokter, Tanggal hariIni) {
    int jumlah = 0;
    AddrJadwal J;
    AddrDokter D = cariElmDokter(LD, idDokter);
    if (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            jumlah = jumlah + jumlahBookingAktifList(J->child, hariIni);
            J = J->next;
        }
    }
    return jumlah;
}

int jumlahBookingPasien(ListDokter LD, string idPasien) {
    int jumlah = 0;
    AddrDokter D = LD.first;
    AddrJadwal J;
    while (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            jumlah = jumlah + jumlahBookingPasienList(J->child, idPasien);
            J = J->next;
        }
        D = D->next;
    }
    return jumlah;
}

int jumlahBookingDenganKeluhan(ListDokter LD, string kode) {
    int jumlah = 0;
    AddrDokter D = LD.first;
    AddrJadwal J;
    while (D != NULL) {
        J = D->child.first;
        while (J != NULL) {
            jumlah = jumlah + jumlahBookingKeluhanList(J->child, kode);
            J = J->next;
        }
        D = D->next;
    }
    return jumlah;
}

int sisaKuota(AddrJadwal J, Tanggal t) {
    int sisa = J->info.kuotaMaks - jumlahBookingTerpakai(J->child, t);
    if (sisa < 0) {
        sisa = 0;
    }
    return sisa;
}

/* ===== Penghapusan berdasarkan ID (komposisi deleteFirst / deleteAfter) ===== */

/* I.S. : L terdefinisi.  F.S. : jika ada, jadwal berisi id dilepas dan didealokasi, berhasil = true.
   Pra-syarat: child jadwal target kosong (dijamin oleh pemanggil). */
static void hapusJadwalDariList(ListJadwal &L, string id, bool &berhasil) {
    AddrJadwal P = NULL;
    AddrJadwal Prec;
    berhasil = false;
    if (L.first != NULL) {
        if (L.first->info.idJadwal == id) {
            deleteFirstJadwal(L, P);
            berhasil = true;
        } else {
            Prec = L.first;
            while (Prec->next != NULL && Prec->next->info.idJadwal != id) {
                Prec = Prec->next;
            }
            if (Prec->next != NULL) {
                deleteAfterJadwal(Prec, P);
                berhasil = true;
            }
        }
    }
    if (P != NULL) {
        dealokasiJadwal(P);
    }
}

/* I.S. : LD terdefinisi.  F.S. : jika ada, elemen dokter berisi id dilepas dan didealokasi.
   Pra-syarat: child elemen target kosong. */
static void hapusElmDokterById(ListDokter &LD, string id) {
    AddrDokter P = NULL;
    AddrDokter Prec;
    if (LD.first != NULL) {
        if (LD.first->idDokter == id) {
            deleteFirstDokter(LD, P);
        } else {
            Prec = LD.first;
            while (Prec->next != NULL && Prec->next->idDokter != id) {
                Prec = Prec->next;
            }
            if (Prec->next != NULL) {
                deleteAfterDokter(Prec, P);
            }
        }
    }
    if (P != NULL) {
        dealokasiElmDokter(P);
    }
}

/* ===== Pengelolaan jadwal ===== */

int tambahJadwalDokter(ListDokter &LD, string idDokter, int hari, int mulai, int selesai, int kuota, string &idBaru) {
    int hasil = 0;
    int nomor;
    AddrDokter D = cariElmDokter(LD, idDokter);
    AddrDokter baruD;
    AddrJadwal baruJ;
    Jadwal j;

    idBaru = "";
    if (D != NULL && jadwalBentrok(D->child, hari, mulai, selesai, "")) {
        hasil = 1;
    } else {
        nomor = nomorJadwalTerbesar(LD) + 1;
        if (nomor > 999) {
            hasil = 2;
        } else {
            if (D == NULL) {
                baruD = alokasiElmDokter(idDokter);
                insertLastDokter(LD, baruD);
                D = baruD;
            }
            j.idJadwal = buatId("JD", nomor);
            j.hari = hari;
            j.jamMulai = mulai;
            j.jamSelesai = selesai;
            j.kuotaMaks = kuota;
            j.status = "aktif";
            baruJ = alokasiJadwal(j);
            insertLastJadwal(D->child, baruJ);
            idBaru = j.idJadwal;
        }
    }
    return hasil;
}

int ubahJadwal(ListDokter &LD, string idJadwal, int hari, int mulai, int selesai, int kuota) {
    int hasil = 0;
    AddrDokter D;
    AddrJadwal J = cariJadwalGlobal(LD, idJadwal, D);
    if (J == NULL) {
        hasil = 1;
    } else if (jumlahBookingList(J->child) > 0) {
        hasil = 2;
    } else if (J->info.status == "aktif" && jadwalBentrok(D->child, hari, mulai, selesai, idJadwal)) {
        hasil = 3;
    } else {
        J->info.hari = hari;
        J->info.jamMulai = mulai;
        J->info.jamSelesai = selesai;
        J->info.kuotaMaks = kuota;
    }
    return hasil;
}

int ubahStatusJadwal(ListDokter &LD, string idJadwal, string statusBaru, Tanggal hariIni) {
    int hasil = 0;
    AddrDokter D;
    AddrJadwal J = cariJadwalGlobal(LD, idJadwal, D);
    if (J == NULL) {
        hasil = 1;
    } else if (statusBaru == "nonaktif" && jumlahBookingAktifList(J->child, hariIni) > 0) {
        hasil = 2;
    } else if (statusBaru == "aktif" && J->info.status == "nonaktif"
            && jadwalBentrok(D->child, J->info.hari, J->info.jamMulai, J->info.jamSelesai, idJadwal)) {
        hasil = 3;
    } else {
        J->info.status = statusBaru;
    }
    return hasil;
}

int hapusJadwal(ListDokter &LD, string idJadwal) {
    int hasil = 0;
    bool ok;
    string idDokter;
    AddrDokter D;
    AddrJadwal J = cariJadwalGlobal(LD, idJadwal, D);
    if (J == NULL) {
        hasil = 1;
    } else if (jumlahBookingList(J->child) > 0) {
        hasil = 2;
    } else {
        idDokter = D->idDokter;
        hapusJadwalDariList(D->child, idJadwal, ok);
        if (isEmptyListJadwal(D->child)) {
            hapusElmDokterById(LD, idDokter);
        }
    }
    return hasil;
}

void tampilDetailJadwal(AddrJadwal J) {
    if (J != NULL) {
        cout << "ID jadwal : " << J->info.idJadwal << endl;
        cout << "Hari      : " << namaHari(J->info.hari) << endl;
        cout << "Jam       : " << formatJam(J->info.jamMulai) << " - " << formatJam(J->info.jamSelesai) << endl;
        cout << "Kuota     : " << J->info.kuotaMaks << " per tanggal" << endl;
        cout << "Status    : " << J->info.status << endl;
        cout << "Booking   : " << jumlahBookingList(J->child) << " (semua status)" << endl;
    }
}

void tampilSemuaJadwal(ListDokter LD, TreeDokter rootD) {
    AddrDokter D = LD.first;
    AddrJadwal J;
    NodeDokter *nd;
    while (D != NULL) {
        nd = searchDokter(rootD, D->idDokter);
        cout << D->idDokter << " | ";
        if (nd != NULL) {
            cout << nd->info.nama << " (" << nd->info.status << ")";
        } else {
            cout << "(data dokter tidak ditemukan)";
        }
        cout << endl;
        J = D->child.first;
        while (J != NULL) {
            cout << "   " << J->info.idJadwal << " | " << namaHari(J->info.hari) << " | "
                << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai)
                << " | kuota " << J->info.kuotaMaks << " | " << J->info.status
                << " | booking: " << jumlahBookingList(J->child) << endl;
            J = J->next;
        }
        D = D->next;
    }
}

static int tampilJadwalDokterLayanan(ListDokter LD, TreeDokter root, string idLayanan) {
    int jumlah = 0;
    int jumlahJadwal = 0;
    if (root != NULL) {
        jumlah = tampilJadwalDokterLayanan(LD, root->left, idLayanan);
        if (root->info.idLayanan == idLayanan && root->info.status == "aktif") {
            cout << "  " << root->info.idDokter << " | " << root->info.nama << endl;
            AddrDokter D = cariElmDokter(LD, root->info.idDokter);
            if (D != NULL) {
                AddrJadwal J = D->child.first;
                while (J != NULL) {
                    if (J->info.status == "aktif") {
                        cout << "     " << namaHari(J->info.hari) << " | "
                            << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai)
                            << " | kuota " << J->info.kuotaMaks << endl;
                        jumlahJadwal++;
                    }
                    J = J->next;
                }
            }
            if (jumlahJadwal == 0) {
                cout << "     (belum ada jadwal aktif)" << endl;
            }
            jumlah++;
        }
        jumlah = jumlah + tampilJadwalDokterLayanan(LD, root->right, idLayanan);
    }
    return jumlah;
}

void tampilJadwalPerLayanan(ListDokter LD, TreeDokter rootD, TreeLayanan rootL) {
    if (rootL != NULL) {
        tampilJadwalPerLayanan(LD, rootD, rootL->left);
        if (rootL->info.status == "aktif") {
            cout << "\n" << rootL->info.nama << endl;
            if (tampilJadwalDokterLayanan(LD, rootD, rootL->info.idLayanan) == 0) {
                cout << "  (belum ada dokter aktif)" << endl;
            }
        }
        tampilJadwalPerLayanan(LD, rootD, rootL->right);
    }
}

void tampilJadwalMilikDokter(ListDokter LD, string idDokter) {
    AddrDokter D = cariElmDokter(LD, idDokter);
    if (D == NULL || D->child.first == NULL) {
        cout << "Belum ada jadwal periksa." << endl;
    } else {
        AddrJadwal J = D->child.first;
        while (J != NULL) {
            cout << J->info.idJadwal << " | " << namaHari(J->info.hari) << " | "
                << formatJam(J->info.jamMulai) << "-" << formatJam(J->info.jamSelesai)
                << " | kuota " << J->info.kuotaMaks << " | " << J->info.status << endl;
            J = J->next;
        }
    }
}

void isiDataAwalJadwal(ListDokter &LD) {
    string idDok[10] = {"DK001", "DK001", "DK002", "DK002", "DK003", "DK003", "DK004", "DK004", "DK005", "DK005"};
    int hari[10]     = {1, 3, 2, 4, 1, 4, 3, 6, 2, 5};
    int mulai[10]    = {480, 480, 540, 540, 780, 780, 600, 480, 780, 540};
    int selesai[10]  = {720, 720, 780, 780, 1020, 1020, 840, 660, 1020, 720};
    int kuota[10]    = {10, 10, 6, 6, 5, 5, 5, 4, 5, 5};
    string idBaru;
    int i;
    for (i = 0; i < 10; i++) {
        tambahJadwalDokter(LD, idDok[i], hari[i], mulai[i], selesai[i], kuota[i], idBaru);
    }
}

/* ===== Ketersediaan dan booking ===== */

int cariSlotTersedia(ListDokter LD, string idDokter, Tanggal hariIni, int menitSekarang, SlotJadwal slot[], int maks) {
    int jumlah = 0;
    int d, hari, sisa;
    Tanggal tgl;
    AddrJadwal J;
    bool tampil;
    AddrDokter D = cariElmDokter(LD, idDokter);
    if (D != NULL) {
        for (d = 0; d < HORIZON_HARI && jumlah < maks; d++) {
            tgl = tambahHari(hariIni, d);
            hari = hariDalamMinggu(tgl);
            J = D->child.first;
            while (J != NULL && jumlah < maks) {
                if (J->info.status == "aktif" && J->info.hari == hari) {
                    tampil = (d > 0 || menitSekarang < J->info.jamSelesai);
                    sisa = sisaKuota(J, tgl);
                    if (tampil && sisa > 0) {
                        slot[jumlah].tanggal = tgl;
                        slot[jumlah].idJadwal = J->info.idJadwal;
                        slot[jumlah].jamMulai = J->info.jamMulai;
                        slot[jumlah].jamSelesai = J->info.jamSelesai;
                        slot[jumlah].sisaKuota = sisa;
                        jumlah++;
                    }
                }
                J = J->next;
            }
        }
    }
    return jumlah;
}

/* I.S. : LD, rootD terdefinisi.
   F.S. : true jika pasien punya booking berstatus "aktif" pada tanggal t di dokter mana pun pada layanan idLayanan. */
static bool pasienPunyaBookingAktifDiLayanan(ListDokter LD, TreeDokter rootD, string idPasien,
                                            string idLayanan, Tanggal t) {
    bool ada = false;
    AddrDokter D = LD.first;
    AddrJadwal J;
    NodeDokter *nd;
    while (D != NULL && !ada) {
        nd = searchDokter(rootD, D->idDokter);
        if (nd != NULL && nd->info.idLayanan == idLayanan) {
            J = D->child.first;
            while (J != NULL && !ada) {
                ada = punyaBookingAktifPasienTanggal(J->child, idPasien, t);
                J = J->next;
            }
        }
        D = D->next;
    }
    return ada;
}

int buatBookingBaru(ListDokter &LD, TreeDokter rootD, TreeLayanan rootL, string idDokter, string idJadwal,
                    string idPasien, Tanggal hariIni, int menitSekarang, Tanggal tglKunjungan,
                    string kodeKeluhan, string catatan, string &idBaru, int &nomorUrut, string idBookingAsal) {
    int hasil = 0;
    int nomor;
    int selisih = selisihHari(tglKunjungan, hariIni);
    AddrDokter D = cariElmDokter(LD, idDokter);
    AddrJadwal J = NULL;
    NodeDokter *nd = searchDokter(rootD, idDokter);
    NodeLayanan *nl = NULL;
    Booking b;
    AddrBooking P;

    idBaru = "";
    nomorUrut = 0;
    if (D != NULL) {
        J = cariJadwalDiList(D->child, idJadwal);
    }
    if (nd != NULL) {
        nl = searchLayanan(rootL, nd->info.idLayanan);
    }

    if (J == NULL || nd == NULL || nl == NULL) {
        hasil = 1;
    } else if (nd->info.status != "aktif" || nl->info.status != "aktif") {
        hasil = 5;
    } else if (J->info.status != "aktif" || selisih < 0 || selisih >= HORIZON_HARI
            || hariDalamMinggu(tglKunjungan) != J->info.hari
            || (selisih == 0 && menitSekarang >= J->info.jamSelesai)) {
        hasil = 1;
    } else if (sisaKuota(J, tglKunjungan) <= 0) {
        hasil = 2;
    } else if (pasienPunyaBookingAktifDiLayanan(LD, rootD, idPasien, nd->info.idLayanan, tglKunjungan)) {
        hasil = 3;
    } else {
        nomor = nomorBookingTerbesar(LD) + 1;
        if (nomor > 999) {
            hasil = 4;
        } else {
            b.idBooking = buatId("BK", nomor);
            b.idPasien = idPasien;
            b.tanggalBooking = hariIni;
            b.tanggalKunjungan = tglKunjungan;
            b.kodeKeluhan = kodeKeluhan;
            b.catatan = catatan;
            b.nomorUrut = jumlahBookingTanggal(J->child, tglKunjungan) + 1;
            b.status = "aktif";
            b.idBookingAsal = idBookingAsal;
            P = alokasiBooking(b);
            insertFirstBooking(J->child, P);
            idBaru = b.idBooking;
            nomorUrut = b.nomorUrut;
        }
    }
    return hasil;
}

int batalkanBookingPasien(ListDokter &LD, string idBooking, string idPasien, Tanggal hariIni) {
    int hasil = 0;
    AddrBooking B = NULL;
    AddrDokter D = LD.first;
    AddrJadwal J;
    while (D != NULL && B == NULL) {
        J = D->child.first;
        while (J != NULL && B == NULL) {
            B = cariBooking(J->child, idBooking);
            J = J->next;
        }
        D = D->next;
    }
    if (B == NULL || B->info.idPasien != idPasien) {
        hasil = 1;
    } else if (B->info.status != "aktif") {
        hasil = 2;
    } else if (selisihHari(B->info.tanggalKunjungan, hariIni) < 0) {
        hasil = 3;
    } else {
        batalkanBooking(B);
    }
    return hasil;
}