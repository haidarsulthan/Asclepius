#include <ctime>
#include "tanggal.h"
using namespace std;

static string duaDigit(int n) {
    string s = to_string(n);
    if (s.length() < 2) {
        s = "0" + s;
    }
    return s;
}

static bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool isKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int jumlahHariBulan(int bulan, int tahun) {
    int hasil = 31;
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        hasil = 30;
    } else if (bulan == 2) {
        if (isKabisat(tahun)) {
            hasil = 29;
        } else {
            hasil = 28;
        }
    }
    return hasil;
}

bool isTanggalValid(int dd, int mm, int yyyy) {
    return yyyy >= 1 && mm >= 1 && mm <= 12 && dd >= 1 && dd <= jumlahHariBulan(mm, yyyy);
}

Tanggal buatTanggal(int dd, int mm, int yyyy) {
    Tanggal t;
    t.dd = dd;
    t.mm = mm;
    t.yyyy = yyyy;
    return t;
}

bool tanggalSama(Tanggal a, Tanggal b) {
    return a.dd == b.dd && a.mm == b.mm && a.yyyy == b.yyyy;
}

int hariKeEpoch(Tanggal t) {
    int y = t.yyyy;
    int m = t.mm;
    int d = t.dd;
    int era, yoe, doy, doe, mp;
    if (m <= 2) {
        y = y - 1;
    }
    if (y >= 0) {
        era = y / 400;
    } else {
        era = (y - 399) / 400;
    }
    yoe = y - era * 400;
    if (m > 2) {
        mp = m - 3;
    } else {
        mp = m + 9;
    }
    doy = (153 * mp + 2) / 5 + d - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

Tanggal epochKeTanggal(int hari) {
    int z = hari + 719468;
    int era, doe, yoe, y, doy, mp, d, m;
    Tanggal t;
    if (z >= 0) {
        era = z / 146097;
    } else {
        era = (z - 146096) / 146097;
    }
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = yoe + era * 400;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    if (mp < 10) {
        m = mp + 3;
    } else {
        m = mp - 9;
    }
    if (m <= 2) {
        y = y + 1;
    }
    t.dd = d;
    t.mm = m;
    t.yyyy = y;
    return t;
}

Tanggal tambahHari(Tanggal t, int n) {
    return epochKeTanggal(hariKeEpoch(t) + n);
}

int selisihHari(Tanggal a, Tanggal b) {
    return hariKeEpoch(a) - hariKeEpoch(b);
}

int hariDalamMinggu(Tanggal t) {
    int h = hariKeEpoch(t);
    int w = ((h + 3) % 7 + 7) % 7;
    return w + 1;
}

string namaHari(int hari) {
    string nama[8] = {"", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    string hasil = "";
    if (hari >= 1 && hari <= 7) {
        hasil = nama[hari];
    }
    return hasil;
}

string formatTanggal(Tanggal t) {
    return duaDigit(t.dd) + "-" + duaDigit(t.mm) + "-" + to_string(t.yyyy);
}

string formatJam(int menit) {
    return duaDigit(menit / 60) + ":" + duaDigit(menit % 60);
}

bool parseJam(string s, int &menit) {
    bool ok = (s.length() == 5 && s[2] == ':');
    int jam = 0;
    int mnt = 0;
    if (ok) {
        ok = isDigitChar(s[0]) && isDigitChar(s[1]) && isDigitChar(s[3]) && isDigitChar(s[4]);
    }
    if (ok) {
        jam = (s[0] - '0') * 10 + (s[1] - '0');
        mnt = (s[3] - '0') * 10 + (s[4] - '0');
        ok = (jam <= 23 && mnt <= 59);
    }
    if (ok) {
        menit = jam * 60 + mnt;
    }
    return ok;
}

void ambilWaktuSekarang(Tanggal &hariIni, int &menitSekarang) {
    time_t sekarang = time(NULL);
    tm *lt = localtime(&sekarang);
    hariIni = buatTanggal(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
    menitSekarang = lt->tm_hour * 60 + lt->tm_min;
}