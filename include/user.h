#ifndef USER_H
#define USER_H

#include <string>
#include "pasien.h"
using namespace std;

struct User {
    string username;
    string passwordHash;
    string role;
    string idPenghubung;
};

struct NodeUser {
    User info;
    NodeUser *left;
    NodeUser *right;
};

typedef NodeUser* TreeUser;

void createTreeUser(TreeUser &root);
bool isEmptyUser(TreeUser root);
NodeUser* alokasiUser(User u);
bool insertUser(TreeUser &root, User u);
bool deleteUser(TreeUser &root, string username);
NodeUser* searchUser(TreeUser root, string username);
void tampilUser(TreeUser root);
int nomorTerbesarRole(TreeUser root, string role);

string hashPassword(string username, string password);
string buatId(string prefix, int nomor);
string bacaInput(string prompt);
bool isUsernameValid(string username);
bool isPasswordValid(string password);
string bacaTeks(string prompt, size_t maxPanjang, bool bolehKosong, bool &batal);
bool bacaYaTidak(string prompt);

void isiDataAwalUser(TreeUser &rootU);
void registrasiPasien(TreeUser &rootU, TreePasien &rootP);
void loginUser(TreeUser rootU, bool &berhasil, User &userAktif);
/* I.S. : sembarang.
   F.S. : mengembalikan "Laki-laki"/"Perempuan"; kosong jika dilewati (bolehKosong); batal = true jika "0". */
string bacaJenisKelamin(bool bolehKosong, bool &batal);
/* I.S. : t terdefinisi.
   F.S. : true dan t terisi jika tanggal valid; false jika dilewati (bolehKosong) atau batal. */
bool bacaTanggalLahir(Tanggal &t, bool bolehKosong, bool &batal);
/* I.S. : sembarang.
   F.S. : mengembalikan "A"/"B"/"AB"/"O"/"-"; kosong jika dilewati (bolehKosong); batal = true jika "0". */
string bacaGolonganDarah(bool bolehKosong, bool &batal);
void inputKredensial(TreeUser root, string &username, string &password, bool &batal);
void tambahAkunPerawat(TreeUser &rootU);

/* I.S. : rootU terdefinisi.
   F.S. : Admin dapat melihat, mencari, mengganti password, dan menghapus akun Perawat. */
void menuKelolaUser(TreeUser &rootU);

#endif