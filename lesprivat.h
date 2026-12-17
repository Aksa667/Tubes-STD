#ifndef LESPRIVAT_H
#define LESPRIVAT_H

#include <string>

struct Tutor {
    std::string id;
    std::string nama;
    std::string mapel;
    int tarif;
};

struct Murid {
    std::string id;
    std::string nama;
    std::string jenjang;
    std::string alamat;
};

struct Sesi {
    int tanggal;
    int jamMulai;
    int durasi;
    std::string mapel;
    std::string catatan;
};

struct ElmTutor {
    Tutor info;
    ElmTutor *next;
};

struct ElmMurid {
    Murid info;
    ElmMurid *next;
};

struct ElmSesi {
    Sesi info;
    ElmTutor *tutor;
    ElmMurid *murid;
    ElmSesi *next;
};

struct NodeBST {
    int key;
    ElmTutor *tutor;
    NodeBST *left;
    NodeBST *right;
};

struct ListTutor { ElmTutor *first; };
struct ListMurid { ElmMurid *first; };
struct ListSesi  { ElmSesi  *first; };

struct Sistem {
    ListTutor tutor;
    ListMurid murid;
    ListSesi  sesi;
    NodeBST  *bst;
};

const int SUKSES                = 0;
const int ERR_TUTOR_TIDAK_ADA   = 1;
const int ERR_MURID_TIDAK_ADA   = 2;
const int ERR_JADWAL_BENTROK    = 3;
const int ERR_INPUT_TIDAK_VALID = 4;
const int ERR_ID_DUPLIKAT       = 5;
const int ERR_SESI_TIDAK_ADA    = 6;

void createListTutor(ListTutor &L);
void createListMurid(ListMurid &L);
void createListSesi(ListSesi &L);

ElmTutor* newElmTutor(const Tutor &t);
ElmMurid* newElmMurid(const Murid &m);
ElmSesi*  newElmSesi(const Sesi &s, ElmTutor *t, ElmMurid *m);

void insertFirstTutor(ListTutor &L, ElmTutor *p);
void insertLastMurid(ListMurid &L, ElmMurid *p);
void insertAfterSesi(ListSesi &L, ElmSesi *p);

void deleteTutor(ListTutor &L, ElmTutor *p);
void deleteMurid(ListMurid &L, ElmMurid *p);
void deleteSesi(ListSesi &L, ElmSesi *p);
void hapusSesiByTutor(ListSesi &R, ElmTutor *t);
void hapusSesiByMurid(ListSesi &R, ElmMurid *m);

ElmTutor* findTutor(const ListTutor &L, const std::string &id);
ElmMurid* findMurid(const ListMurid &L, const std::string &id);
ElmSesi*  findSesi(const ListSesi &R, ElmTutor *t, ElmMurid *m, int tanggal, int jamMulai);
bool isRelated(const ListSesi &R, ElmTutor *t, ElmMurid *m);
bool pertamaKaliPasangan(const ListSesi &R, ElmSesi *p);
int  jumlahMuridDariTutor(const ListSesi &R, ElmTutor *t);
int  jumlahTutorDariMurid(const ListSesi &R, ElmMurid *m);

NodeBST* buatNodeBST(int key, ElmTutor *t);
void     insertBST(NodeBST *&root, int key, ElmTutor *t);
NodeBST* cariBST(NodeBST *root, int key);
void     deleteBST(NodeBST *&root, int key, ElmTutor *t);
NodeBST* minBST(NodeBST *root);
NodeBST* maxBST(NodeBST *root);
int      tinggiBST(NodeBST *root);
int      jumlahNodeBST(NodeBST *root);
void     cetakInOrder(NodeBST *root);
void     cetakPreOrder(NodeBST *root);
void     cetakPostOrder(NodeBST *root);
void     cetakRentangBST(NodeBST *root, int lo, int hi, const std::string &mapel, int &jumlah);
void     hapusSemuaBST(NodeBST *&root);

std::string pesanStatus(int kode);
void initSistem(Sistem &sys);
void bersihkanSistem(Sistem &sys);
void muatDataContoh(Sistem &sys);

int  tambahTutor(Sistem &sys, const Tutor &t);
int  tambahMurid(Sistem &sys, const Murid &m);
int  ubahTarif(Sistem &sys, const std::string &idTutor, int tarifBaru);
int  hapusTutor(Sistem &sys, const std::string &idTutor);
int  hapusMurid(Sistem &sys, const std::string &idMurid);
int  jadwalkanSesi(Sistem &sys, const std::string &idTutor, const std::string &idMurid,
                   int tanggal, int jamMulai, int durasi, const std::string &catatan);
int  hapusSesi(Sistem &sys, const std::string &idTutor, const std::string &idMurid,
               int tanggal, int jamMulai);
bool sudahBerelasi(const Sistem &sys, const std::string &idTutor, const std::string &idMurid);
void tampilTutorBeserta(const Sistem &sys);
void tampilMuridBeserta(const Sistem &sys);

void cariTutorMapelRentang(const Sistem &sys, const std::string &mapel, int tarifMin, int tarifMax);
int  tampilBiayaBulanan(const Sistem &sys, const std::string &idMurid, int yyyymm);
void tampilTutorTerbanyakMengajar(const Sistem &sys);
void tampilMapelPalingDiminati(const Sistem &sys);

#endif
