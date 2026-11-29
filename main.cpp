#include <iostream>
#include "lesprivat.h"

// Membaca bilangan bulat; mengembalikan -1 jika input tidak valid
static int bacaInt(const std::string &pesan) {
    std::cout << pesan;
    int x = 0;
    std::cin >> x;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return -1;
    }
    std::cin.ignore(10000, '\n');
    return x;
}

static std::string bacaStr(const std::string &pesan) {
    std::cout << pesan;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

static void tampilMenu() {
    std::cout << "=== Les Privat Tutor & Murid ===\n"
              << " 1. Tambah Tutor\n"
              << " 2. Tambah Murid\n"
              << " 3. Jadwalkan Sesi Les\n"
              << " 4. Hapus Sesi (relasi tertentu)\n"
              << " 5. Ubah Tarif Tutor\n"
              << " 6. Hapus Tutor (beserta sesinya)\n"
              << " 7. Hapus Murid (beserta sesinya)\n"
              << " 8. Cari Tutor / Murid berdasarkan ID\n"
              << " 9. Cek Saling Berelasi\n"
              << "10. Tampilkan Tutor beserta Murid\n"
              << "11. Tampilkan Murid beserta Tutor\n"
              << "12. Cari Tutor per Mapel dalam Rentang Tarif (BST)\n"
              << "13. Cari Tutor berdasarkan Tarif Tepat (BST)\n"
              << "14. Biaya Les Murid per Bulan\n"
              << "15. Tutor Terbanyak Mengajar & Mapel Paling Diminati\n"
              << "16. Tampilkan BST (in/pre/post-order)\n"
              << "17. Statistik BST (min, maks, tinggi, jumlah node)\n"
              << "18. Muat Data Contoh\n"
              << " 0. Keluar\n";
}

static void menuTambahTutor(Sistem &sys) {
    Tutor t;
    t.id = bacaStr("ID Tutor          : ");
    t.nama = bacaStr("Nama              : ");
    t.mapel = bacaStr("Mata pelajaran    : ");
    t.tarif = bacaInt("Tarif per jam (Rp) : ");
    std::cout << pesanStatus(tambahTutor(sys, t)) << "\n";
}

static void menuTambahMurid(Sistem &sys) {
    Murid m;
    m.id = bacaStr("ID Murid    : ");
    m.nama = bacaStr("Nama         : ");
    m.jenjang = bacaStr("Jenjang      : ");
    m.alamat = bacaStr("Alamat       : ");
    std::cout << pesanStatus(tambahMurid(sys, m)) << "\n";
}

static void menuJadwal(Sistem &sys) {
    std::string idT = bacaStr("ID Tutor            : ");
    std::string idM = bacaStr("ID Murid            : ");
    int tgl = bacaInt("Tanggal (YYYYMMDD)   : ");
    int jam = bacaInt("Jam mulai (0-23)     : ");
    int dur = bacaInt("Durasi (jam)         : ");
    std::string cat = bacaStr("Catatan perkembangan : ");
    std::cout << pesanStatus(jadwalkanSesi(sys, idT, idM, tgl, jam, dur, cat)) << "\n";
}

static void menuHapusSesi(Sistem &sys) {
    std::string idT = bacaStr("ID Tutor          : ");
    std::string idM = bacaStr("ID Murid          : ");
    int tgl = bacaInt("Tanggal (YYYYMMDD) : ");
    int jam = bacaInt("Jam mulai         : ");
    std::cout << pesanStatus(hapusSesi(sys, idT, idM, tgl, jam)) << "\n";
}

static void menuUbahTarif(Sistem &sys) {
    std::string id = bacaStr("ID Tutor         : ");
    int tarif = bacaInt("Tarif baru (Rp)   : ");
    std::cout << pesanStatus(ubahTarif(sys, id, tarif)) << "\n";
}

static void menuCari(const Sistem &sys) {
    std::string id = bacaStr("ID yang dicari: ");
    ElmTutor *t = findTutor(sys.tutor, id);
    if (t != NULL) {
        std::cout << "Tutor : " << t->info.nama << " | " << t->info.mapel
                  << " | Rp " << t->info.tarif << "/jam\n";
        return;
    }
    ElmMurid *m = findMurid(sys.murid, id);
    if (m != NULL) {
        std::cout << "Murid : " << m->info.nama << " | " << m->info.jenjang
                  << " | " << m->info.alamat << "\n";
        return;
    }
    std::cout << "Data dengan ID tersebut tidak ditemukan.\n";
}

static void menuCekRelasi(const Sistem &sys) {
    std::string idT = bacaStr("ID Tutor : ");
    std::string idM = bacaStr("ID Murid : ");
    if (sudahBerelasi(sys, idT, idM)) {
        std::cout << "Ya, keduanya saling berelasi (ada sesi).\n";
    } else {
        std::cout << "Tidak, belum ada sesi di antara keduanya.\n";
    }
}

static void menuRentangTarif(const Sistem &sys) {
    std::string mapel = bacaStr("Mata pelajaran : ");
    int lo = bacaInt("Tarif minimum   : ");
    int hi = bacaInt("Tarif maksimum  : ");
    cariTutorMapelRentang(sys, mapel, lo, hi);
}

static void menuTarifTepat(const Sistem &sys) {
    int key = bacaInt("Tarif (Rp): ");
    int jumlah = 0;
    cetakRentangBST(sys.bst, key, key, "", jumlah);
    std::cout << "Jumlah tutor dengan tarif tersebut: " << jumlah << "\n";
}

static void menuBiaya(const Sistem &sys) {
    std::string idM = bacaStr("ID Murid        : ");
    int periode = bacaInt("Periode (YYYYMM) : ");
    std::cout << pesanStatus(tampilBiayaBulanan(sys, idM, periode)) << "\n";
}

static void menuTraversal(const Sistem &sys) {
    if (sys.bst == NULL) {
        std::cout << "BST kosong.\n";
        return;
    }
    int p = bacaInt("1. In-order  2. Pre-order  3. Post-order: ");
    if (p == 1) {
        std::cout << "--- In-order ---\n";
        cetakInOrder(sys.bst);
    } else if (p == 2) {
        std::cout << "--- Pre-order ---\n";
        cetakPreOrder(sys.bst);
    } else if (p == 3) {
        std::cout << "--- Post-order ---\n";
        cetakPostOrder(sys.bst);
    } else {
        std::cout << "Pilihan tidak valid.\n";
    }
}

static void menuStatistik(const Sistem &sys) {
    if (sys.bst == NULL) {
        std::cout << "BST kosong.\n";
        return;
    }
    NodeBST *mn = minBST(sys.bst);
    NodeBST *mx = maxBST(sys.bst);
    std::cout << "Tarif minimum : Rp " << mn->key << " (" << mn->tutor->info.nama << ")\n";
    std::cout << "Tarif maksimum: Rp " << mx->key << " (" << mx->tutor->info.nama << ")\n";
    std::cout << "Tinggi pohon  : " << tinggiBST(sys.bst) << "\n";
    std::cout << "Jumlah node   : " << jumlahNodeBST(sys.bst) << "\n";
}

int main() {
    Sistem sys;
    initSistem(sys);

    int pilihan = -1;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilihan: ");

        if (pilihan == 1)       menuTambahTutor(sys);
        else if (pilihan == 2)  menuTambahMurid(sys);
        else if (pilihan == 3)  menuJadwal(sys);
        else if (pilihan == 4)  menuHapusSesi(sys);
        else if (pilihan == 5)  menuUbahTarif(sys);
        else if (pilihan == 6) {
            std::cout << pesanStatus(hapusTutor(sys, bacaStr("ID Tutor: "))) << "\n";
        }
        else if (pilihan == 7) {
            std::cout << pesanStatus(hapusMurid(sys, bacaStr("ID Murid: "))) << "\n";
        }
        else if (pilihan == 8)  menuCari(sys);
        else if (pilihan == 9)  menuCekRelasi(sys);
        else if (pilihan == 10) tampilTutorBeserta(sys);
        else if (pilihan == 11) tampilMuridBeserta(sys);
        else if (pilihan == 12) menuRentangTarif(sys);
        else if (pilihan == 13) menuTarifTepat(sys);
        else if (pilihan == 14) menuBiaya(sys);
        else if (pilihan == 15) {
            tampilTutorTerbanyakMengajar(sys);
            tampilMapelPalingDiminati(sys);
        }
        else if (pilihan == 16) menuTraversal(sys);
        else if (pilihan == 17) menuStatistik(sys);
        else if (pilihan == 18) {
            muatDataContoh(sys);
            std::cout << "Data contoh dimuat.\n";
        }
        else if (pilihan == 0)  std::cout << "Terima kasih.\n";
        else                    std::cout << "Pilihan tidak valid.\n";

        std::cout << "\n";
    } while (pilihan != 0);

    bersihkanSistem(sys);
    return 0;
}
