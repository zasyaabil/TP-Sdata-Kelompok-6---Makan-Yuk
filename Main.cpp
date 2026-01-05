#include <iostream>
#include "MakanYuk.h"

using namespace std;

int main() {
    LoginRegistrasi loginSystem;
    string username, role;
    
    while(true) {
        // Tampilkan menu utama login/registrasi
        loginSystem.mainMenu();
        
        // Proses login
        if (loginSystem.login(username, role)) {
            cout << "\nSelamat datang, " << username << "!\n";
            cout << "Role: " << role << endl;
            
            // Redirect berdasarkan role
            if (role == "penjual") {
                MenuPenjual penjualMenu(username);
                penjualMenu.mainMenu();
            } else if (role == "pembeli") {
                MenuPembeli pembeliMenu(username);  
                pembeliMenu.mainMenu();
            }
        }
        
        // Kembali ke menu utama setelah logout
        cout << "\nKembali ke menu utama...\n";
        cout << "Tekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }
    
    return 0;
}
