#include "MLL01.h"

int lebarLayar = 82;

void createListParent(ListParent &LP) {
    LP.first = nullptr;
}

void createListChild(ListChild &LC) {
    LC.root = nullptr;
}

addressLagu createNodeLagu(int id, string jdl, string art, int durasi) {
    addressLagu p = new NodeLagu;
    p->info.idLagu = id;
    p->info.judul = jdl;
    p->info.artis = art;
    p->info.durasiDetik = durasi;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

addressRelasi createNodeRelasi(addressLagu targetLagu) {
    addressRelasi p = new NodeRelasi;
    p->lagu = targetLagu;
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}

addressPengguna createNodePengguna(string nama, string mail, string pass) {
    addressPengguna p = new NodePengguna;
    p->info.nama = nama;
    p->info.email = mail;
    p->info.password = pass;
    p->next = nullptr;
    p->firstRelasi = nullptr;
    p->lastRelasi = nullptr;
    p->currentRelasi = nullptr;
    return p;
}

void insertFirstParent(ListParent &LP, addressPengguna p) {
    if (p == nullptr) {
        return;
    }
    p->next = LP.first;
    LP.first = p;
}

void insertLastParent(ListParent &LP, addressPengguna p) {
    if (p == nullptr) {
        return;
    }

    p->next = nullptr;
    if (LP.first == nullptr) {
        LP.first = p;
    } else {
        addressPengguna curr = LP.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = p;
    }
}

void insertAfterParent(ListParent &LP, addressPengguna prec, addressPengguna p) {
    if (prec == nullptr || p == nullptr) {
        return;
    }
    p->next = prec->next;
    prec->next = p;
}

void deleteFirstParent(ListParent &LP, addressPengguna &p) {
    p = nullptr;
    if (LP.first == nullptr) {
        return;
    }
    p = LP.first;
    LP.first = p->next;
    p->next = nullptr;
}

void deleteLastParent(ListParent &LP, addressPengguna &p) {
    p = nullptr;
    if (LP.first == nullptr) {
        return;
    }
    if (LP.first->next == nullptr) {
        p = LP.first;
        LP.first = nullptr;
        return;
    }
    addressPengguna curr = LP.first;
    while (curr->next->next != nullptr) {
        curr = curr->next;
    }
    p = curr->next;
    curr->next = nullptr;
}

void deleteAfterParent(ListParent &LP, addressPengguna prec, addressPengguna &p) {
    p = nullptr;
    if (prec == nullptr || prec->next == nullptr) {
        return;
    }
    p = prec->next;
    prec->next = p->next;
    p->next = nullptr;
}

void insertFirstRelasi(addressPengguna user, addressRelasi r) {
    if (user == nullptr || r == nullptr) {
        return;
    }
    if (user->firstRelasi == nullptr) {
        user->firstRelasi = r;
        user->lastRelasi = r;
        r->prev = nullptr;
        r->next = nullptr;
    } else {
        r->prev = nullptr;
        r->next = user->firstRelasi;
        user->firstRelasi->prev = r;
        user->firstRelasi = r;
    }
}

void insertLastRelasi(addressPengguna user, addressRelasi r) {
    if (user == nullptr || r == nullptr) {
        return;
    }

    if (user->firstRelasi == nullptr) {
        user->firstRelasi = r;
        user->lastRelasi = r;
        r->prev = nullptr;
        r->next = nullptr;
    } else {
        r->prev = user->lastRelasi;
        r->next = nullptr;
        user->lastRelasi->next = r;
        user->lastRelasi = r;
    }
}

void insertAfterRelasi(addressPengguna user, addressRelasi prec, addressRelasi r) {
    if (user == nullptr || prec == nullptr || r == nullptr) return;
    if (prec == user->lastRelasi) {
        insertLastRelasi(user, r);
    } else {
        r->next = prec->next;
        r->prev = prec;
        prec->next->prev = r;
        prec->next = r;
    }
}

void deleteFirstRelasi(addressPengguna user, addressRelasi &r) {
    r = nullptr;
    if (user == nullptr || user->firstRelasi == nullptr) {
        return;
    }

    r = user->firstRelasi;
    if (user->currentRelasi == r) {
        user->currentRelasi = nullptr;
    }

    if (user->firstRelasi == user->lastRelasi) {
        user->firstRelasi = nullptr;
        user->lastRelasi = nullptr;
    } else {
        user->firstRelasi = r->next;
        user->firstRelasi->prev = nullptr;
    }
    r->prev = nullptr;
    r->next = nullptr;
}

void deleteLastRelasi(addressPengguna user, addressRelasi &r) {
    r = nullptr;
    if (user == nullptr || user->lastRelasi == nullptr) {
        return;
    }

    r = user->lastRelasi;
    if (user->currentRelasi == r) {
        user->currentRelasi = nullptr;
    }

    if (user->firstRelasi == user->lastRelasi) {
        user->firstRelasi = nullptr;
        user->lastRelasi = nullptr;
    } else {
        user->lastRelasi = r->prev;
        user->lastRelasi->next = nullptr;
    }
    r->prev = nullptr;
    r->next = nullptr;
}

void deleteAfterRelasi(addressPengguna user, addressRelasi prec, addressRelasi &r) {
    r = nullptr;
    if (user == nullptr || prec == nullptr || prec->next == nullptr) {
        return;
    }

    r = prec->next;
    if (user->currentRelasi == r) {
        user->currentRelasi = nullptr;
    }

    if (r == user->lastRelasi) {
        deleteLastRelasi(user, r);
        return;
    }

    prec->next = r->next;
    r->next->prev = prec;
    r->prev = nullptr;
    r->next = nullptr;
}

void seedDummyData(ListParent &LP, ListChild &LC) {
    addressPengguna u1 = insertPengguna(LP, "Aji", "aji@mail.com", "1234");
    addressPengguna u2 = insertPengguna(LP, "Nadia", "nadia@mail.com", "1234");
    insertPengguna(LP, "Raka", "raka@mail.com", "1234");

    insertLagu(LC, 102, "Komang", "Raim_Laode", 221);
    insertLagu(LC, 101, "Hati-Hati", "Tulus", 242);
    insertLagu(LC, 104, "Lantas", "Juicy_Luicy", 245);
    insertLagu(LC, 103, "Gala_Bunga", "Sal_Priadi", 261);

    insertLagu(LC, 107, "Perfect", "Ed_Sheeran", 263);
    insertLagu(LC, 105, "Merry_Christmas_Please_Dont_Call", "Bleachers", 219);
    insertLagu(LC, 109, "Fix_You", "Coldplay", 295);
    insertLagu(LC, 106, "All_I_Want_For_Christmas_Is_You", "Mariah_Carey", 241);
    insertLagu(LC, 108, "Blinding_Lights", "The_Weeknd", 200);
    insertLagu(LC, 110, "Someone_Like_You", "Adele", 285);

    tambahLaguKePlaylistUser(LC, u1, 101);
    tambahLaguKePlaylistUser(LC, u1, 102);
    tambahLaguKePlaylistUser(LC, u1, 103);

    tambahLaguKePlaylistUser(LC, u2, 102);
    tambahLaguKePlaylistUser(LC, u2, 104);
}

void hapusSemuaRelasiUser(addressPengguna user) {
    if (user == nullptr) return;
    addressRelasi terhapus = nullptr;
    while (user->firstRelasi != nullptr) {
        deleteFirstRelasi(user, terhapus);
        delete terhapus;
        terhapus = nullptr;
    }
    user->currentRelasi = nullptr;
}

void lepasRelasiTertentu(addressPengguna user, addressRelasi target) {
    if (user == nullptr || target == nullptr) return;

    addressRelasi terhapus = nullptr;
    if (target == user->firstRelasi) {
        deleteFirstRelasi(user, terhapus);
    } else if (target == user->lastRelasi) {
        deleteLastRelasi(user, terhapus);
    } else {
        deleteAfterRelasi(user, target->prev, terhapus);
    }

    if (terhapus != nullptr) {
        delete terhapus;
    }
}

int hitungPengguna(ListParent LP) {
    int jumlah = 0;
    addressPengguna curr = LP.first;
    while (curr != nullptr) {
        jumlah++;
        curr = curr->next;
    }
    return jumlah;
}

bool isEmailExists(ListParent LP, string email) {
    addressPengguna curr = LP.first;
    while (curr != nullptr) {
        if (curr->info.email == email) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

addressPengguna insertPengguna(ListParent &LP, string nama, string email, string password) {
    if (isEmailExists(LP, email)) {
        return nullptr;
    }

    addressPengguna p = createNodePengguna(nama, email, password);
    insertLastParent(LP, p);
    return p;
}

addressPengguna findPenggunaByEmail(ListParent LP, string email) {
    addressPengguna curr = LP.first;
    while (curr != nullptr) {
        if (curr->info.email == email) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

addressPengguna loginPengguna(ListParent LP, string email, string password) {
    addressPengguna curr = LP.first;
    while (curr != nullptr) {
        if (curr->info.email == email && curr->info.password == password) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deletePengguna(ListParent &LP, string email) {
    addressPengguna curr = LP.first;
    addressPengguna prev = nullptr;

    while (curr != nullptr && curr->info.email != email) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) return false;

    hapusSemuaRelasiUser(curr);

    addressPengguna terhapus = nullptr;
    if (curr == LP.first) {
        deleteFirstParent(LP, terhapus);
    } else if (curr->next == nullptr) {
        deleteLastParent(LP, terhapus);
    } else {
        deleteAfterParent(LP, prev, terhapus);
    }

    if (terhapus != nullptr) {
        delete terhapus;
    }
    return true;
}

void tampilkanSemuaPengguna(ListParent LP) {
    if (hitungPengguna(LP) == 0) {
        cetakJudulKotak("DAFTAR PENGGUNA TERDAFTAR", lebarLayar);
        cetakIsiKotak("Belum ada pengguna terdaftar.", lebarLayar);
        cetakGaris(lebarLayar);
        return;
    }

    cetakJudulKotak("DAFTAR PENGGUNA TERDAFTAR", lebarLayar);
    cetakIsiKotak(aturPosisi("No", 4, 'C') + " " +
                  aturPosisi("Nama", 20, 'L') + " " +
                  aturPosisi("Email", 34, 'L') + " " +
                  aturPosisi("Lagu", 12, 'C'), lebarLayar);
    cetakGaris(lebarLayar);

    addressPengguna curr = LP.first;
    int no = 1;
    while (curr != nullptr) {
        int jumlahLagu = 0;
        addressRelasi r = curr->firstRelasi;
        while (r != nullptr) {
            jumlahLagu++;
            r = r->next;
        }
        string baris = aturPosisi(ubahKeAngkaTeks(no), 4, 'C') + " " +
                       aturPosisi(curr->info.nama, 20, 'L') + " " +
                       aturPosisi(curr->info.email, 34, 'L') + " " +
                       aturPosisi(ubahKeAngkaTeks(jumlahLagu), 12, 'C');
        cetakIsiKotak(baris, lebarLayar);
        no++;
        curr = curr->next;
    }
    cetakGaris(lebarLayar);
}

bool isLaguIdExists(ListChild LC, int idLagu) {
    return findLaguById(LC, idLagu) != nullptr;
}

addressLagu insertNodeBST(addressLagu root, addressLagu baru) {
    if (root == nullptr) {
        return baru;
    }
    if (baru->info.idLagu < root->info.idLagu) {
        root->left = insertNodeBST(root->left, baru);
    } else if (baru->info.idLagu > root->info.idLagu) {
        root->right = insertNodeBST(root->right, baru);
    }
    return root;
}

addressLagu insertLagu(ListChild &LC, int idLagu, string judul, string artis, int durasiDetik) {
    if (isLaguIdExists(LC, idLagu)) {
        return nullptr;
    }

    addressLagu p = createNodeLagu(idLagu, judul, artis, durasiDetik);
    LC.root = insertNodeBST(LC.root, p);
    return p;
}

bool updateLagu(ListChild LC, int idLagu, string judulBaru, string artisBaru, int durasiBaru) {
    addressLagu target = findLaguById(LC, idLagu);
    if (target == nullptr) {
        return false;
    }
    target->info.judul = judulBaru;
    target->info.artis = artisBaru;
    target->info.durasiDetik = durasiBaru;
    return true;
}

addressLagu findLaguById(ListChild LC, int idLagu) {
    addressLagu curr = LC.root;
    while (curr != nullptr) {
        if (idLagu == curr->info.idLagu) {
            return curr;
        } else if (idLagu < curr->info.idLagu) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return nullptr;
}

addressLagu findMinLagu(addressLagu root) {
    addressLagu curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

addressLagu deleteNodeBST(addressLagu root, int idLagu, bool &terhapus) {
    if (root == nullptr) {
        return nullptr;
    }

    if (idLagu < root->info.idLagu) {
        root->left = deleteNodeBST(root->left, idLagu, terhapus);
    } else if (idLagu > root->info.idLagu) {
        root->right = deleteNodeBST(root->right, idLagu, terhapus);
    } else {
        terhapus = true;
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        } else if (root->left == nullptr) {
            addressLagu temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            addressLagu temp = root->left;
            delete root;
            return temp;
        } else {
            addressLagu pengganti = findMinLagu(root->right);
            root->info = pengganti->info;
            bool dummy = false;
            root->right = deleteNodeBST(root->right, pengganti->info.idLagu, dummy);
        }
    }
    return root;
}

bool deleteLagu(ListParent LP, ListChild &LC, int idLagu) {
    addressLagu target = findLaguById(LC, idLagu);
    if (target == nullptr) {
        return false;
    }

    addressPengguna p = LP.first;
    while (p != nullptr) {
        addressRelasi r = p->firstRelasi;
        while (r != nullptr) {
            addressRelasi nextR = r->next;
            if (r->lagu != nullptr && r->lagu->info.idLagu == idLagu) {
                lepasRelasiTertentu(p, r);
            }
            r = nextR;
        }
        p = p->next;
    }

    bool terhapus = false;
    LC.root = deleteNodeBST(LC.root, idLagu, terhapus);
    return terhapus;
}

void inOrderKatalogLagu(addressLagu root, int &no) {
    if (root == nullptr) return;

    inOrderKatalogLagu(root->left, no);

    string baris = aturPosisi(to_string(no), 4, 'C') + " " +
                   aturPosisi(to_string(root->info.idLagu), 5, 'C') + " " +
                   aturPosisi(root->info.judul, 34, 'L') + " " +
                   aturPosisi(root->info.artis, 18, 'L') + " " +
                   aturPosisi(formatJamMenit(root->info.durasiDetik), 9, 'C');
    cetakIsiKotak(baris, lebarLayar);
    no++;

    inOrderKatalogLagu(root->right, no);
}

void tampilkanTabelKatalogLagu(ListChild LC) {
    if (LC.root == nullptr) {
        cetakJudulKotak("KATALOG LAGU", lebarLayar);
        cetakIsiKotak("Katalog lagu masih kosong.", lebarLayar);
        cetakGaris(lebarLayar);
        return;
    }

    cetakJudulKotak("KATALOG LAGU (BST - IN-ORDER)", lebarLayar);
    string header = aturPosisi("No", 4, 'C') + " " +
                    aturPosisi("ID", 5, 'C') + " " +
                    aturPosisi("Judul", 34, 'L') + " " +
                    aturPosisi("Artis", 18, 'L') + " " +
                    aturPosisi("Durasi", 9, 'C');
    cetakIsiKotak(header, lebarLayar);
    cetakGaris(lebarLayar);

    int no = 1;
    inOrderKatalogLagu(LC.root, no);
    cetakGaris(lebarLayar);
}

void cariLaguById(ListChild LC, int idLagu) {
    addressLagu lagu = findLaguById(LC, idLagu);
    if (lagu == nullptr) {
        cetakJudulKotak("CARI LAGU", lebarLayar);
        cetakIsiKotak("Lagu dengan ID " + ubahKeAngkaTeks(idLagu) + " tidak ditemukan.", lebarLayar);
        cetakGaris(lebarLayar);
        return;
    }

    cetakJudulKotak("DETAIL LAGU", lebarLayar);
    cetakIsiKotak("ID     : " + ubahKeAngkaTeks(lagu->info.idLagu), lebarLayar);
    cetakIsiKotak("Judul  : " + lagu->info.judul, lebarLayar);
    cetakIsiKotak("Artis  : " + lagu->info.artis, lebarLayar);
    cetakIsiKotak("Durasi : " + formatJamMenit(lagu->info.durasiDetik), lebarLayar);
    cetakGaris(lebarLayar);
}

addressRelasi findRelasiByLaguId(addressPengguna user, int idLagu) {
    if (user == nullptr) {
        return nullptr;
    }
    addressRelasi curr = user->firstRelasi;
    while (curr != nullptr) {
        if (curr->lagu != nullptr && curr->lagu->info.idLagu == idLagu) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool tambahLaguKePlaylistUser(ListChild LC, addressPengguna user, int idLagu) {
    if (user == nullptr) {
        return false;
    }

    addressLagu target = findLaguById(LC, idLagu);
    if (target == nullptr) {
        return false;
    }

    if (findRelasiByLaguId(user, idLagu) != nullptr) {
        return false;
    }

    addressRelasi relBaru = createNodeRelasi(target);
    insertLastRelasi(user, relBaru);
    return true;
}

bool hapusLaguDariPlaylistUser(addressPengguna user, int idLagu) {
    if (user == nullptr) {
        return false;
    }

    addressRelasi target = findRelasiByLaguId(user, idLagu);
    if (target == nullptr) {
        return false;
    }

    lepasRelasiTertentu(user, target);
    return true;
}

void tampilkanTabelPlaylistUser(addressPengguna user) {
    if (user == nullptr) {
        return;
    }

    if (user->firstRelasi == nullptr) {
        cetakJudulKotak("PLAYLIST MILIK " + user->info.nama, lebarLayar);
        cetakIsiKotak("Playlist masih kosong.", lebarLayar);
        cetakGaris(lebarLayar);
        return;
    }

    cetakJudulKotak("PLAYLIST MILIK " + user->info.nama, lebarLayar);
    string header = aturPosisi("No", 3, 'C') + " " +
                    aturPosisi("ID", 5, 'C') + " " +
                    aturPosisi("Judul", 28, 'L') + " " +
                    aturPosisi("Artis", 18, 'L') + " " +
                    aturPosisi("Durasi", 7, 'C') + " " +
                    aturPosisi("Status", 9, 'C');
    cetakIsiKotak(header, lebarLayar);
    cetakGaris(lebarLayar);

    addressRelasi curr = user->firstRelasi;
    int no = 1;
    while (curr != nullptr) {
        string statusPutar;
        if (curr == user->currentRelasi) {
            statusPutar = "DIPUTAR";
        } else {
            statusPutar = "";
        }

        string baris = aturPosisi(ubahKeAngkaTeks(no), 3, 'C') + " " +
                       aturPosisi(ubahKeAngkaTeks(curr->lagu->info.idLagu), 5, 'C') + " " +
                       aturPosisi(curr->lagu->info.judul, 28, 'L') + " " +
                       aturPosisi(curr->lagu->info.artis, 18, 'L') + " " +
                       aturPosisi(formatJamMenit(curr->lagu->info.durasiDetik), 7, 'C') + " " +
                       aturPosisi(statusPutar, 9, 'C');
        cetakIsiKotak(baris, lebarLayar);

        no++;
        curr = curr->next;
    }
    cetakGaris(lebarLayar);
}

bool putarLaguPertamaUser(addressPengguna user) {
    if (user == nullptr || user->firstRelasi == nullptr) {
        return false;
    }
    user->currentRelasi = user->firstRelasi;
    return putarLaguAktif(user);
}

bool putarLaguAktif(addressPengguna user) {
    if (user == nullptr || user->currentRelasi == nullptr || user->currentRelasi->lagu == nullptr) {
        return false;
    }

    cetakJudulKotak("SEDANG DIPUTAR", lebarLayar);
    cetakIsiKotak(infoLaguAktif(user), lebarLayar);
    cetakGaris(lebarLayar);
    return true;
}

bool pilihLaguUntukDiputar(addressPengguna user, int idLagu) {
    if (user == nullptr) {
        return false;
    }

    addressRelasi target = findRelasiByLaguId(user, idLagu);
    if (target == nullptr) {
        return false;
    }

    user->currentRelasi = target;
    return putarLaguAktif(user);
}

bool nextLaguUser(addressPengguna user) {
    if (user == nullptr || user->currentRelasi == nullptr) return false;
    if (user->currentRelasi->next == nullptr) {
        return false;
    }
    user->currentRelasi = user->currentRelasi->next;
    return putarLaguAktif(user);
}

bool prevLaguUser(addressPengguna user) {
    if (user == nullptr || user->currentRelasi == nullptr) return false;
    if (user->currentRelasi->prev == nullptr) {
        return false;
    }
    user->currentRelasi = user->currentRelasi->prev;
    return putarLaguAktif(user);
}

void formatDurasi(int totalDetik) {
    if (totalDetik < 0) {
        totalDetik = 0;
    }
    int menit = totalDetik / 60;
    int detik = totalDetik % 60;
    cout << menit << " menit " << detik << " detik";
}

string ubahKeAngkaTeks(int n) {
    if (n == 0) return "0";
    bool negatif = (n < 0);
    if (negatif) {
        n = -n;
    }
    string hasil = "";
    while (n > 0) {
        hasil = char('0' + (n % 10)) + hasil;
        n = n / 10;
    }
    if (negatif) {
        hasil = "-" + hasil;
    }
    return hasil;
}

string ulangTeks(string s, int n) {
    string hasil = "";
    int i = 0;
    while (i < n) {
        hasil += s;
        i++;
    }
    return hasil;
}

string aturPosisi(string teks, int lebar, char rata) {
    if (lebar <= 0) return "";

    int panjang = 0;
    while (teks[panjang] != '\0') {
        panjang++;
    }

    if (panjang > lebar) {
        string hasilPotong = "";
        int batas = lebar;
        if (lebar > 3) {
            batas = lebar - 3;
        }

        int i = 0;
        while (i < batas) {
            hasilPotong += teks[i];
            i++;
        }

        if (lebar > 3) {
            hasilPotong += "...";
        }

        teks = hasilPotong;
        panjang = lebar;
    }

    int sisa = lebar - panjang;
    if (rata == 'R') {
        return ulangTeks(" ", sisa) + teks;
    } else if (rata == 'C') {
        int kiri = sisa / 2;
        return ulangTeks(" ", kiri) + teks + ulangTeks(" ", sisa - kiri);
    }
    return teks + ulangTeks(" ", sisa);
}

string formatJamMenit(int totalDetik) {
    if (totalDetik < 0) totalDetik = 0;
    int menit = totalDetik / 60;
    int detik = totalDetik % 60;
    string hasil = ubahKeAngkaTeks(menit) + ":";
    if (detik < 10) {
        hasil += "0";
    }
    hasil += ubahKeAngkaTeks(detik);
    return hasil;
}

string infoLaguAktif(addressPengguna user) {
    if (user == nullptr || user->currentRelasi == nullptr || user->currentRelasi->lagu == nullptr) {
        return "";
    }
    addressLagu l = user->currentRelasi->lagu;
    return l->info.judul + " - " + l->info.artis + " (" + formatJamMenit(l->info.durasiDetik) + ")";
}

void cetakGaris(int lebar) {
    cout << "+" << ulangTeks("-", lebar - 2) << "+" << endl;
}

void cetakIsiKotak(string teks, int lebar) {
    cout << "| " << aturPosisi(teks, lebar - 4, 'L') << " |" << endl;
}

void cetakOpsiMenu(string kode, string label, int lebar) {
    cetakIsiKotak("[" + kode + "] " + label, lebar);
}

void cetakJudulKotak(string judul, int lebar) {
    cout << endl;
    cetakGaris(lebar);
    cout << "| " << aturPosisi(judul, lebar - 4, 'C') << " |" << endl;
    cetakGaris(lebar);
}

void menuPlaylist(addressPengguna user) {
    int pilih = -1;
    while (pilih != 0) {
        tampilkanTabelPlaylistUser(user);
        cetakJudulKotak("MENU PLAYLIST - " + user->info.nama, lebarLayar);
        cetakOpsiMenu("1", "Putar Lagu Pertama", lebarLayar);
        cetakOpsiMenu("2", "Pilih Lagu untuk Diputar", lebarLayar);
        cetakOpsiMenu("3", "Next Lagu", lebarLayar);
        cetakOpsiMenu("4", "Prev Lagu", lebarLayar);
        cetakOpsiMenu("0", "Kembali ke Menu Pengguna", lebarLayar);
        cetakGaris(lebarLayar);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            if (!putarLaguPertamaUser(user)) {
                cout << "Playlist kosong." << endl;
            }
        } else if (pilih == 2) {
            int idLagu;
            cout << "Masukkan ID Lagu: ";
            cin >> idLagu;
            if (!pilihLaguUntukDiputar(user, idLagu)) {
                cout << "Lagu tidak ditemukan di playlist." << endl;
            }
        } else if (pilih == 3) {
            if (user->currentRelasi == nullptr) {
                cout << "Belum ada lagu yang diputar. Pilih putar lagu pertama atau pilih lagu tertentu dulu." << endl;
            } else if (!nextLaguUser(user)) {
                cout << "Sudah di lagu terakhir." << endl;
            }
        } else if (pilih == 4) {
            if (user->currentRelasi == nullptr) {
                cout << "Belum ada lagu yang diputar. Pilih putar lagu pertama atau pilih lagu tertentu dulu." << endl;
            } else if (!prevLaguUser(user)) {
                cout << "Sudah di lagu pertama." << endl;
            }
        } else if (pilih == 0) {
            cout << "Kembali ke menu pengguna." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuUser(ListParent &LP, ListChild &LC, addressPengguna user) {
    int pilih = -1;
    while (pilih != 0) {
        cetakJudulKotak("MENU PENGGUNA - " + user->info.nama, lebarLayar);
        if (user->currentRelasi != nullptr && user->currentRelasi->lagu != nullptr) {
            cetakIsiKotak("Sedang diputar: " + infoLaguAktif(user), lebarLayar);
            cetakGaris(lebarLayar);
        }

        cetakOpsiMenu("1", "Lihat Katalog Lagu", lebarLayar);
        cetakOpsiMenu("2", "Cari Lagu (ID)", lebarLayar);
        cetakOpsiMenu("3", "Tambah Lagu ke Playlist", lebarLayar);
        cetakOpsiMenu("4", "Hapus Lagu dari Playlist", lebarLayar);
        cetakOpsiMenu("5", "Masuk ke Playlist Saya", lebarLayar);
        cetakOpsiMenu("0", "Logout", lebarLayar);
        cetakGaris(lebarLayar);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            tampilkanTabelKatalogLagu(LC);
        } else if (pilih == 2) {
            int idLagu;
            cout << "Masukkan ID Lagu: ";
            cin >> idLagu;
            cariLaguById(LC, idLagu);
        } else if (pilih == 3) {
            int idLagu;
            tampilkanTabelKatalogLagu(LC);
            cout << "Masukkan ID Lagu: ";
            cin >> idLagu;
            if (tambahLaguKePlaylistUser(LC, user, idLagu)) {
                cout << "Lagu berhasil ditambahkan ke playlist." << endl;
            } else {
                cout << "Gagal menambahkan lagu (ID tidak ada atau sudah ada di playlist)." << endl;
            }
        } else if (pilih == 4) {
            int idLagu;
            tampilkanTabelPlaylistUser(user);
            cout << "Masukkan ID Lagu yang dihapus: ";
            cin >> idLagu;
            if (hapusLaguDariPlaylistUser(user, idLagu)) {
                cout << "Lagu berhasil dihapus dari playlist." << endl;
            } else {
                cout << "Lagu tidak ditemukan di playlist." << endl;
            }
        } else if (pilih == 5) {
            menuPlaylist(user);
        } else if (pilih == 0) {
            cout << "Logout berhasil." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuAdmin(ListParent &LP, ListChild &LC) {
    int pilih = -1;
    while (pilih != 0) {
        cetakJudulKotak("MENU ADMIN", lebarLayar);
        cetakOpsiMenu("1", "Tambah Lagu ke Katalog", lebarLayar);
        cetakOpsiMenu("2", "Edit Data Lagu", lebarLayar);
        cetakOpsiMenu("3", "Hapus Lagu dari Katalog", lebarLayar);
        cetakOpsiMenu("4", "Lihat Katalog Lagu", lebarLayar);
        cetakOpsiMenu("5", "Lihat Semua Pengguna", lebarLayar);
        cetakOpsiMenu("6", "Hapus Pengguna", lebarLayar);
        cetakOpsiMenu("7", "Cari Lagu (ID)", lebarLayar);
        cetakOpsiMenu("0", "Logout", lebarLayar);
        cetakGaris(lebarLayar);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            int idLagu, durasi;
            string judul, artis;
            cout << "ID Lagu (angka): ";
            cin >> idLagu;
            cout << "Judul Lagu     : ";
            cin >> judul;
            cout << "Artis          : ";
            cin >> artis;
            cout << "Durasi (detik) : ";
            cin >> durasi;

            if (insertLagu(LC, idLagu, judul, artis, durasi) != nullptr) {
                cout << "Lagu berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal menambahkan lagu (ID mungkin sudah ada)." << endl;
            }
        } else if (pilih == 2) {
            int idLagu, durasi;
            string judul, artis;
            tampilkanTabelKatalogLagu(LC);
            cout << "Masukkan ID Lagu yang diedit: ";
            cin >> idLagu;
            cout << "Judul Lagu baru     : ";
            cin >> judul;
            cout << "Artis baru          : ";
            cin >> artis;
            cout << "Durasi baru (detik) : ";
            cin >> durasi;

            if (updateLagu(LC, idLagu, judul, artis, durasi)) {
                cout << "Data lagu berhasil diperbarui." << endl;
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        } else if (pilih == 3) {
            int idLagu;
            tampilkanTabelKatalogLagu(LC);
            cout << "Masukkan ID Lagu yang dihapus: ";
            cin >> idLagu;
            if (deleteLagu(LP, LC, idLagu)) {
                cout << "Lagu berhasil dihapus dari katalog dan playlist pengguna." << endl;
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            tampilkanTabelKatalogLagu(LC);
        } else if (pilih == 5) {
            tampilkanSemuaPengguna(LP);
        } else if (pilih == 6) {
            string email;
            tampilkanSemuaPengguna(LP);
            cout << "Masukkan Email pengguna yang dihapus: ";
            cin >> email;
            if (deletePengguna(LP, email)) {
                cout << "Pengguna dan seluruh relasinya berhasil dihapus." << endl;
            } else {
                cout << "Pengguna tidak ditemukan." << endl;
            }
        } else if (pilih == 7) {
            int idLagu;
            cout << "Masukkan ID Lagu: ";
            cin >> idLagu;
            cariLaguById(LC, idLagu);
        } else if (pilih == 0) {
            cout << "Logout admin berhasil." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
