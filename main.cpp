#include "MLL01.h"

extern int lebarLayar;

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);
    seedDummyData(LP, LC);

    string emailAdmin = "admin@mail.com";
    string passwordAdmin = "admin123";

    int pilih = -1;
    while (pilih != 0) {
        cetakJudulKotak("MUSIC STREAMING PLAYLIST SYSTEM", lebarLayar);
        cetakOpsiMenu("1", "Login User", lebarLayar);
        cetakOpsiMenu("2", "Login Admin", lebarLayar);
        cetakOpsiMenu("3", "Daftar Pengguna Baru", lebarLayar);
        cetakOpsiMenu("0", "Keluar", lebarLayar);
        cetakGaris(lebarLayar);
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            string email, password;
            cetakJudulKotak("LOGIN USER", lebarLayar);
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
            string email, password;
            cetakJudulKotak("LOGIN ADMIN", lebarLayar);
            cout << "Email    : ";
            cin >> email;
            cout << "Password : ";
            cin >> password;

            if (email == emailAdmin && password == passwordAdmin) {
                cout << "Login berhasil. Selamat datang, Admin!" << endl;
                menuAdmin(LP, LC);
            } else {
                cout << "Email atau password admin salah." << endl;
            }
        } else if (pilih == 3) {
            string nama, email, password;
            cetakJudulKotak("DAFTAR PENGGUNA BARU", lebarLayar);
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
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
