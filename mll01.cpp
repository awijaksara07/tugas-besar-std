#include "MLL01.h"

void createListParent(ListParent &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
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
    p->info.totalPutarGlobal = 0;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

addressRelasi createNodeRelasi(addressLagu targetLagu) {
    addressRelasi p = new NodeRelasi;
    p->lagu = targetLagu;
    p->jumlahPutarUser = 0;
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

void seedDummyData(ListParent &LP, ListChild &LC) {
    addressPengguna u1 = insertPengguna(LP, "Aji", "aji@mail.com", "1234");
    addressPengguna u2 = insertPengguna(LP, "Nadia", "nadia@mail.com", "1234");
    insertPengguna(LP, "Raka", "raka@mail.com", "1234");

    addressLagu m2 = insertLagu(LC, 102, "Komang", "Raim_Laode", 221);
    addressLagu m1 = insertLagu(LC, 101, "Hati-Hati", "Tulus", 242);
    addressLagu m4 = insertLagu(LC, 104, "Lantas", "Juicy_Luicy", 245);
    addressLagu m3 = insertLagu(LC, 103, "Gala_Bunga", "Sal_Priadi", 261);

    tambahLaguKePlaylistUser(LC, u1, 101);
    tambahLaguKePlaylistUser(LC, u1, 102);
    tambahLaguKePlaylistUser(LC, u1, 103);

    tambahLaguKePlaylistUser(LC, u2, 102);
    tambahLaguKePlaylistUser(LC, u2, 104);

    if (u1 != nullptr && u1->firstRelasi != nullptr) {
        u1->firstRelasi->jumlahPutarUser = 3;
        if (m1 != nullptr) m1->info.totalPutarGlobal += 3;

        if (u1->firstRelasi->next != nullptr) {
            u1->firstRelasi->next->jumlahPutarUser = 5;
            if (m2 != nullptr) m2->info.totalPutarGlobal += 5;
        }
    }

    if (u2 != nullptr && u2->firstRelasi != nullptr) {
        u2->firstRelasi->jumlahPutarUser = 2;
        if (m2 != nullptr) m2->info.totalPutarGlobal += 2;
        if (m3 != nullptr) m3->info.totalPutarGlobal += 1;
    }
}

void hapusSemuaRelasiUser(addressPengguna user) {
    if (user == nullptr) return;
    addressRelasi curr = user->firstRelasi;
    while (curr != nullptr) {
        addressRelasi temp = curr;
        curr = curr->next;
        delete temp;
    }
    user->firstRelasi = nullptr;
    user->lastRelasi = nullptr;
    user->currentRelasi = nullptr;
}

void lepasRelasiTertentu(addressPengguna user, addressRelasi target) {
    if (user == nullptr || target == nullptr) return;

    if (user->currentRelasi == target) {
        user->currentRelasi = nullptr;
    }

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        user->firstRelasi = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        user->lastRelasi = target->prev;
    }

    delete target;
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
    if (LP.first == nullptr) {
        LP.first = p;
        LP.last = p;
    } else {
        LP.last->next = p;
        LP.last = p;
    }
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

    if (prev == nullptr) {
        LP.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    if (curr == LP.last) {
        LP.last = prev;
    }

    delete curr;
    return true;
}

void tampilkanSemuaPengguna(ListParent LP) {
    cetakKotakJudul("DAFTAR PENGGUNA TERDAFTAR");
    if (LP.first == nullptr) {
        cetakBarisKotak("Belum ada pengguna terdaftar.", 54);
        cetakGarisHorizontal(54);
        return;
    }

    addressPengguna curr = LP.first;
    int no = 1;
    while (curr != nullptr) {
        int jumlahLagu = 0;
        addressRelasi r = curr->firstRelasi;
        while (r != nullptr) {
            jumlahLagu++;
            r = r->next;
        }
        cout << no << ". Nama: " << curr->info.nama
             << " | Email: " << curr->info.email
             << " | Jumlah Lagu: " << jumlahLagu << endl;
        no++;
        curr = curr->next;
    }
    cetakGarisHorizontal(54);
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
    if (target == nullptr) return false;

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

    p = LP.first;
    while (p != nullptr) {
        addressRelasi r = p->firstRelasi;
        while (r != nullptr) {
            if (r->lagu != nullptr) {
                r->lagu = findLaguById(LC, r->lagu->info.idLagu);
            }
            r = r->next;
        }
        p = p->next;
    }

    return terhapus;
}

void inOrderKatalogLagu(addressLagu root, int &no) {
    if (root == nullptr) return;
    inOrderKatalogLagu(root->left, no);
    cout << no << ". [" << root->info.idLagu << "] "
         << root->info.judul << " - " << root->info.artis
         << " | Durasi: ";
    formatDurasi(root->info.durasiDetik);
    cout << " | Putar: " << root->info.totalPutarGlobal << "x" << endl;
    no++;
    inOrderKatalogLagu(root->right, no);
}

void tampilkanTabelKatalogLagu(ListChild LC) {
    cetakKotakJudul("KATALOG LAGU (BST - IN-ORDER)");
    if (LC.root == nullptr) {
        cetakBarisKotak("Katalog lagu masih kosong.", 54);
        cetakGarisHorizontal(54);
        return;
    }

    int no = 1;
    inOrderKatalogLagu(LC.root, no);
    cetakGarisHorizontal(54);
}

addressRelasi findRelasiByLaguId(addressPengguna user, int idLagu) {
    if (user == nullptr) return nullptr;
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
    if (user == nullptr) return false;

    addressLagu target = findLaguById(LC, idLagu);
    if (target == nullptr) return false;

    if (findRelasiByLaguId(user, idLagu) != nullptr) {
        return false;
    }

    addressRelasi relBaru = createNodeRelasi(target);
    if (user->firstRelasi == nullptr) {
        user->firstRelasi = relBaru;
        user->lastRelasi = relBaru;
    } else {
        relBaru->prev = user->lastRelasi;
        user->lastRelasi->next = relBaru;
        user->lastRelasi = relBaru;
    }
    return true;
}

bool hapusLaguDariPlaylistUser(addressPengguna user, int idLagu) {
    if (user == nullptr) return false;
    addressRelasi target = findRelasiByLaguId(user, idLagu);
    if (target == nullptr) return false;

    lepasRelasiTertentu(user, target);
    return true;
}
void tampilkanTabelPlaylistUser(addressPengguna user) {
    if (user == nullptr) return;

    cetakKotakJudul("PLAYLIST MILIK " + user->info.nama);
    if (user->firstRelasi == nullptr) {
        cetakBarisKotak("Playlist masih kosong.", 54);
        cetakGarisHorizontal(54);
        return;
    }

    addressRelasi curr = user->firstRelasi;
    int no = 1;
    int totalDurasi = 0;
    while (curr != nullptr) {
        string statusPutar;
        if (curr == user->currentRelasi) {
            statusPutar = "[SEDANG DIPUTAR]";
        } else {
            statusPutar = "";
        }

        cout << no << ". [" << curr->lagu->info.idLagu << "] "
             << curr->lagu->info.judul << " - " << curr->lagu->info.artis
             << " | Durasi: ";
        formatDurasi(curr->lagu->info.durasiDetik);
        cout << " " << statusPutar << endl;
        totalDurasi += curr->lagu->info.durasiDetik;
        no++;
        curr = curr->next;
    }
    cetakGarisHorizontal(54);
    cout << "Total Lagu: " << (no - 1) << " | Total Durasi: ";
    formatDurasi(totalDurasi);
    cout << endl;
    cetakGarisHorizontal(54);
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

    user->currentRelasi->jumlahPutarUser++;
    user->currentRelasi->lagu->info.totalPutarGlobal++;

    cout << endl;
    cetakGarisHorizontal(54);
    cout << "Lagu yang sedang diputar" << endl;
    cetakGarisHorizontal(54);
    cout << user->currentRelasi->lagu->info.judul << " - " << user->currentRelasi->lagu->info.artis << " - ";
    formatDurasi(user->currentRelasi->lagu->info.durasiDetik);
    cout << endl;
    cetakGarisHorizontal(54);
    return true;
}

bool pilihLaguUntukDiputar(addressPengguna user, int idLagu) {
    if (user == nullptr) return false;
    addressRelasi target = findRelasiByLaguId(user, idLagu);
    if (target == nullptr) return false;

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

void inOrderStatistikLagu(addressLagu root, addressLagu &terpopuler) {
    if (root == nullptr) return;
    inOrderStatistikLagu(root->left, terpopuler);
    cout << "[" << root->info.idLagu << "] " << root->info.judul << " - " << root->info.artis
         << " | Putar: " << root->info.totalPutarGlobal << "x" << endl;

    if (terpopuler == nullptr || root->info.totalPutarGlobal > terpopuler->info.totalPutarGlobal) {
        terpopuler = root;
    }
    inOrderStatistikLagu(root->right, terpopuler);
}

void tampilkanStatistikLengkap(ListParent LP, ListChild LC) {
    cetakKotakJudul("STATISTIK");

    cout << "1. PLAYLIST & PUTAR PER PENGGUNA" << endl;
    cetakGarisHorizontal(54);
    if (LP.first == nullptr) {
        cout << "Belum ada data pengguna." << endl;
    } else {
        addressPengguna p = LP.first;
        while (p != nullptr) {
            int totalLagu = 0;
            int totalPutarUser = 0;
            addressRelasi r = p->firstRelasi;
            while (r != nullptr) {
                totalLagu++;
                totalPutarUser += r->jumlahPutarUser;
                r = r->next;
            }
            cout << p->info.nama << " (" << p->info.email << ") -> "
                 << totalLagu << " lagu | Total Putar: " << totalPutarUser << "x" << endl;

            r = p->firstRelasi;
            while (r != nullptr) {
                cout << "   - " << r->lagu->info.judul << " (" << r->lagu->info.artis << "): "
                     << r->jumlahPutarUser << "x" << endl;
                r = r->next;
            }
            p = p->next;
        }
    }

    cetakGarisHorizontal(54);
    cout << "2. STATISTIK GLOBAL LAGU" << endl;
    cetakGarisHorizontal(54);

    if (LC.root == nullptr) {
        cout << "Belum ada data lagu." << endl;
        cetakGarisHorizontal(54);
        return;
    }

    addressLagu palingBanyakDiputar = nullptr;
    inOrderStatistikLagu(LC.root, palingBanyakDiputar);

    cetakGarisHorizontal(54);
    if (palingBanyakDiputar != nullptr) {
        cout << "Terpopuler: " << palingBanyakDiputar->info.judul
             << " (" << palingBanyakDiputar->info.totalPutarGlobal << "x)" << endl;
    }
    cetakGarisHorizontal(54);
}

void formatDurasi(int totalDetik) {
    if (totalDetik < 0) {
        totalDetik = 0;
    }
    int menit = totalDetik / 60;
    int detik = totalDetik % 60;
    cout << menit << " menit " << detik << " detik";
}

void cetakKotakJudul(string judul) {
    cout << endl;
    cetakGarisHorizontal(54);
    cout << "| " << judul << endl;
    cetakGarisHorizontal(54);
}

void cetakGarisHorizontal(int lebar) {
    int i = 0;
    while (i < lebar) {
        cout << "-";
        i++;
    }
    cout << endl;
}

void cetakBarisKotak(string teks, int lebar) {
    cout << "| " << teks << endl;
}

void cetakBarisMenu(string kode, string label, int lebar) {
    cout << "| [" << kode << "] " << label << endl;
}


void menuPlaylist(addressPengguna user) {
    int pilih = -1;
    while (pilih != 0) {
        tampilkanTabelPlaylistUser(user);
        if (user->currentRelasi != nullptr && user->currentRelasi->lagu != nullptr) {
            cetakGarisHorizontal(54);
            cout << "Lagu yang sedang diputar" << endl;
            cetakGarisHorizontal(54);
            cout << user->currentRelasi->lagu->info.judul << " - "
                 << user->currentRelasi->lagu->info.artis << " - ";
            formatDurasi(user->currentRelasi->lagu->info.durasiDetik);
            cout << endl;
            cetakGarisHorizontal(54);
        }

        cetakKotakJudul("MENU PLAYLIST - " + user->info.nama);
        cetakBarisMenu("1", "Putar Lagu Pertama", 54);
        cetakBarisMenu("2", "Pilih Lagu untuk Diputar", 54);
        cetakBarisMenu("3", "Next Lagu", 54);
        cetakBarisMenu("4", "Prev Lagu", 54);
        cetakBarisMenu("0", "Kembali ke Menu Pengguna", 54);
        cetakGarisHorizontal(54);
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
        cetakKotakJudul("MENU PENGGUNA - " + user->info.nama);
        if (user->currentRelasi != nullptr && user->currentRelasi->lagu != nullptr) {
            cetakGarisHorizontal(54);
            cout << "Lagu yang sedang diputar" << endl;
            cetakGarisHorizontal(54);
            cout << user->currentRelasi->lagu->info.judul << " - "
                 << user->currentRelasi->lagu->info.artis << " - ";
            formatDurasi(user->currentRelasi->lagu->info.durasiDetik);
            cout << endl;
            cetakGarisHorizontal(54);
        }

        cetakBarisMenu("1", "Lihat Katalog Lagu", 54);
        cetakBarisMenu("2", "Tambah Lagu ke Playlist", 54);
        cetakBarisMenu("3", "Hapus Lagu dari Playlist", 54);
        cetakBarisMenu("4", "Masuk ke Playlist Saya", 54);
        cetakBarisMenu("0", "Logout", 54);
        cetakGarisHorizontal(54);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            tampilkanTabelKatalogLagu(LC);
        } else if (pilih == 2) {
            int idLagu;
            tampilkanTabelKatalogLagu(LC);
            cout << "Masukkan ID Lagu: ";
            cin >> idLagu;
            if (tambahLaguKePlaylistUser(LC, user, idLagu)) {
                cout << "Lagu berhasil ditambahkan ke playlist." << endl;
            } else {
                cout << "Gagal menambahkan lagu (ID tidak ada atau sudah ada di playlist)." << endl;
            }
        } else if (pilih == 3) {
            int idLagu;
            tampilkanTabelPlaylistUser(user);
            cout << "Masukkan ID Lagu yang dihapus: ";
            cin >> idLagu;
            if (hapusLaguDariPlaylistUser(user, idLagu)) {
                cout << "Lagu berhasil dihapus dari playlist." << endl;
            } else {
                cout << "Lagu tidak ditemukan di playlist." << endl;
            }
        } else if (pilih == 4) {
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
        cetakKotakJudul("MENU ADMIN");
        cetakBarisMenu("1", "Tambah Lagu ke Katalog", 54);
        cetakBarisMenu("2", "Hapus Lagu dari Katalog", 54);
        cetakBarisMenu("3", "Lihat Katalog Lagu", 54);
        cetakBarisMenu("4", "Lihat Semua Pengguna", 54);
        cetakBarisMenu("5", "Hapus Pengguna", 54);
        cetakBarisMenu("6", "Lihat Statistik Lengkap", 54);
        cetakBarisMenu("0", "Kembali ke Menu Utama", 54);
        cetakGarisHorizontal(54);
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
            int idLagu;
            tampilkanTabelKatalogLagu(LC);
            cout << "Masukkan ID Lagu yang dihapus: ";
            cin >> idLagu;
            if (deleteLagu(LP, LC, idLagu)) {
                cout << "Lagu berhasil dihapus dari katalog dan playlist pengguna." << endl;
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        } else if (pilih == 3) {
            tampilkanTabelKatalogLagu(LC);
        } else if (pilih == 4) {
            tampilkanSemuaPengguna(LP);
        } else if (pilih == 5) {
            string email;
            tampilkanSemuaPengguna(LP);
            cout << "Masukkan Email pengguna yang dihapus: ";
            cin >> email;
            if (deletePengguna(LP, email)) {
                cout << "Pengguna dan seluruh relasinya berhasil dihapus." << endl;
            } else {
                cout << "Pengguna tidak ditemukan." << endl;
            }
        } else if (pilih == 6) {
            tampilkanStatistikLengkap(LP, LC);
        } else if (pilih == 0) {
            cout << "Kembali ke menu utama." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}