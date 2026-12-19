#ifndef MLL01_H_INCLUDED
#define MLL01_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct NodeLagu *addressLagu;
typedef struct NodeRelasi *addressRelasi;
typedef struct NodePengguna *addressPengguna;

struct infoLagu {
    int idLagu;
    string judul;
    string artis;
    int durasiDetik;
};

struct infoPengguna {
    string nama;
    string email;
    string password;
};

struct NodeLagu {
    infoLagu info;
    addressLagu left;
    addressLagu right;
};

struct NodeRelasi {
    addressLagu lagu;
    addressRelasi prev;
    addressRelasi next;
};

struct NodePengguna {
    infoPengguna info;
    addressPengguna next;
    addressRelasi firstRelasi;
    addressRelasi lastRelasi;
    addressRelasi currentRelasi;
};

struct ListParent {
    addressPengguna first;
};

struct ListChild {
    addressLagu root;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);

addressLagu createNodeLagu(int id, string jdl, string art, int durasi);
addressRelasi createNodeRelasi(addressLagu targetLagu);
addressPengguna createNodePengguna(string nama, string mail, string pass);

void seedDummyData(ListParent &LP, ListChild &LC);

void insertFirstParent(ListParent &LP, addressPengguna p);
void insertLastParent(ListParent &LP, addressPengguna p);
void insertAfterParent(ListParent &LP, addressPengguna prec, addressPengguna p);
void deleteFirstParent(ListParent &LP, addressPengguna &p);
void deleteLastParent(ListParent &LP, addressPengguna &p);
void deleteAfterParent(ListParent &LP, addressPengguna prec, addressPengguna &p);

void insertFirstRelasi(addressPengguna user, addressRelasi r);
void insertLastRelasi(addressPengguna user, addressRelasi r);
void insertAfterRelasi(addressPengguna user, addressRelasi prec, addressRelasi r);
void deleteFirstRelasi(addressPengguna user, addressRelasi &r);
void deleteLastRelasi(addressPengguna user, addressRelasi &r);
void deleteAfterRelasi(addressPengguna user, addressRelasi prec, addressRelasi &r);

void hapusSemuaRelasiUser(addressPengguna user);
void lepasRelasiTertentu(addressPengguna user, addressRelasi target);

int hitungPengguna(ListParent LP);
bool isEmailExists(ListParent LP, string email);
addressPengguna insertPengguna(ListParent &LP, string nama, string email, string password);
addressPengguna findPenggunaByEmail(ListParent LP, string email);
addressPengguna loginPengguna(ListParent LP, string email, string password);
bool deletePengguna(ListParent &LP, string email);
void tampilkanSemuaPengguna(ListParent LP);

bool isLaguIdExists(ListChild LC, int idLagu);
addressLagu insertNodeBST(addressLagu root, addressLagu baru);
addressLagu insertLagu(ListChild &LC, int idLagu, string judul, string artis, int durasiDetik);
bool updateLagu(ListChild LC, int idLagu, string judulBaru, string artisBaru, int durasiBaru);
addressLagu findLaguById(ListChild LC, int idLagu);
addressLagu findMinLagu(addressLagu root);
addressLagu deleteNodeBST(addressLagu root, int idLagu, bool &terhapus);
bool deleteLagu(ListParent LP, ListChild &LC, int idLagu);
void inOrderKatalogLagu(addressLagu root, int &no);
void tampilkanTabelKatalogLagu(ListChild LC);
void cariLaguById(ListChild LC, int idLagu);

addressRelasi findRelasiByLaguId(addressPengguna user, int idLagu);
bool tambahLaguKePlaylistUser(ListChild LC, addressPengguna user, int idLagu);
bool hapusLaguDariPlaylistUser(addressPengguna user, int idLagu);
void tampilkanTabelPlaylistUser(addressPengguna user);

bool putarLaguPertamaUser(addressPengguna user);
bool putarLaguAktif(addressPengguna user);
bool pilihLaguUntukDiputar(addressPengguna user, int idLagu);
bool nextLaguUser(addressPengguna user);
bool prevLaguUser(addressPengguna user);

void formatDurasi(int totalDetik);

string ubahKeAngkaTeks(int n);
string ulangTeks(string s, int n);
string aturPosisi(string teks, int lebar, char rata);
string formatJamMenit(int totalDetik);
string infoLaguAktif(addressPengguna user);

void cetakGaris(int lebar);
void cetakIsiKotak(string teks, int lebar);
void cetakOpsiMenu(string kode, string label, int lebar);
void cetakJudulKotak(string judul, int lebar);

void menuPlaylist(addressPengguna user);
void menuUser(ListParent &LP, ListChild &LC, addressPengguna user);
void menuAdmin(ListParent &LP, ListChild &LC);

#endif
