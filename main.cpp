#include "MLL01.h"

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);
    seedDummyData(LP, LC);

    int pilih = -1;
    while (pilih != 0) {
        cetakKotakJudul("MUSIC STREAMING PLAYLIST SYSTEM");
        cetakBarisMenu("1", "Login Pengguna", 54);
        cetakBarisMenu("2", "Daftar Pengguna Baru", 54);
        cetakBarisMenu("3", "Menu Admin", 54);
        cetakBarisMenu("0", "Keluar", 54);
        cetakGarisHorizontal(54);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            string email, password;
            cout << "Email    : ";
            cin >> email;
            cout << "Password : ";
            cin >> password;
            addressPengguna user = loginPengguna(LP, email, password);
            if (user != nullptr) {
                cout << "Login berhasil. Halo, " << user->info.nama << "!" << endl;
                menuUser(LP, LC, user);
            } else {
                cout << "Email atau password salah." << endl;
            }
        } else if (pilih == 2) {
            string nama, email, password;
            cout << "Nama     : ";
            cin >> nama;
            cout << "Email    : ";
            cin >> email;
            cout << "Password : ";
            cin >> password;

            if (insertPengguna(LP, nama, email, password) != nullptr) {
                cout << "Registrasi berhasil. Silakan login." << endl;
            } else {
                cout << "Registrasi gagal (email sudah terdaftar)." << endl;
            }
        } else if (pilih == 3) {
            menuAdmin(LP, LC);
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
