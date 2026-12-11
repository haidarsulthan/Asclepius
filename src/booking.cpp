#include "booking.h"
using namespace std;

void createListBooking(ListBooking &L) {
    L.first = NULL;
}

bool isEmptyListBooking(ListBooking L) {
    return L.first == NULL;
}

AddrBooking alokasiBooking(Booking b) {
    AddrBooking baru = new ElmBooking;
    baru->info = b;
    baru->next = NULL;
    return baru;
}

void dealokasiBooking(AddrBooking &P) {
    delete P;
    P = NULL;
}

void insertFirstBooking(ListBooking &L, AddrBooking P) {
    P->next = L.first;
    L.first = P;
}

AddrBooking cariBooking(ListBooking L, string idBooking) {
    AddrBooking P = L.first;
    while (P != NULL && P->info.idBooking != idBooking) {
        P = P->next;
    }
    return P;
}

int jumlahBookingList(ListBooking L) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int jumlahBookingTanggal(ListBooking L, Tanggal t) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (tanggalSama(P->info.tanggalKunjungan, t)) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

int jumlahBookingTerpakai(ListBooking L, Tanggal t) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (tanggalSama(P->info.tanggalKunjungan, t) && P->info.status != "dibatalkan") {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

bool isBookingAktif(Booking b, Tanggal hariIni) {
    return b.status == "aktif" && selisihHari(b.tanggalKunjungan, hariIni) >= 0;
}

int jumlahBookingAktifList(ListBooking L, Tanggal hariIni) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (isBookingAktif(P->info, hariIni)) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

int jumlahBookingPasienList(ListBooking L, string idPasien) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (P->info.idPasien == idPasien) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

int jumlahBookingKeluhanList(ListBooking L, string kode) {
    int jumlah = 0;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (P->info.kodeKeluhan == kode) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

bool punyaBookingAktifPasienTanggal(ListBooking L, string idPasien, Tanggal t) {
    bool ada = false;
    AddrBooking P = L.first;
    while (P != NULL && !ada) {
        if (P->info.idPasien == idPasien && P->info.status == "aktif"
            && tanggalSama(P->info.tanggalKunjungan, t)) {
            ada = true;
        }
        P = P->next;
    }
    return ada;
}

int nomorBookingTerbesarList(ListBooking L) {
    int terbesar = 0;
    int nomor;
    AddrBooking P = L.first;
    while (P != NULL) {
        if (P->info.idBooking.length() > 2) {
            nomor = stoi(P->info.idBooking.substr(2));
            if (nomor > terbesar) {
                terbesar = nomor;
            }
        }
        P = P->next;
    }
    return terbesar;
}

void batalkanBooking(AddrBooking P) {
    P->info.status = "dibatalkan";
}