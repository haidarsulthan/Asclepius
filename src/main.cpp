#include <iostream>
#include "admin.h"
#include "jadwal.h"
#include "pilihKeluhan.h"
#include "alurBooking.h"
using namespace std;


void fiturMenyusul(string namaFitur) {
    cout << "[" << namaFitur << "] belum tersedia (menyusul)." << endl;
}

void dashboardAdmin(TreeUser &rootU, TreePasien &rootP, TreeDokter &rootD,
        TreeLayanan &rootL, TreeKeluhan &rootK, ListDokter &LD, User u) {
    string pilih;
    do {
        cout << "\n=== DASHBOARD ADMIN (" << u.username << ") ===" << endl;
        cout << "1. Buat akun Perawat" << endl;
        cout << "2. Lihat daftar akun" << endl;
        cout << "3. Kelola Pasien" << endl;
        cout << "4. Kelola Dokter" << endl;
        cout << "5. Kelola Layanan" << endl;
        cout << "6. Kelola Keluhan" << endl;
        cout << "7. Kelola Jadwal Dokter" << endl;
        cout << "8. Lihat Booking" << endl;
        cout << "9. Laporan" << endl;
        cout << "0. Logout" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            tambahAkunPerawat(rootU);
        } else if (pilih == "2") {
            cout << "\nusername | role | ID" << endl;
            tampilUser(rootU);
        } else if (pilih == "3") {
            menuKelolaPasien(rootP, rootU, LD);
        } else if (pilih == "4") {
            menuKelolaDokter(rootD, rootL, rootU, LD);
        } else if (pilih == "5") {
            menuKelolaLayanan(rootL, rootK, rootD);
        } else if (pilih == "6") {
            menuKelolaKeluhan(rootK, rootL, LD);
        } else if (pilih == "7") {
            menuKelolaJadwal(LD, rootD);
        } else if (pilih == "8") {
            menuLihatBooking(LD, rootP, rootD, rootL, rootK);
        } else if (pilih == "9") {
            menuLaporan(LD, rootP, rootD, rootL, rootK);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
    cout << "Logout berhasil." << endl;
}

void dashboardDokter(ListDokter &LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL,TreeKeluhan rootK, User u)  {
    string pilih;
    NodeDokter *dataDokter = searchDokter(rootD, u.idPenghubung);
    NodeLayanan *lay = NULL;
    if (dataDokter != NULL) {
        lay = searchLayanan(rootL, dataDokter->info.idLayanan);
    }
    do {
        cout << "\n=== DASHBOARD DOKTER ===" << endl;
        if (dataDokter != NULL) {
            cout << "Selamat datang, " << dataDokter->info.nama;
            if (dataDokter->info.spesialisasi != "-") {
                cout << ", " << dataDokter->info.spesialisasi;
            }
            cout << " (" << dataDokter->info.idDokter << ")" << endl;
            if (lay != NULL) {
                cout << "Bertugas di: " << lay->info.nama << endl;
            }
        }
        cout << "1. Lihat jadwal periksa" << endl;
        cout << "2. Lihat pasien yang booking" << endl;
        cout << "3. Tandai booking selesai" << endl;
        cout << "4. Rujuk pasien" << endl;
        cout << "5. Riwayat booking" << endl;
        cout << "0. Logout" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            cout << "\n--- Jadwal periksa ---" << endl;
            tampilJadwalMilikDokter(LD, u.idPenghubung);
        } else if (pilih == "2") {
            cout << "\n--- Pasien yang booking ---" << endl;
            if (tampilPasienBooking(LD, rootP, rootK, u.idPenghubung) == 0) {
            cout << "Belum ada pasien yang booking." << endl;
            }
        } else if (pilih == "3") {
            prosesSelesaiBooking(LD, u.idPenghubung);
        } else if (pilih == "4") {
            prosesAlihkanPasien(LD, rootP, rootD, rootL, u.idPenghubung);
        } else if (pilih == "5") {
            cout << "\n--- Riwayat booking ---" << endl;
            if (tampilRiwayatDokter(LD, rootP, u.idPenghubung) == 0) {
                cout << "Belum ada riwayat booking." << endl;
            }
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
    cout << "Logout berhasil." << endl;
}

void dashboardPasien(TreePasien rootP, TreeLayanan rootL, TreeDokter rootD,
                    TreeKeluhan rootK, ListDokter &LD, User u) {
    string pilih;
    NodePasien *dataPasien = searchPasien(rootP, u.idPenghubung);
    PilihanKeluhan pilihan;
    resetPilihan(pilihan);
    do {
        cout << "\n=== DASHBOARD PASIEN ===" << endl;
        if (dataPasien != NULL) {
            cout << "Selamat datang, " << dataPasien->info.nama
                << " (" << dataPasien->info.idPasien << ")" << endl;
        }
        tampilPilihanSingkat(pilihan, rootK, rootL);
        cout << "1. Pilih keluhan" << endl;
        cout << "2. Lihat layanan dan dokter" << endl;
        cout << "3. Booking jadwal periksa" << endl;
        cout << "4. Riwayat booking" << endl;
        cout << "5. Batalkan booking" << endl;
        cout << "0. Logout" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            pilihKeluhan(rootK, rootL, rootD, pilihan);
        } else if (pilih == "2") {
            cout << "\n--- Layanan dan dokter yang tersedia ---" << endl;
            tampilLayananDenganDokter(rootL, rootD);
        } else if (pilih == "3") {
            if (!sudahMemilih(pilihan)) {
                cout << "Pilih keluhan terlebih dahulu (menu 1)." << endl;
            } else {
                cout << "\nBooking akan memakai pilihan berikut:" << endl;
                tampilPilihan(pilihan, rootK, rootL);
                prosesBooking(LD, rootD, rootL, rootK, u.idPenghubung, pilihan);
            }
        } else if (pilih == "4") {
            cout << "\n--- Riwayat booking ---" << endl;
            cout << "ID | tanggal | jam | dokter | layanan | keluhan | no. urut | status |" << endl;
            if (tampilRiwayatBooking(LD, rootD, rootL, rootK, u.idPenghubung) == 0){
                cout << "Belum ada riwayat booking." << endl;
            }
        } else if (pilih == "5") {
            prosesBatalBooking(LD, rootD, rootL, rootK, u.idPenghubung);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
    cout << "Logout berhasil." << endl;
}

void dashboardPerawat(ListDokter &LD, TreePasien rootP, TreeDokter rootD, TreeLayanan rootL, User u) {
    string pilih;
    do {
        cout << "\n=== DASHBOARD PERAWAT (" << u.username << ", " << u.idPenghubung << ") ===" << endl;
        cout << "1. Lihat jadwal dokter per layanan" << endl;
        cout << "2. Lihat booking per layanan dan tanggal" << endl;
        cout << "3. Alihkan pasien ke layanan lain" << endl;
        cout << "0. Logout" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            cout << "\n--- Jadwal dokter per layanan ---";
            tampilJadwalPerLayanan(LD, rootD, rootL);
        } else if (pilih == "2") {
            lihatBookingLayananTanggal(LD, rootP, rootD, rootL);
        } else if (pilih == "3") {
            prosesAlihkanPasien(LD, rootP, rootD, rootL);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
    cout << "Logout berhasil." << endl;
}

int main() {
    TreeUser rootU;
    TreePasien rootP;
    TreeDokter rootD;
    TreeLayanan rootL;
    TreeKeluhan rootK;
    User userAktif;
    bool berhasil;
    string pilih;
    ListDokter LD;

    createTreeUser(rootU);
    createTreePasien(rootP);
    createTreeDokter(rootD);
    createTreeLayanan(rootL);
    createTreeKeluhan(rootK);
    createListDokter(LD);
    isiDataAwalUser(rootU);
    isiDataAwalKlinik(rootL, rootK, rootD, rootU);
    isiDataAwalJadwal(LD);

    do {
        cout << "\n=== KLINIK ASCLEPIUS ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Registrasi Pasien" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            loginUser(rootU, berhasil, userAktif);
            if (berhasil) {
                if (userAktif.role == "Admin") {
                    dashboardAdmin(rootU, rootP, rootD, rootL, rootK, LD, userAktif);
                } else if (userAktif.role == "Dokter") {
                    dashboardDokter(LD, rootP, rootD, rootL, rootK, userAktif);
                } else if (userAktif.role == "Pasien") {
                    dashboardPasien(rootP, rootL, rootD, rootK, LD, userAktif);
                } else if (userAktif.role == "Perawat") {
                    dashboardPerawat(LD, rootP, rootD, rootL, userAktif);
                }
            }
        } else if (pilih == "2") {
            registrasiPasien(rootU, rootP);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");

    cout << "Terima kasih." << endl;
    return 0;
};