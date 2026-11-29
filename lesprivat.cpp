#include <cstddef>
#include <iostream>
#include "lesprivat.h"

// =====================================================================
//  ADT MULTI LINKED LIST (MLL-02)
// =====================================================================

void createListTutor(ListTutor &L) { L.first = NULL; }
void createListMurid(ListMurid &L) { L.first = NULL; }
void createListSesi(ListSesi &L)   { L.first = NULL; }

ElmTutor* newElmTutor(const Tutor &t) {
    ElmTutor *p = new ElmTutor;
    p->info = t;
    p->next = NULL;
    return p;
}

ElmMurid* newElmMurid(const Murid &m) {
    ElmMurid *p = new ElmMurid;
    p->info = m;
    p->next = NULL;
    return p;
}

ElmSesi* newElmSesi(const Sesi &s, ElmTutor *t, ElmMurid *m) {
    ElmSesi *p = new ElmSesi;
    p->info = s;
    p->tutor = t;
    p->murid = m;
    p->next = NULL;
    return p;
}

void insertFirstTutor(ListTutor &L, ElmTutor *p) {
    p->next = L.first;
    L.first = p;
}

void insertLastMurid(ListMurid &L, ElmMurid *p) {
    p->next = NULL;
    if (L.first == NULL) {
        L.first = p;
    } else {
        ElmMurid *q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

void insertLastSesi(ListSesi &L, ElmSesi *p) {
    p->next = NULL;
    if (L.first == NULL) {
        L.first = p;
    } else {
        ElmSesi *q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

void deleteTutor(ListTutor &L, ElmTutor *p) {
    if (L.first == p) {
        L.first = p->next;
    } else {
        ElmTutor *q = L.first;
        while (q->next != p) {
            q = q->next;
        }
        q->next = p->next;
    }
    p->next = NULL;
}

void deleteMurid(ListMurid &L, ElmMurid *p) {
    if (L.first == p) {
        L.first = p->next;
    } else {
        ElmMurid *q = L.first;
        while (q->next != p) {
            q = q->next;
        }
        q->next = p->next;
    }
    p->next = NULL;
}

void deleteSesi(ListSesi &L, ElmSesi *p) {
    if (L.first == p) {
        L.first = p->next;
    } else {
        ElmSesi *q = L.first;
        while (q->next != p) {
            q = q->next;
        }
        q->next = p->next;
    }
    p->next = NULL;
}

void hapusSesiByTutor(ListSesi &R, ElmTutor *t) {
    ElmSesi *p = R.first;
    while (p != NULL) {
        ElmSesi *berikut = p->next;
        if (p->tutor == t) {
            deleteSesi(R, p);
            delete p;
        }
        p = berikut;
    }
}

void hapusSesiByMurid(ListSesi &R, ElmMurid *m) {
    ElmSesi *p = R.first;
    while (p != NULL) {
        ElmSesi *berikut = p->next;
        if (p->murid == m) {
            deleteSesi(R, p);
            delete p;
        }
        p = berikut;
    }
}

ElmTutor* findTutor(const ListTutor &L, const std::string &id) {
    ElmTutor *p = L.first;
    while (p != NULL && p->info.id != id) {
        p = p->next;
    }
    return p;
}

ElmMurid* findMurid(const ListMurid &L, const std::string &id) {
    ElmMurid *p = L.first;
    while (p != NULL && p->info.id != id) {
        p = p->next;
    }
    return p;
}

ElmSesi* findSesi(const ListSesi &R, ElmTutor *t, ElmMurid *m, int tanggal, int jamMulai) {
    ElmSesi *p = R.first;
    while (p != NULL &&
           !(p->tutor == t && p->murid == m &&
             p->info.tanggal == tanggal && p->info.jamMulai == jamMulai)) {
        p = p->next;
    }
    return p;
}

bool isRelated(const ListSesi &R, ElmTutor *t, ElmMurid *m) {
    ElmSesi *p = R.first;
    while (p != NULL && !(p->tutor == t && p->murid == m)) {
        p = p->next;
    }
    return p != NULL;
}

// True jika p adalah kemunculan pertama pasangan (tutor, murid) dalam R
bool pertamaKaliPasangan(const ListSesi &R, ElmSesi *p) {
    ElmSesi *q = R.first;
    bool adaSebelumnya = false;
    while (q != p && !adaSebelumnya) {
        if (q->tutor == p->tutor && q->murid == p->murid) {
            adaSebelumnya = true;
        } else {
            q = q->next;
        }
    }
    return !adaSebelumnya;
}

int jumlahMuridDariTutor(const ListSesi &R, ElmTutor *t) {
    int hasil = 0;
    ElmSesi *p = R.first;
    while (p != NULL) {
        if (p->tutor == t && pertamaKaliPasangan(R, p)) {
            hasil++;
        }
        p = p->next;
    }
    return hasil;
}

int jumlahTutorDariMurid(const ListSesi &R, ElmMurid *m) {
    int hasil = 0;
    ElmSesi *p = R.first;
    while (p != NULL) {
        if (p->murid == m && pertamaKaliPasangan(R, p)) {
            hasil++;
        }
        p = p->next;
    }
    return hasil;
}

// =====================================================================
//  ADT BINARY SEARCH TREE (key = tarif)
// =====================================================================

NodeBST* buatNodeBST(int key, ElmTutor *t) {
    NodeBST *n = new NodeBST;
    n->key = key;
    n->tutor = t;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void insertBST(NodeBST *&root, int key, ElmTutor *t) {
    if (root == NULL) {
        root = buatNodeBST(key, t);
    } else if (key < root->key) {
        insertBST(root->left, key, t);
    } else {
        insertBST(root->right, key, t);   // key sama (kembar) -> kanan
    }
}

NodeBST* cariBST(NodeBST *root, int key) {
    if (root == NULL) return NULL;
    if (key == root->key) return root;
    if (key < root->key) return cariBST(root->left, key);
    return cariBST(root->right, key);
}

NodeBST* minBST(NodeBST *root) {
    if (root == NULL) return NULL;
    if (root->left == NULL) return root;
    return minBST(root->left);
}

NodeBST* maxBST(NodeBST *root) {
    if (root == NULL) return NULL;
    if (root->right == NULL) return root;
    return maxBST(root->right);
}

void deleteBST(NodeBST *&root, int key, ElmTutor *t) {
    if (root == NULL) return;

    if (key < root->key) {
        deleteBST(root->left, key, t);
    } else if (key > root->key || root->tutor != t) {
        // key sama tetapi bukan node target: target (jika ada) berada di kanan
        deleteBST(root->right, key, t);
    } else {
        if (root->left == NULL && root->right == NULL) {          // kasus daun
            delete root;
            root = NULL;
        } else if (root->left == NULL) {                          // satu anak (kanan)
            NodeBST *tmp = root;
            root = root->right;
            delete tmp;
        } else if (root->right == NULL) {                         // satu anak (kiri)
            NodeBST *tmp = root;
            root = root->left;
            delete tmp;
        } else {                                                  // dua anak
            NodeBST *suc = minBST(root->right);                   // successor in-order
            int keySuc = suc->key;
            ElmTutor *tSuc = suc->tutor;
            root->key = keySuc;
            root->tutor = tSuc;
            deleteBST(root->right, keySuc, tSuc);
        }
    }
}

int tinggiBST(NodeBST *root) {
    if (root == NULL) return 0;
    int kiri = tinggiBST(root->left);
    int kanan = tinggiBST(root->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

int jumlahNodeBST(NodeBST *root) {
    if (root == NULL) return 0;
    return 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
}

static void cetakNode(const NodeBST *n) {
    std::cout << "  Rp " << n->key << " | " << n->tutor->info.id
              << " | " << n->tutor->info.nama
              << " | " << n->tutor->info.mapel << "\n";
}

void cetakInOrder(NodeBST *root) {
    if (root == NULL) return;
    cetakInOrder(root->left);
    cetakNode(root);
    cetakInOrder(root->right);
}

void cetakPreOrder(NodeBST *root) {
    if (root == NULL) return;
    cetakNode(root);
    cetakPreOrder(root->left);
    cetakPreOrder(root->right);
}

void cetakPostOrder(NodeBST *root) {
    if (root == NULL) return;
    cetakPostOrder(root->left);
    cetakPostOrder(root->right);
    cetakNode(root);
}

void cetakRentangBST(NodeBST *root, int lo, int hi, const std::string &mapel, int &jumlah) {
    if (root == NULL) return;
    if (lo < root->key) {
        cetakRentangBST(root->left, lo, hi, mapel, jumlah);
    }
    if (root->key >= lo && root->key <= hi &&
        (mapel.empty() || root->tutor->info.mapel == mapel)) {
        cetakNode(root);
        jumlah++;
    }
    if (root->key <= hi) {
        cetakRentangBST(root->right, lo, hi, mapel, jumlah);
    }
}

void hapusSemuaBST(NodeBST *&root) {
    if (root == NULL) return;
    hapusSemuaBST(root->left);
    hapusSemuaBST(root->right);
    delete root;
    root = NULL;
}

// =====================================================================
//  SUBPROGRAM SISTEM LES PRIVAT
// =====================================================================

std::string pesanStatus(int kode) {
    if (kode == SUKSES) return "Berhasil.";
    if (kode == ERR_TUTOR_TIDAK_ADA) return "Gagal: tutor tidak ditemukan.";
    if (kode == ERR_MURID_TIDAK_ADA) return "Gagal: murid tidak ditemukan.";
    if (kode == ERR_JADWAL_BENTROK) return "Gagal: tutor sudah memiliki sesi yang bentrok pada tanggal dan jam tersebut.";
    if (kode == ERR_INPUT_TIDAK_VALID) return "Gagal: input tidak valid.";
    if (kode == ERR_ID_DUPLIKAT) return "Gagal: ID sudah digunakan.";
    return "Gagal: sesi tidak ditemukan.";
}

void initSistem(Sistem &sys) {
    createListTutor(sys.tutor);
    createListMurid(sys.murid);
    createListSesi(sys.sesi);
    sys.bst = NULL;
}

void bersihkanSistem(Sistem &sys) {
    hapusSemuaBST(sys.bst);

    ElmSesi *s = sys.sesi.first;
    while (s != NULL) {
        ElmSesi *nx = s->next;
        delete s;
        s = nx;
    }
    sys.sesi.first = NULL;

    ElmMurid *m = sys.murid.first;
    while (m != NULL) {
        ElmMurid *nx = m->next;
        delete m;
        m = nx;
    }
    sys.murid.first = NULL;

    ElmTutor *t = sys.tutor.first;
    while (t != NULL) {
        ElmTutor *nx = t->next;
        delete t;
        t = nx;
    }
    sys.tutor.first = NULL;
}

void muatDataContoh(Sistem &sys) {
    Tutor t1 = {"T01", "Andi Pratama", "Matematika", 75000};
    Tutor t2 = {"T02", "Sinta Dewi", "Bahasa Inggris", 60000};
    Tutor t3 = {"T03", "Budi Santoso", "Fisika", 90000};
    Tutor t4 = {"T04", "Rina Marlina", "Matematika", 60000};   // tarif kembar dengan T02
    tambahTutor(sys, t1);
    tambahTutor(sys, t2);
    tambahTutor(sys, t3);
    tambahTutor(sys, t4);

    Murid m1 = {"M01", "Dimas", "SMP", "Jl. Melati 1"};
    Murid m2 = {"M02", "Nadia", "SMA", "Jl. Mawar 2"};
    Murid m3 = {"M03", "Farhan", "SD", "Jl. Kenanga 3"};
    Murid m4 = {"M04", "Laila", "SMA", "Jl. Anggrek 4"};
    tambahMurid(sys, m1);
    tambahMurid(sys, m2);
    tambahMurid(sys, m3);
    tambahMurid(sys, m4);

    jadwalkanSesi(sys, "T01", "M01", 20261115, 16, 1, "Aljabar dasar");
    jadwalkanSesi(sys, "T01", "M03", 20261120, 16, 2, "Pecahan");
    jadwalkanSesi(sys, "T01", "M01", 20261201, 16, 2, "Persamaan linear");
    jadwalkanSesi(sys, "T01", "M02", 20261201, 18, 1, "Turunan fungsi");
    jadwalkanSesi(sys, "T02", "M02", 20261201, 9, 1, "Speaking");
    jadwalkanSesi(sys, "T02", "M01", 20261205, 9, 1, "Tenses");
    jadwalkanSesi(sys, "T03", "M03", 20261210, 14, 2, "Gerak lurus");
    jadwalkanSesi(sys, "T04", "M04", 20261215, 10, 2, "Limit fungsi");
}

// ----- Operasi umum -----

int tambahTutor(Sistem &sys, const Tutor &t) {
    if (t.id.empty() || t.tarif < 0) return ERR_INPUT_TIDAK_VALID;
    if (findTutor(sys.tutor, t.id) != NULL) return ERR_ID_DUPLIKAT;

    ElmTutor *p = newElmTutor(t);
    insertFirstTutor(sys.tutor, p);
    insertBST(sys.bst, t.tarif, p);
    return SUKSES;
}

int tambahMurid(Sistem &sys, const Murid &m) {
    if (m.id.empty()) return ERR_INPUT_TIDAK_VALID;
    if (findMurid(sys.murid, m.id) != NULL) return ERR_ID_DUPLIKAT;

    insertLastMurid(sys.murid, newElmMurid(m));
    return SUKSES;
}

int ubahTarif(Sistem &sys, const std::string &idTutor, int tarifBaru) {
    ElmTutor *t = findTutor(sys.tutor, idTutor);
    if (t == NULL) return ERR_TUTOR_TIDAK_ADA;
    if (tarifBaru < 0) return ERR_INPUT_TIDAK_VALID;

    deleteBST(sys.bst, t->info.tarif, t);
    t->info.tarif = tarifBaru;
    insertBST(sys.bst, tarifBaru, t);
    return SUKSES;
}

int hapusTutor(Sistem &sys, const std::string &idTutor) {
    ElmTutor *t = findTutor(sys.tutor, idTutor);
    if (t == NULL) return ERR_TUTOR_TIDAK_ADA;

    hapusSesiByTutor(sys.sesi, t);
    deleteBST(sys.bst, t->info.tarif, t);
    deleteTutor(sys.tutor, t);
    delete t;
    return SUKSES;
}

int hapusMurid(Sistem &sys, const std::string &idMurid) {
    ElmMurid *m = findMurid(sys.murid, idMurid);
    if (m == NULL) return ERR_MURID_TIDAK_ADA;

    hapusSesiByMurid(sys.sesi, m);
    deleteMurid(sys.murid, m);
    delete m;
    return SUKSES;
}

// Cek bentrok: apakah interval jam sesi baru beririsan dengan sesi tutor pada tanggal sama
static bool cekBentrokTutor(const ListSesi &R, ElmTutor *t, int tanggal, int jamMulai, int durasi) {
    ElmSesi *p = R.first;
    bool bentrok = false;
    while (p != NULL && !bentrok) {
        if (p->tutor == t && p->info.tanggal == tanggal) {
            int awalLama = p->info.jamMulai;
            int akhirLama = awalLama + p->info.durasi;
            int awalBaru = jamMulai;
            int akhirBaru = jamMulai + durasi;
            if (awalBaru < akhirLama && awalLama < akhirBaru) {
                bentrok = true;
            }
        }
        p = p->next;
    }
    return bentrok;
}

int jadwalkanSesi(Sistem &sys, const std::string &idTutor, const std::string &idMurid,
                  int tanggal, int jamMulai, int durasi, const std::string &catatan) {
    ElmTutor *t = findTutor(sys.tutor, idTutor);
    if (t == NULL) return ERR_TUTOR_TIDAK_ADA;
    ElmMurid *m = findMurid(sys.murid, idMurid);
    if (m == NULL) return ERR_MURID_TIDAK_ADA;
    if (tanggal <= 0 || jamMulai < 0 || durasi <= 0 || jamMulai + durasi > 24) {
        return ERR_INPUT_TIDAK_VALID;
    }
    if (cekBentrokTutor(sys.sesi, t, tanggal, jamMulai, durasi)) {
        return ERR_JADWAL_BENTROK;
    }

    Sesi s;
    s.tanggal = tanggal;
    s.jamMulai = jamMulai;
    s.durasi = durasi;
    s.mapel = t->info.mapel;
    s.catatan = catatan;
    insertLastSesi(sys.sesi, newElmSesi(s, t, m));
    return SUKSES;
}

int hapusSesi(Sistem &sys, const std::string &idTutor, const std::string &idMurid,
              int tanggal, int jamMulai) {
    ElmTutor *t = findTutor(sys.tutor, idTutor);
    if (t == NULL) return ERR_TUTOR_TIDAK_ADA;
    ElmMurid *m = findMurid(sys.murid, idMurid);
    if (m == NULL) return ERR_MURID_TIDAK_ADA;

    ElmSesi *s = findSesi(sys.sesi, t, m, tanggal, jamMulai);
    if (s == NULL) return ERR_SESI_TIDAK_ADA;
    deleteSesi(sys.sesi, s);
    delete s;
    return SUKSES;
}

bool sudahBerelasi(const Sistem &sys, const std::string &idTutor, const std::string &idMurid) {
    ElmTutor *t = findTutor(sys.tutor, idTutor);
    ElmMurid *m = findMurid(sys.murid, idMurid);
    if (t == NULL || m == NULL) return false;
    return isRelated(sys.sesi, t, m);
}

void tampilTutorBeserta(const Sistem &sys) {
    if (sys.tutor.first == NULL) {
        std::cout << "Belum ada tutor.\n";
        return;
    }
    ElmTutor *t = sys.tutor.first;
    while (t != NULL) {
        std::cout << "[" << t->info.id << "] " << t->info.nama
                  << " | " << t->info.mapel
                  << " | Rp " << t->info.tarif << "/jam\n";
        std::cout << "    Jumlah murid: " << jumlahMuridDariTutor(sys.sesi, t) << "\n";
        ElmSesi *s = sys.sesi.first;
        while (s != NULL) {
            if (s->tutor == t && pertamaKaliPasangan(sys.sesi, s)) {
                std::cout << "    - " << s->murid->info.nama << "\n";
            }
            s = s->next;
        }
        t = t->next;
    }
}

void tampilMuridBeserta(const Sistem &sys) {
    if (sys.murid.first == NULL) {
        std::cout << "Belum ada murid.\n";
        return;
    }
    ElmMurid *m = sys.murid.first;
    while (m != NULL) {
        std::cout << "[" << m->info.id << "] " << m->info.nama
                  << " | " << m->info.jenjang << " | " << m->info.alamat << "\n";
        std::cout << "    Jumlah tutor: " << jumlahTutorDariMurid(sys.sesi, m) << "\n";
        ElmSesi *s = sys.sesi.first;
        while (s != NULL) {
            if (s->murid == m && pertamaKaliPasangan(sys.sesi, s)) {
                std::cout << "    - " << s->tutor->info.nama
                          << " (" << s->tutor->info.mapel << ")\n";
            }
            s = s->next;
        }
        m = m->next;
    }
}

// ----- Fungsionalitas khusus topik -----

void cariTutorMapelRentang(const Sistem &sys, const std::string &mapel, int tarifMin, int tarifMax) {
    int jumlah = 0;
    std::cout << "Tutor " << mapel << " dengan tarif Rp " << tarifMin
              << " s.d. Rp " << tarifMax << ":\n";
    cetakRentangBST(sys.bst, tarifMin, tarifMax, mapel, jumlah);
    if (jumlah == 0) {
        std::cout << "  (tidak ada tutor yang sesuai)\n";
    }
}

int tampilBiayaBulanan(const Sistem &sys, const std::string &idMurid, int yyyymm) {
    ElmMurid *m = findMurid(sys.murid, idMurid);
    if (m == NULL) return ERR_MURID_TIDAK_ADA;

    long long total = 0;
    std::cout << "Rincian les " << m->info.nama << " pada periode " << yyyymm << ":\n";
    ElmSesi *s = sys.sesi.first;
    while (s != NULL) {
        if (s->murid == m && s->info.tanggal / 100 == yyyymm) {
            long long biaya = (long long)s->info.durasi * s->tutor->info.tarif;
            std::cout << "  " << s->info.tanggal << " | " << s->tutor->info.nama
                      << " | " << s->info.durasi << " jam | Rp " << biaya << "\n";
            total += biaya;
        }
        s = s->next;
    }
    std::cout << "  Total biaya: Rp " << total << "\n";
    return SUKSES;
}

// Total jam mengajar tutor t
static int hitungJamTutor(const ListSesi &R, ElmTutor *t) {
    int total = 0;
    ElmSesi *p = R.first;
    while (p != NULL) {
        if (p->tutor == t) {
            total += p->info.durasi;
        }
        p = p->next;
    }
    return total;
}

// Jumlah sesi dengan mata pelajaran tertentu
static int hitungSesiMapel(const ListSesi &R, const std::string &mapel) {
    int total = 0;
    ElmSesi *p = R.first;
    while (p != NULL) {
        if (p->info.mapel == mapel) {
            total++;
        }
        p = p->next;
    }
    return total;
}

void tampilTutorTerbanyakMengajar(const Sistem &sys) {
    if (sys.tutor.first == NULL) {
        std::cout << "Belum ada tutor.\n";
        return;
    }
    ElmTutor *terbaik = NULL;
    int maks = -1;
    ElmTutor *t = sys.tutor.first;
    while (t != NULL) {
        int jam = hitungJamTutor(sys.sesi, t);
        if (jam > maks) {
            maks = jam;
            terbaik = t;
        }
        t = t->next;
    }
    std::cout << "Tutor dengan jam mengajar terbanyak: " << terbaik->info.nama
              << " (" << maks << " jam)\n";
}

void tampilMapelPalingDiminati(const Sistem &sys) {
    std::string terbaik = "";
    int maks = 0;
    ElmSesi *s = sys.sesi.first;
    while (s != NULL) {
        int jumlah = hitungSesiMapel(sys.sesi, s->info.mapel);
        if (jumlah > maks) {
            maks = jumlah;
            terbaik = s->info.mapel;
        }
        s = s->next;
    }
    if (maks == 0) {
        std::cout << "Belum ada sesi les.\n";
    } else {
        std::cout << "Mapel paling diminati: " << terbaik
                  << " (" << maks << " sesi)\n";
    }
}
