#include <iostream>
#include <ostream>
#include "admin.h"
#include "jadwal.h"
#include "tanggal.h"
using namespace std;


static string bacaId(string prompt) {
    string s = bacaInput(prompt);
    size_t i;
    for (i = 0; i < s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - 32);
        }
    }
    return s;
}

static void pilihLayananAktif(TreeLayanan rootL, string &idLayanan, bool bolehKosong, bool &batal) {
    bool valid = false;
    NodeLayanan *n;
    batal = false;
    idLayanan = "";
    cout << "Daftar layanan aktif:" << endl;
    tampilLayananAktif(rootL);
    while (!valid && !batal) {
        if (bolehKosong) {
            idLayanan = bacaId("ID layanan (kosong = tetap, 0 = batal): ");
        } else {
            idLayanan = bacaId("ID layanan (0 = batal): ");
        }
        if (idLayanan == "0") {
            batal = true;
        } else if (idLayanan.empty() && bolehKosong) {
            valid = true;
        } else {
            n = searchLayanan(rootL, idLayanan);
            if (n == NULL || n->info.status != "aktif") {
                cout << "ID layanan tidak ditemukan atau tidak aktif." << endl;
            } else {
                valid = true;
            }
        }
    }
}

static void bacaStatusOpsional(string &statusBaru, bool &batal) {
    string s;
    bool valid = false;
    batal = false;
    statusBaru = "";
    while (!valid && !batal) {
        s = bacaInput("Status (1 = aktif, 2 = nonaktif, kosong = tetap, 0 = batal): ");
        if (s == "0") {
            batal = true;
        } else if (s.empty()) {
            valid = true;
        } else if (s == "1") {
            statusBaru = "aktif";
            valid = true;
        } else if (s == "2") {
            statusBaru = "nonaktif";
            valid = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

static void isiLayananSeimbang(TreeLayanan &root, Layanan data[], int awal, int akhir) {
    int tengah;
    if (awal <= akhir) {
        tengah = (awal + akhir) / 2;
        insertLayanan(root, data[tengah]);
        isiLayananSeimbang(root, data, awal, tengah - 1);
        isiLayananSeimbang(root, data, tengah + 1, akhir);
    }
}

static void isiKeluhanSeimbang(TreeKeluhan &root, Keluhan data[], int awal, int akhir) {
    int tengah;
    if (awal <= akhir) {
        tengah = (awal + akhir) / 2;
        insertKeluhan(root, data[tengah]);
        isiKeluhanSeimbang(root, data, awal, tengah - 1);
        isiKeluhanSeimbang(root, data, tengah + 1, akhir);
    }
}

static void isiDokterSeimbang(TreeDokter &root, Dokter data[], int awal, int akhir) {
    int tengah;
    if (awal <= akhir) {
        tengah = (awal + akhir) / 2;
        insertDokter(root, data[tengah]);
        isiDokterSeimbang(root, data, awal, tengah - 1);
        isiDokterSeimbang(root, data, tengah + 1, akhir);
    }
}

void isiDataAwalKlinik(TreeLayanan &rootL, TreeKeluhan &rootK, TreeDokter &rootD, TreeUser &rootU) {
    Layanan lay[5] = {
        {"LY001", "Layanan Umum", "dasar", "Pemeriksaan umum oleh dokter umum (pintu masuk pelayanan)", "aktif"},
        {"LY002", "Layanan Gigi", "spesialistik", "Pemeriksaan dan perawatan gigi oleh dokter gigi spesialis", "aktif"},
        {"LY003", "Layanan Anak", "spesialistik", "Pemeriksaan kesehatan anak oleh dokter spesialis anak", "aktif"},
        {"LY004", "Layanan Mata", "spesialistik", "Pemeriksaan mata oleh dokter spesialis mata", "aktif"},
        {"LY005", "Layanan THT", "spesialistik", "Pemeriksaan telinga, hidung, dan tenggorokan oleh dokter spesialis THT", "aktif"}
    };
    Keluhan kel[19] = {
        {"KL001", "Lainnya / belum tahu", "LY001"},
        {"KL002", "Demam", "LY001"},
        {"KL003", "Batuk dan pilek", "LY001"},
        {"KL004", "Sakit kepala", "LY001"},
        {"KL005", "Nyeri perut", "LY001"},
        {"KL006", "Sakit gigi", "LY002"},
        {"KL007", "Gusi bengkak atau berdarah", "LY002"},
        {"KL008", "Gigi berlubang", "LY002"},
        {"KL009", "Gigi goyang", "LY002"},
        {"KL010", "Anak demam", "LY003"},
        {"KL011", "Imunisasi anak", "LY003"},
        {"KL012", "Gangguan tumbuh kembang", "LY003"},
        {"KL013", "Mata merah", "LY004"},
        {"KL014", "Pandangan kabur", "LY004"},
        {"KL015", "Mata berair", "LY004"},
        {"KL016", "Nyeri tenggorokan", "LY005"},
        {"KL017", "Telinga berdenging", "LY005"},
        {"KL018", "Hidung tersumbat", "LY005"},
        {"KL019", "Gangguan pendengaran", "LY005"}
    };
    Dokter dok[5] = {
        {"DK001", "dokter01", "dr. Andi Pratama", "LY001", "-", "081200000001", "Jl. Melati No. 1", "aktif"},
        {"DK002", "dokter02", "dr. Sari Wulandari", "LY003", "Sp.A", "081200000002", "Jl. Mawar No. 2", "aktif"},
        {"DK003", "dokter03", "drg. Budi Hartono", "LY002", "Sp.KG", "081200000003", "Jl. Kenanga No. 3", "aktif"},
        {"DK004", "dokter04", "dr. Maya Putri", "LY004", "Sp.M", "081200000004", "Jl. Anggrek No. 4", "aktif"},
        {"DK005", "dokter05", "dr. Rizky Ananda", "LY005", "Sp.THT-KL", "081200000005", "Jl. Dahlia No. 5", "aktif"}
        
    };
    int i;
    User u;

    isiLayananSeimbang(rootL, lay, 0, 4);
    isiKeluhanSeimbang(rootK, kel, 0, 18);
    for (i = 0; i < 5; i++) {
        u.username = dok[i].username;
        u.passwordHash = hashPassword(dok[i].username, "dokter123");
        u.role = "Dokter";
        u.idPenghubung = dok[i].idDokter;
        insertUser(rootU, u);
    }
    isiDokterSeimbang(rootD, dok, 0, 4);
}

static void tambahLayanan(TreeLayanan &rootL) {
    Layanan l;
    bool batal = false;
    bool valid = false;
    string pilih;
    int nomor;

    cout << "\n--- Tambah Layanan ---" << endl;
    while (!valid && !batal) {
        l.nama = bacaTeks("Nama layanan (maks. 30 karakter, 0 = batal): ", 30, false, batal);
        if (!batal) {
            if (namaLayananTerdaftar(rootL, l.nama, "")) {
                cout << "Nama layanan sudah ada." << endl;
            } else {
                valid = true;
            }
        }
    }

    valid = false;
    while (!valid && !batal) {
        cout << "Jenis: 1. dasar (dokter umum)  2. spesialistik (dokter spesialis)" << endl;
        pilih = bacaInput("Pilih jenis (0 = batal): ");
        if (pilih == "1") {
            l.jenis = "dasar";
            valid = true;
        } else if (pilih == "2") {
            l.jenis = "spesialistik";
            valid = true;
        } else if (pilih == "0") {
            batal = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    if (!batal) {
        l.deskripsi = bacaTeks("Deskripsi (maks. 100 karakter, 0 = batal): ", 100, false, batal);
    }

    if (batal) {
        cout << "Penambahan layanan dibatalkan." << endl;
    } else {
        nomor = nomorTerbesarLayanan(rootL) + 1;
        if (nomor > 999) {
            cout << "Kapasitas ID layanan penuh." << endl;
        } else {
            l.idLayanan = buatId("LY", nomor);
            l.status = "aktif";
            insertLayanan(rootL, l);
            cout << "Layanan berhasil ditambahkan dengan ID " << l.idLayanan << "." << endl;
        }
    }
}

static void cariLayanan(TreeLayanan rootL) {
    string id = bacaId("ID layanan (0 = batal): ");
    NodeLayanan *n;
    if (id != "0") {
        n = searchLayanan(rootL, id);
        if (n == NULL) {
            cout << "Layanan tidak ditemukan." << endl;
        } else {
            tampilDetailLayanan(n);
        }
    }
}

static void ubahLayanan(TreeLayanan &rootL) {
    string id = bacaId("ID layanan yang diubah (0 = batal): ");
    NodeLayanan *n;
    string namaBaru = "", deskBaru = "", statusBaru = "", tmp;
    bool batal = false;
    bool valid;

    if (id != "0") {
        n = searchLayanan(rootL, id);
        if (n == NULL) {
            cout << "Layanan tidak ditemukan." << endl;
        } else {
            tampilDetailLayanan(n);
            cout << "Kosongkan isian untuk tidak mengubah." << endl;

            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Nama baru: ", 30, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (namaLayananTerdaftar(rootL, tmp, n->info.idLayanan)) {
                        cout << "Nama layanan sudah ada." << endl;
                    } else {
                        namaBaru = tmp;
                        valid = true;
                    }
                }
            }
            if (!batal) {
                deskBaru = bacaTeks("Deskripsi baru: ", 100, true, batal);
            }
            valid = false;
            while (!valid && !batal) {
                bacaStatusOpsional(statusBaru, batal);
                if (!batal) {
                    if (statusBaru == "nonaktif" && n->info.jenis == "dasar") {
                        cout << "Layanan dasar harus tetap aktif (menjadi pintu masuk pelayanan)." << endl;
                        statusBaru = "";
                    } else {
                        valid = true;
                    }
                }
            }

            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else {
                if (!namaBaru.empty()) {
                    n->info.nama = namaBaru;
                }
                if (!deskBaru.empty()) {
                    n->info.deskripsi = deskBaru;
                }
                if (!statusBaru.empty()) {
                    n->info.status = statusBaru;
                }
                cout << "Data layanan berhasil diubah." << endl;
            }
        }
    }
}

static void hapusLayanan(TreeLayanan &rootL, TreeKeluhan rootK, TreeDokter rootD) {
    string id = bacaId("ID layanan yang dihapus (0 = batal): ");
    NodeLayanan *n;
    if (id != "0") {
        n = searchLayanan(rootL, id);
        if (n == NULL) {
            cout << "Layanan tidak ditemukan." << endl;
        } else if (n->info.jenis == "dasar") {
            cout << "Ditolak: layanan dasar tidak dapat dihapus karena menjadi pintu masuk pelayanan." << endl;
        } else if (jumlahDokterDiLayanan(rootD, id) > 0) {
            cout << "Ditolak: masih ada dokter yang bertugas di layanan ini." << endl;
        } else if (jumlahKeluhanKeLayanan(rootK, id) > 0) {
            cout << "Ditolak: masih ada keluhan yang diarahkan ke layanan ini." << endl;
        } else {
            tampilDetailLayanan(n);
            if (bacaYaTidak("Yakin menghapus layanan ini?")) {
                deleteLayanan(rootL, id);
                cout << "Layanan berhasil dihapus." << endl;
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
        }
    }
}

void menuKelolaLayanan(TreeLayanan &rootL, TreeKeluhan rootK, TreeDokter rootD) {
    string pilih;
    do {
        cout << "\n=== KELOLA LAYANAN ===" << endl;
        cout << "1. Tambah layanan" << endl;
        cout << "2. Lihat semua layanan" << endl;
        cout << "3. Cari layanan berdasarkan ID" << endl;
        cout << "4. Ubah layanan" << endl;
        cout << "5. Hapus layanan" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            tambahLayanan(rootL);
        } else if (pilih == "2") {
            cout << "\nID | nama | jenis | status" << endl;
            tampilLayanan(rootL);
        } else if (pilih == "3") {
            cariLayanan(rootL);
        } else if (pilih == "4") {
            ubahLayanan(rootL);
        } else if (pilih == "5") {
            hapusLayanan(rootL, rootK, rootD);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}

static void tambahKeluhan(TreeKeluhan &rootK, TreeLayanan rootL) {
    Keluhan k;
    bool batal = false;
    bool valid = false;
    int nomor;

    cout << "\n--- Tambah Keluhan ---" << endl;
    while (!valid && !batal) {
        k.nama = bacaTeks("Nama keluhan (maks. 40 karakter, 0 = batal): ", 40, false, batal);
        if (!batal) {
            if (namaKeluhanTerdaftar(rootK, k.nama, "")) {
                cout << "Nama keluhan sudah ada." << endl;
            } else {
                valid = true;
            }
        }
    }
    if (!batal) {
        cout << "Pilih layanan tujuan untuk keluhan ini." << endl;
        pilihLayananAktif(rootL, k.idLayanan, false, batal);
    }

    if (batal) {
        cout << "Penambahan keluhan dibatalkan." << endl;
    } else {
        nomor = nomorTerbesarKeluhan(rootK) + 1;
        if (nomor > 999) {
            cout << "Kapasitas kode keluhan penuh." << endl;
        } else {
            k.kode = buatId("KL", nomor);
            insertKeluhan(rootK, k);
            cout << "Keluhan berhasil ditambahkan dengan kode " << k.kode << "." << endl;
        }
    }
}

static void cariKeluhan(TreeKeluhan rootK, TreeLayanan rootL) {
    string kode = bacaId("Kode keluhan (0 = batal): ");
    NodeKeluhan *n;
    if (kode != "0") {
        n = searchKeluhan(rootK, kode);
        if (n == NULL) {
            cout << "Keluhan tidak ditemukan." << endl;
        } else {
            tampilDetailKeluhan(n, rootL);
        }
    }

}
static void ubahKeluhan(TreeKeluhan &rootK, TreeLayanan rootL) {
    string kode = bacaId("Kode keluhan yang diubah (0 = batal): ");
    NodeKeluhan *n;
    string namaBaru = "", layananBaru = "", tmp;
    bool batal = false;
    bool valid;

    if (kode != "0") {
        n = searchKeluhan(rootK, kode);
        if (n == NULL) {
            cout << "Keluhan tidak ditemukan." << endl;
        } else {
            tampilDetailKeluhan(n, rootL);
            cout << "Kosongkan isian untuk tidak mengubah." << endl;

            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Nama baru: ", 40, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (namaKeluhanTerdaftar(rootK, tmp, n->info.kode)) {
                        cout << "Nama keluhan sudah ada." << endl;
                    } else {
                        namaBaru = tmp;
                        valid = true;
                    }
                }
            }
            if (!batal) {
                if (n->info.kode == "KL001") {
                    cout << "Layanan tujuan keluhan KL001 tidak dapat diubah." << endl;
                } else {
                    pilihLayananAktif(rootL, layananBaru, true, batal);
                }
            }

            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else {
                if (!namaBaru.empty()) {
                    n->info.nama = namaBaru;
                }
                if (!layananBaru.empty()) {
                    n->info.idLayanan = layananBaru;
                }
                cout << "Data keluhan berhasil diubah." << endl;
            }
        }
    }
}

static void hapusKeluhan(TreeKeluhan &rootK, TreeLayanan rootL, ListDokter LD) {
    string kode = bacaId("Kode keluhan yang dihapus (0 = batal): ");
    NodeKeluhan *n;
    if (kode != "0") {
        n = searchKeluhan(rootK, kode);
        if (n == NULL) {
            cout << "Keluhan tidak ditemukan." << endl;
        } else if (kode == "KL001") {
            cout << "Ditolak: keluhan KL001 (Lainnya) dibutuhkan sebagai pilihan bawaan." << endl;
        } else if (jumlahBookingDenganKeluhan(LD, kode) > 0) {
            cout << "Ditolak: keluhan sudah tercatat pada booking." << endl;
        } else {
            tampilDetailKeluhan(n, rootL);
            if (bacaYaTidak("Yakin menghapus keluhan ini?")) {
                deleteKeluhan(rootK, kode);
                cout << "Keluhan berhasil dihapus." << endl;
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
        }
    }
}

void menuKelolaKeluhan(TreeKeluhan &rootK, TreeLayanan rootL, ListDokter LD) {
    string pilih;
    do {
        cout << "\n=== KELOLA KELUHAN ===" << endl;
        cout << "1. Tambah keluhan" << endl;
        cout << "2. Lihat semua keluhan" << endl;
        cout << "3. Cari keluhan berdasarkan kode" << endl;
        cout << "4. Ubah keluhan" << endl;
        cout << "5. Hapus keluhan" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            tambahKeluhan(rootK, rootL);
        } else if (pilih == "2") {
            cout << "\nkode | keluhan -> layanan tujuan" << endl;
            tampilKeluhan(rootK, rootL);
        } else if (pilih == "3") {
            cariKeluhan(rootK, rootL);
        } else if (pilih == "4") {
            ubahKeluhan(rootK, rootL);
        } else if (pilih == "5") {
            hapusKeluhan(rootK, rootL, LD);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}

static void tambahDokter(TreeDokter &rootD, TreeLayanan rootL, TreeUser &rootU) {
    Dokter d;
    string username, password;
    bool batal = false;
    bool valid;
    int nomor;
    NodeLayanan *lay;
    User u;

    cout << "\n--- Tambah Dokter (beserta akun login) ---" << endl;
    inputKredensial(rootU, username, password, batal);

    valid = false;
    while (!valid && !batal) {
        d.nama = bacaTeks("Nama dokter (mis. dr. Andi Pratama, 0 = batal): ", 50, false, batal);
        if (!batal) {
            if (isNamaValid(d.nama)) {
                valid = true;
            } else {
                cout << "Nama hanya boleh huruf, spasi, titik, atau apostrof." << endl;
            }
        }
    }

    if (!batal) {
        pilihLayananAktif(rootL, d.idLayanan, false, batal);
    }

    if (!batal) {
        lay = searchLayanan(rootL, d.idLayanan);
        if (lay->info.jenis == "spesialistik") {
            d.spesialisasi = bacaTeks("Spesialisasi (mis. Sp.A, maks. 20 karakter, 0 = batal): ", 20, false, batal);
        } else {
            d.spesialisasi = "-";
            cout << "Layanan dasar: dokter umum (spesialisasi diisi \"-\")." << endl;
        }
    }

    valid = false;
    while (!valid && !batal) {
        d.telepon = bacaInput("Telepon (10-13 digit, 0 = batal): ");
        if (d.telepon == "0") {
            batal = true;
        } else if (isTeleponValid(d.telepon)) {
            valid = true;
        } else {
            cout << "Telepon harus 10-13 digit angka." << endl;
        }
    }

    if (!batal) {
        d.alamat = bacaTeks("Alamat (maks. 100 karakter, 0 = batal): ", 100, false, batal);
    }

    if (batal) {
        cout << "Penambahan dokter dibatalkan." << endl;
    } else {
        nomor = nomorTerbesarRole(rootU, "Dokter") + 1;
        if (nomor > 999) {
            cout << "Kapasitas ID dokter penuh. Dokter tidak ditambahkan." << endl;
        } else {
            d.idDokter = buatId("DK", nomor);
            d.username = username;
            d.status = "aktif";
            insertDokter(rootD, d);

            u.username = username;
            u.passwordHash = hashPassword(username, password);
            u.role = "Dokter";
            u.idPenghubung = d.idDokter;
            insertUser(rootU, u);

            cout << "Dokter berhasil ditambahkan. ID: " << d.idDokter
                << ", username: " << username << endl;
        }
    }
}

static void cariDokter(TreeDokter rootD, TreeLayanan rootL) {
    string id = bacaId("ID dokter (0 = batal): ");
    NodeDokter *n;
    if (id != "0") {
        n = searchDokter(rootD, id);
        if (n == NULL) {
            cout << "Dokter tidak ditemukan." << endl;
        } else {
            tampilDetailDokter(n, rootL);
        }
    }
}

static void lihatDokterPerLayanan(TreeDokter rootD, TreeLayanan rootL) {
    string id = bacaId("ID layanan (0 = batal): ");
    NodeLayanan *lay;
    int jumlah;
    if (id != "0") {
        lay = searchLayanan(rootL, id);
        if (lay == NULL) {
            cout << "Layanan tidak ditemukan." << endl;
        } else {
            cout << "Dokter pada " << lay->info.nama << ":" << endl;
            jumlah = tampilDokterPerLayanan(rootD, id, false);
            if (jumlah == 0) {
                cout << "   (belum ada dokter)" << endl;
            }
        }
    }
}

static void ubahDokter(TreeDokter &rootD, TreeLayanan rootL, ListDokter &LD) {
    Tanggal hariIni;
    int menitIni;

    string id = bacaId("ID dokter yang diubah (0 = batal): ");
    NodeDokter *n;
    NodeLayanan *layEfektif;
    string namaBaru = "", layananBaru = "", spesBaru = "", telpBaru = "", alamatBaru = "", statusBaru = "", tmp;
    bool batal = false;
    bool valid;

    if (id != "0") {
        n = searchDokter(rootD, id);
        if (n == NULL) {
            cout << "Dokter tidak ditemukan." << endl;
        } else {
            tampilDetailDokter(n, rootL);
            cout << "Kosongkan isian untuk tidak mengubah." << endl;

            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Nama baru: ", 50, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (isNamaValid(tmp)) {
                        namaBaru = tmp;
                        valid = true;
                    } else {
                        cout << "Nama hanya boleh huruf, spasi, titik, atau apostrof." << endl;
                    }
                }
            }

            if (!batal) {
                pilihLayananAktif(rootL, layananBaru, true, batal);
                if (!batal && !layananBaru.empty() && layananBaru != n->info.idLayanan
                    && jumlahJadwalDokter(LD, id) > 0 ){
                        cout << "Layanan dokter tidak dapat diubah: dokter masih memiliki jadwal." << endl;
                        layananBaru = "";
                    }
            }

            if (!batal) {
                if (layananBaru.empty()) {
                    layEfektif = searchLayanan(rootL, n->info.idLayanan);
                } else {
                    layEfektif = searchLayanan(rootL, layananBaru);
                }
                spesBaru = n->info.spesialisasi;
                if (layEfektif != NULL && layEfektif->info.jenis == "dasar") {
                    spesBaru = "-";
                } else {
                    valid = false;
                    while (!valid && !batal) {
                        tmp = bacaTeks("Spesialisasi baru: ", 20, true, batal);
                        if (!batal) {
                            if (!tmp.empty()) {
                                spesBaru = tmp;
                                valid = true;
                            } else if (spesBaru != "-") {
                                valid = true;
                            } else {
                                cout << "Dokter spesialis wajib memiliki spesialisasi." << endl;
                            }
                        }
                    }
                }
            }

            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Telepon baru: ", 13, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (isTeleponValid(tmp)) {
                        telpBaru = tmp;
                        valid = true;
                    } else {
                        cout << "Telepon harus 10-13 digit angka." << endl;
                    }
                }
            }

            if (!batal) {
                alamatBaru = bacaTeks("Alamat baru: ", 100, true, batal);
            }
            if (!batal) {
                bacaStatusOpsional(statusBaru, batal);
                if (!batal && statusBaru == "nonaktif"){
                    ambilWaktuSekarang(hariIni, menitIni);
                    if(jumlahBookingAktifDokter(LD, id, hariIni) > 0){
                        cout << "Status tidak dapat diubah: dokter masih memiliki booking aktif." << endl;
                        statusBaru = "";
                    }
                }
            }

            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else {
                if (!namaBaru.empty()) {
                    n->info.nama = namaBaru;
                }
                if (!layananBaru.empty()) {
                    n->info.idLayanan = layananBaru;
                }
                n->info.spesialisasi = spesBaru;
                if (!telpBaru.empty()) {
                    n->info.telepon = telpBaru;
                }
                if (!alamatBaru.empty()) {
                    n->info.alamat = alamatBaru;
                }
                if (!statusBaru.empty()) {
                    n->info.status = statusBaru;
                }
                cout << "Data dokter berhasil diubah." << endl;
            }
        }
    }
}

static void hapusDokter(TreeDokter &rootD, TreeLayanan rootL, TreeUser &rootU, ListDokter &LD) {
    string id = bacaId("ID dokter yang dihapus (0 = batal): ");
    NodeDokter *n;
    string username;
    if (id != "0") {
        n = searchDokter(rootD, id);
        if (n == NULL) {
            cout << "Dokter tidak ditemukan." << endl;
        } else if (jumlahJadwalDokter(LD, id) > 0) {
            cout << "Ditolak: dokter masih memiliki jadwal. Hapus jadwalnya terlebih dahulu." << endl;
        } else {
            tampilDetailDokter(n, rootL);
            if (bacaYaTidak("Yakin menghapus dokter dan akun loginnya?")) {
                username = n->info.username;
                deleteDokter(rootD, id);
                deleteUser(rootU, username);
                cout << "Dokter dan akun login berhasil dihapus." << endl;
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
        }
    }
}

void menuKelolaDokter(TreeDokter &rootD, TreeLayanan rootL, TreeUser &rootU, ListDokter &LD) {
    string pilih;
    do {
        cout << "\n=== KELOLA DOKTER ===" << endl;
        cout << "1. Tambah dokter (beserta akun login)" << endl;
        cout << "2. Lihat semua dokter" << endl;
        cout << "3. Cari dokter berdasarkan ID" << endl;
        cout << "4. Lihat dokter per layanan" << endl;
        cout << "5. Ubah dokter" << endl;
        cout << "6. Hapus dokter" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            tambahDokter(rootD, rootL, rootU);
        } else if (pilih == "2") {
            cout << "\nID | nama | layanan | spesialisasi | status" << endl;
            tampilDokter(rootD, rootL);
        } else if (pilih == "3") {
            cariDokter(rootD, rootL);
        } else if (pilih == "4") {
            lihatDokterPerLayanan(rootD, rootL);
        } else if (pilih == "5") {
            ubahDokter(rootD, rootL, LD);
        } else if (pilih == "6") {
            hapusDokter(rootD, rootL, rootU, LD);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}

static void cariPasienId(TreePasien rootP) {
    string id = bacaId("ID pasien (0 = batal): ");
    NodePasien *n;
    if (id != "0") {
        n = searchPasien(rootP, id);
        if (n == NULL) {
            cout << "Pasien tidak ditemukan." << endl;
        } else {
            tampilDetailPasien(n);
        }
    }
}

static void cariPasienNik(TreePasien rootP) {
    string nik = bacaInput("NIK (0 = batal): ");
    NodePasien *n;
    if (nik != "0") {
        n = searchPasienByNik(rootP, nik);
        if (n == NULL) {
            cout << "Pasien tidak ditemukan." << endl;
        } else {
            tampilDetailPasien(n);
        }
    }
}

static void cariPasienNama(TreePasien rootP) {
    string kata = bacaInput("Kata kunci nama (0 = batal): ");
    int jumlah;
    if (kata != "0") {
        cout << "\nID | nama | NIK | telepon" << endl;
        jumlah = cariPasienByNama(rootP, kata);
        if (jumlah == 0) {
            cout << "Tidak ada pasien yang cocok." << endl;
        }
    }
}

static void ubahPasien(TreePasien &rootP) {
    string id = bacaId("ID pasien yang diubah (0 = batal): ");
    NodePasien *n;
    string namaBaru = "", nikBaru = "", telpBaru = "", tmp;
    string kelaminBaru = "", alamatBaru = "", golBaru = "";
    Tanggal lahirBaru = buatTanggal(1, 1, 2000);
    bool adaLahir = false;
    bool batal = false;
    bool valid;

    if (id != "0") {
        n = searchPasien(rootP, id);
        if (n == NULL) {
            cout << "Pasien tidak ditemukan." << endl;
        } else {
            tampilDetailPasien(n);
            cout << "Kosongkan isian untuk tidak mengubah." << endl;

            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Nama baru: ", 50, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (isNamaValid(tmp)) {
                        namaBaru = tmp;
                        valid = true;
                    } else {
                        cout << "Nama hanya boleh huruf, spasi, titik, atau apostrof." << endl;
                    }
                }
            }
            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("NIK baru: ", 16, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (!isNikValid(tmp)) {
                        cout << "NIK harus tepat 16 digit angka." << endl;
                    } else if (nikDipakaiOrangLain(rootP, tmp, n->info.idPasien)) {
                        cout << "NIK sudah dipakai pasien lain." << endl;
                    } else {
                        nikBaru = tmp;
                        valid = true;
                    }
                }
            }
            valid = false;
            while (!valid && !batal) {
                tmp = bacaTeks("Telepon baru: ", 13, true, batal);
                if (!batal) {
                    if (tmp.empty()) {
                        valid = true;
                    } else if (isTeleponValid(tmp)) {
                        telpBaru = tmp;
                        valid = true;
                    } else {
                        cout << "Telepon harus 10-13 digit angka." << endl;
                    }
                }
            }

            if (!batal) {
                kelaminBaru = bacaJenisKelamin(true, batal);
            }
            if (!batal) {
                adaLahir = bacaTanggalLahir(lahirBaru, true, batal);
            }
            if (!batal) {
                alamatBaru = bacaTeks("Alamat baru: ", 100, true, batal);
            }
            if (!batal) {
                golBaru = bacaGolonganDarah(true, batal);
            }

            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else {
                if (!namaBaru.empty()) {
                    n->info.nama = namaBaru;
                }
                if (!nikBaru.empty()) {
                    n->info.nik = nikBaru;
                }
                if (!telpBaru.empty()) {
                    n->info.telepon = telpBaru;
                }
                if (!kelaminBaru.empty()) {
                    n->info.jenisKelamin = kelaminBaru;
                }
                if (adaLahir) {
                    n->info.tanggalLahir = lahirBaru;
                }
                if (!alamatBaru.empty()) {
                    n->info.alamat = alamatBaru;
                }
                if (!golBaru.empty()) {
                    n->info.golonganDarah = golBaru;
                }
                cout << "Data pasien berhasil diubah." << endl;
            }
        }
    }
}
static void hapusPasien(TreePasien &rootP, TreeUser &rootU, ListDokter LD) {
    string id = bacaId("ID pasien yang dihapus (0 = batal): ");
    NodePasien *n;
    string username;
    if (id != "0") {
        n = searchPasien(rootP, id);
        if (n == NULL) {
            cout << "Pasien tidak ditemukan." << endl;
        } else if (jumlahBookingPasien(LD, id) > 0) {
            cout << "Ditolak: pasien masih memiliki riwayat booking dan tidak dapat dihapus." << endl;
        } else {
            tampilDetailPasien(n);
            if (bacaYaTidak("Yakin menghapus pasien dan akun loginnya?")) {
                username = n->info.username;
                deletePasien(rootP, id);
                deleteUser(rootU, username);
                cout << "Pasien dan akun login berhasil dihapus." << endl;
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
        }
    }
}

void menuKelolaPasien(TreePasien &rootP, TreeUser &rootU, ListDokter LD) {
    string pilih;
    do {
        cout << "\n=== KELOLA PASIEN ===" << endl;
        cout << "1. Lihat semua pasien" << endl;
        cout << "2. Cari pasien berdasarkan ID" << endl;
        cout << "3. Cari pasien berdasarkan NIK" << endl;
        cout << "4. Cari pasien berdasarkan nama" << endl;
        cout << "5. Ubah data pasien" << endl;
        cout << "6. Hapus pasien" << endl;
        cout << "7. Tambah pasien (beserta akun login)" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            cout << "\nID | nama | NIK | telepon" << endl;
            tampilPasien(rootP);
        } else if (pilih == "2") {
            cariPasienId(rootP);
        } else if (pilih == "3") {
            cariPasienNik(rootP);
        } else if (pilih == "4") {
            cariPasienNama(rootP);
        } else if (pilih == "5") {
            ubahPasien(rootP);
        } else if (pilih == "6") {
            hapusPasien(rootP, rootU, LD);
        } else if (pilih == "7") {
            registrasiPasien(rootU, rootP);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}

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

/* I.S. : prompt, rentang terdefinisi.
   F.S. : valid -> nilai terisi, adaIsi = true; kosong (jika bolehKosong) -> adaIsi = false; "0" -> batal = true. */
static void bacaAngka(string prompt, int minNilai, int maxNilai, bool bolehKosong,
                    int &nilai, bool &adaIsi, bool &batal) {
    string s;
    bool valid = false;
    batal = false;
    adaIsi = false;
    nilai = 0;
    while (!valid && !batal) {
        s = bacaInput(prompt);
        if (s == "0") {
            batal = true;
        } else if (s.empty() && bolehKosong) {
            valid = true;
        } else if (s.empty() || s.length() > 4 || !hanyaAngka(s)) {
            cout << "Masukkan angka " << minNilai << "-" << maxNilai << "." << endl;
        } else {
            nilai = stoi(s);
            if (nilai < minNilai || nilai > maxNilai) {
                cout << "Angka di luar rentang (" << minNilai << "-" << maxNilai << ")." << endl;
            } else {
                adaIsi = true;
                valid = true;
            }
        }
    }
}

/* I.S. : prompt terdefinisi.
   F.S. : jam "HH:MM" valid -> menit terisi, adaIsi = true; kosong (jika bolehKosong) -> adaIsi = false; "0" -> batal. */
static void bacaJamInput(string prompt, bool bolehKosong, int &menit, bool &adaIsi, bool &batal) {
    string s;
    bool valid = false;
    batal = false;
    adaIsi = false;
    menit = 0;
    while (!valid && !batal) {
        s = bacaInput(prompt);
        if (s == "0") {
            batal = true;
        } else if (s.empty() && bolehKosong) {
            valid = true;
        } else if (parseJam(s, menit)) {
            adaIsi = true;
            valid = true;
        } else {
            cout << "Format jam harus HH:MM (00:00 - 23:59)." << endl;
        }
    }
}

/* I.S. : LD, rootD terdefinisi.  F.S. : jadwal baru ditambahkan atau ditolak/dibatalkan dengan pesan. */
static void menuTambahJadwal(ListDokter &LD, TreeDokter rootD) {
    string id, idBaru;
    NodeDokter *nd;
    int hari = 0, mulai = 0, selesai = 0, kuota = 0, hasil;
    bool batal = false, valid, ada;

    cout << "\n--- Tambah Jadwal Dokter ---" << endl;
    id = bacaId("ID dokter (0 = batal): ");
    if (id != "0") {
        nd = searchDokter(rootD, id);
        if (nd == NULL) {
            cout << "Dokter tidak ditemukan." << endl;
        } else {
            cout << "Dokter: " << nd->info.nama << endl;
            bacaAngka("Hari (1=Senin ... 7=Minggu, 0 = batal): ", 1, 7, false, hari, ada, batal);
            if (!batal) {
                bacaJamInput("Jam mulai (HH:MM, 0 = batal): ", false, mulai, ada, batal);
            }
            valid = false;
            while (!valid && !batal) {
                bacaJamInput("Jam selesai (HH:MM, 0 = batal): ", false, selesai, ada, batal);
                if (!batal) {
                    if (selesai <= mulai) {
                        cout << "Jam selesai harus setelah jam mulai." << endl;
                    } else {
                        valid = true;
                    }
                }
            }
            if (!batal) {
                bacaAngka("Kuota maksimal per tanggal (1-99, 0 = batal): ", 1, 99, false, kuota, ada, batal);
            }
            if (batal) {
                cout << "Penambahan jadwal dibatalkan." << endl;
            } else {
                hasil = tambahJadwalDokter(LD, id, hari, mulai, selesai, kuota, idBaru);
                if (hasil == 0) {
                    cout << "Jadwal berhasil ditambahkan dengan ID " << idBaru << "." << endl;
                } else if (hasil == 1) {
                    cout << "Ditolak: jadwal bentrok dengan jadwal aktif dokter ini pada hari yang sama." << endl;
                } else {
                    cout << "Kapasitas ID jadwal penuh." << endl;
                }
            }
        }
    }
}

/* I.S. : LD terdefinisi.  F.S. : hari/jam/kuota jadwal yang belum pernah dibooking diubah, atau ditolak. */
static void menuUbahJadwal(ListDokter &LD) {
    string id;
    AddrDokter D;
    AddrJadwal J;
    int hari = 0, mulai = 0, selesai = 0, kuota = 0, hasil;
    int hariBaru, mulaiBaru, selesaiBaru, kuotaBaru;
    bool batal = false, ada;

    id = bacaId("ID jadwal yang diubah (0 = batal): ");
    if (id != "0") {
        J = cariJadwalGlobal(LD, id, D);
        if (J == NULL) {
            cout << "Jadwal tidak ditemukan." << endl;
        } else if (jumlahBookingList(J->child) > 0) {
            cout << "Ditolak: jadwal sudah memiliki booking, hari/jam/kuota tidak dapat diubah." << endl;
            cout << "Gunakan menu Ubah status jadwal bila jadwal tidak ingin ditawarkan lagi." << endl;
        } else {
            tampilDetailJadwal(J);
            cout << "Kosongkan isian untuk tidak mengubah." << endl;
            bacaAngka("Hari baru (1-7): ", 1, 7, true, hari, ada, batal);
            hariBaru = ada ? hari : J->info.hari;
            if (!batal) {
                bacaJamInput("Jam mulai baru (HH:MM): ", true, mulai, ada, batal);
            }
            mulaiBaru = ada ? mulai : J->info.jamMulai;
            if (!batal) {
                bacaJamInput("Jam selesai baru (HH:MM): ", true, selesai, ada, batal);
            }
            selesaiBaru = ada ? selesai : J->info.jamSelesai;
            if (!batal) {
                bacaAngka("Kuota baru (1-99): ", 1, 99, true, kuota, ada, batal);
            }
            kuotaBaru = ada ? kuota : J->info.kuotaMaks;

            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else if (selesaiBaru <= mulaiBaru) {
                cout << "Jam selesai harus setelah jam mulai. Perubahan dibatalkan." << endl;
            } else {
                hasil = ubahJadwal(LD, id, hariBaru, mulaiBaru, selesaiBaru, kuotaBaru);
                if (hasil == 0) {
                    cout << "Jadwal berhasil diubah." << endl;
                } else if (hasil == 3) {
                    cout << "Ditolak: perubahan menyebabkan bentrok dengan jadwal aktif lain." << endl;
                } else {
                    cout << "Jadwal tidak dapat diubah." << endl;
                }
            }
        }
    }
}

/* I.S. : LD terdefinisi.  F.S. : status jadwal diubah, atau ditolak dengan alasan. */
static void menuUbahStatusJadwal(ListDokter &LD) {
    string id, pilih, statusBaru = "";
    AddrDokter D;
    AddrJadwal J;
    Tanggal hariIni = buatTanggal(1, 1, 2000);
    int menitIni = 0, hasil;
    bool valid = false, batal = false;

    id = bacaId("ID jadwal (0 = batal): ");
    if (id != "0") {
        J = cariJadwalGlobal(LD, id, D);
        if (J == NULL) {
            cout << "Jadwal tidak ditemukan." << endl;
        } else {
            tampilDetailJadwal(J);
            while (!valid && !batal) {
                pilih = bacaInput("Status baru (1 = aktif, 2 = nonaktif, 0 = batal): ");
                if (pilih == "0") {
                    batal = true;
                } else if (pilih == "1") {
                    statusBaru = "aktif";
                    valid = true;
                } else if (pilih == "2") {
                    statusBaru = "nonaktif";
                    valid = true;
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }
            if (batal) {
                cout << "Perubahan dibatalkan." << endl;
            } else {
                ambilWaktuSekarang(hariIni, menitIni);
                hasil = ubahStatusJadwal(LD, id, statusBaru, hariIni);
                if (hasil == 0) {
                    cout << "Status jadwal berhasil diubah menjadi " << statusBaru << "." << endl;
                } else if (hasil == 2) {
                    cout << "Ditolak: jadwal masih memiliki booking aktif." << endl;
                } else if (hasil == 3) {
                    cout << "Ditolak: pengaktifan menyebabkan bentrok dengan jadwal aktif lain." << endl;
                } else {
                    cout << "Jadwal tidak ditemukan." << endl;
                }
            }
        }
    }
}

/* I.S. : LD terdefinisi.  F.S. : jadwal tanpa booking dihapus setelah konfirmasi; ditolak jika punya booking. */
static void menuHapusJadwal(ListDokter &LD) {
    string id;
    AddrDokter D;
    AddrJadwal J;
    int hasil;

    id = bacaId("ID jadwal yang dihapus (0 = batal): ");
    if (id != "0") {
        J = cariJadwalGlobal(LD, id, D);
        if (J == NULL) {
            cout << "Jadwal tidak ditemukan." << endl;
        } else if (jumlahBookingList(J->child) > 0) {
            cout << "Ditolak: jadwal memiliki booking (riwayat). Nonaktifkan jadwal sebagai gantinya." << endl;
        } else {
            tampilDetailJadwal(J);
            if (bacaYaTidak("Yakin menghapus jadwal ini?")) {
                hasil = hapusJadwal(LD, id);
                if (hasil == 0) {
                    cout << "Jadwal berhasil dihapus." << endl;
                } else {
                    cout << "Jadwal tidak dapat dihapus." << endl;
                }
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
        }
    }
}

void menuKelolaJadwal(ListDokter &LD, TreeDokter rootD) {
    string pilih;
    do {
        cout << "\n=== KELOLA JADWAL DOKTER ===" << endl;
        cout << "1. Tambah jadwal" << endl;
        cout << "2. Lihat semua jadwal" << endl;
        cout << "3. Ubah hari/jam/kuota jadwal" << endl;
        cout << "4. Ubah status jadwal (aktif/nonaktif)" << endl;
        cout << "5. Hapus jadwal" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInput("Pilihan: ");

        if (pilih == "1") {
            menuTambahJadwal(LD, rootD);
        } else if (pilih == "2") {
            cout << "\nID dokter | nama (status)" << endl;
            cout << "   ID jadwal | hari | jam | kuota | status | jumlah booking" << endl;
            if (isEmptyListDokter(LD)) {
                cout << "(belum ada jadwal)" << endl;
            } else {
                tampilSemuaJadwal(LD, rootD);
            }
        } else if (pilih == "3") {
            menuUbahJadwal(LD);
        } else if (pilih == "4") {
            menuUbahStatusJadwal(LD);
        } else if (pilih == "5") {
            menuHapusJadwal(LD);
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != "0");
}