#ifndef MAKANYUK_H
#define MAKANYUK_H
#include "Data.h"

#include <iostream>
#include <fstream>
using namespace std;

// ==================== NODE STRUCTURES ====================

struct UserNode {
    string username;
    string password;
    string role;  // "penjual" atau "pembeli"
    UserNode* next;
};

struct MenuNode {
    int id;
    string nama;
    int harga;
    int stok;
    MenuNode* next;
};

struct MenuData {
    int id;
    string nama;
    int harga;
    int stok;
};


// ==================== STRUCT ANTRIAN (QUEUE) ====================
struct AntrianTransaksi {
    string idTransaksi;
    string usernamePembeli;
    int totalBayar;
    string status; // "menunggu", "diproses", "selesai"
    string waktuOrder;
};

// ==================== STRUCT STACK PEMBATALAN ====================
struct StackPembatalan {
    AntrianTransaksi data;
    string alasanPembatalan;
};

// ==================== CLASS STACK UNDO ====================
class StackUndo {
private:
    static const int MAX_STACK = 100;
    StackPembatalan stack[MAX_STACK];
    int top;
    
public:
    StackUndo() {
        top = -1;
    }
    
    bool isEmpty() {
        return top == -1;
    }
    
    bool isFull() {
        return top == MAX_STACK - 1;
    }
    
    void push(AntrianTransaksi transaksi, string alasan) {
        if (isFull()) {
            cout << "\n[!] Stack pembatalan penuh!\n";
            return;
        }
        
        top++;
        stack[top].data = transaksi;
        stack[top].alasanPembatalan = alasan;
        
        cout << "\n[^^] Pembatalan disimpan di stack\n";
    }
    
    StackPembatalan pop() {
        StackPembatalan kosong;
        if (isEmpty()) {
            return kosong;
        }
        
        StackPembatalan data = stack[top];
        top--;
        return data;
    }
    
    StackPembatalan peek() {
        StackPembatalan kosong;
        if (isEmpty()) {
            return kosong;
        }
        return stack[top];
    }
    
    void tampilkanHistory() {
        if (isEmpty()) {
            cout << "\n[!] Belum ada pembatalan\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "       HISTORY PEMBATALAN (STACK)\n";
        cout << "=======================================\n";
        cout << "No  ID Transaksi  Pembeli       Alasan\n";
        cout << "---------------------------------------\n";
        
        for (int i = top; i >= 0; i--) {
            int no = top - i + 1;
            cout << no << ".  " << stack[i].data.idTransaksi 
                 << "    " << stack[i].data.usernamePembeli;
            
            if (stack[i].data.usernamePembeli.length() < 8) cout << "\t";
            cout << "\t" << stack[i].alasanPembatalan << endl;
        }
        
        cout << "=======================================\n";
        cout << "Total pembatalan di stack: " << top + 1 << endl;
    }
    
    int getJumlahPembatalan() {
        return top + 1;
    }
    
    StackPembatalan cariPembatalan(string idTransaksi) {
        StackPembatalan kosong;
        for (int i = top; i >= 0; i--) {
            if (stack[i].data.idTransaksi == idTransaksi) {
                return stack[i];
            }
        }
        return kosong;
    }
};

// ==================== CLASS QUEUE ANTRIAN ====================
class QueueAntrian {
private:
    static const int MAX_ANTRIAN = 100;
    AntrianTransaksi antrian[MAX_ANTRIAN];
    int front;
    int rear;
    int count;
    
public:
    QueueAntrian() {
        front = 0;
        rear = -1;
        count = 0;
    }
    
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == MAX_ANTRIAN; }
    
    void tambahAntrian(string idTransaksi, string usernamePembeli, int totalBayar, string waktuOrder) {
        if (isFull()) {
            cout << "\n[!] Antrian penuh!\n";
            return;
        }
        
        rear = (rear + 1) % MAX_ANTRIAN;
        antrian[rear].idTransaksi = idTransaksi;
        antrian[rear].usernamePembeli = usernamePembeli;
        antrian[rear].totalBayar = totalBayar;
        antrian[rear].status = "menunggu";
        antrian[rear].waktuOrder = waktuOrder;
        count++;
    }
    
    AntrianTransaksi prosesAntrian() {
        if (isEmpty()) {
            AntrianTransaksi kosong;
            kosong.idTransaksi = "";
            return kosong;
        }
        
        AntrianTransaksi transaksi = antrian[front];
        front = (front + 1) % MAX_ANTRIAN;
        count--;
        return transaksi;
    }
    
    AntrianTransaksi lihatAntrianDepan() {
        if (isEmpty()) {
            AntrianTransaksi kosong;
            kosong.idTransaksi = "";
            return kosong;
        }
        return antrian[front];
    }
    
    void tampilkanAntrian() {
        if (isEmpty()) {
            cout << "\n[!] Antrian kosong\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "           ANTRIAN TRANSAKSI\n";
        cout << "=======================================\n";
        cout << "No  ID Transaksi  Pembeli       Status\n";
        cout << "---------------------------------------\n";
        
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_ANTRIAN;
            cout << i+1 << ".  " << antrian[idx].idTransaksi 
                 << "    " << antrian[idx].usernamePembeli;
            
            if (antrian[idx].usernamePembeli.length() < 8) cout << "\t";
            cout << "\t" << antrian[idx].status << endl;
        }
        cout << "=======================================\n";
    }
    
    bool ubahStatus(string idTransaksi, string statusBaru) {
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_ANTRIAN;
            if (antrian[idx].idTransaksi == idTransaksi) {
                antrian[idx].status = statusBaru;
                return true;
            }
        }
        return false;
    }
    
    AntrianTransaksi cariTransaksi(string idTransaksi) {
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_ANTRIAN;
            if (antrian[idx].idTransaksi == idTransaksi) {
                return antrian[idx];
            }
        }
        AntrianTransaksi kosong;
        kosong.idTransaksi = "";
        return kosong;
    }
    
    int hitungStatus(string status) {
        int jumlah = 0;
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_ANTRIAN;
            if (antrian[idx].status == status) jumlah++;
        }
        return jumlah;
    }
    
    int getJumlah() { return count; }
};

// ==================== GLOBAL QUEUE ====================
QueueAntrian antrianGlobal;
StackUndo stackPembatalan;

// ==================== LOGIN REGISTRASI CLASS ====================

class LoginRegistrasi {
private:
    UserNode* head;
    UserNode* tail;
    const string userFile = "users.txt";
    
    // Load user dari file ke circular linked list
    void loadUsers() {
        ifstream file(userFile);
        if (!file.is_open()) return;
        
        string username, password, role;
        while (file >> username >> password >> role) {
            tambahUser(username, password, role);
        }
        file.close();
    }
    
    // Simpan user ke file
    void saveUsers() {
        ofstream file(userFile);
        if (head == nullptr) return;
        
        UserNode* temp = head;
        do {
            file << temp->username << " " 
                 << temp->password << " " 
                 << temp->role << endl;
            temp = temp->next;
        } while (temp != head);
        
        file.close();
    }
    
    // Tambah user ke circular list
    void tambahUser(string username, string password, string role) {
        UserNode* baru = new UserNode;
        baru->username = username;
        baru->password = password;
        baru->role = role;
        
        if (head == nullptr) {
            head = baru;
            tail = baru;
            baru->next = head;
        } else {
            tail->next = baru;
            tail = baru;
            tail->next = head;
        }
    }
    
    // Cek apakah username sudah ada
    bool usernameExists(string username) {
        if (head == nullptr) return false;
        
        UserNode* temp = head;
        do {
            if (temp->username == username) {
                return true;
            }
            temp = temp->next;
        } while (temp != head);
        
        return false;
    }
    
    // Cek login
    bool checkLogin(string username, string password, string role) {
        if (head == nullptr) return false;
        
        UserNode* temp = head;
        do {
            if (temp->username == username && 
                temp->password == password && 
                temp->role == role) {
                return true;
            }
            temp = temp->next;
        } while (temp != head);
        
        return false;
    }
    
    // Hapus semua user dari memory
    void clearUsers() {
        if (head == nullptr) return;
        
        UserNode* current = head;
        UserNode* nextNode;
        
        do {
            nextNode = current->next;
            delete current;
            current = nextNode;
        } while (current != head);
        
        head = nullptr;
        tail = nullptr;
    }

public:
    LoginRegistrasi() {
        head = nullptr;
        tail = nullptr;
        loadUsers();
    }
    
    ~LoginRegistrasi() {
        saveUsers();
        clearUsers();
    }
    
    // Fungsi Registrasi
    void registrasi() {
        string username, password, role;
        int pilihan;
        
        cout << "\n=======================================\n";
        cout << "               REGISTRASI\n";
        cout << "=======================================\n";
        cout << "Username : ";
        cin >> username;
        
        if (usernameExists(username)) {
            cout << "\n[!] Username sudah digunakan!\n";
            return;
        }
        
        cout << "Password : ";
        cin >> password;
        
        cout << "\nPilih Role:\n";
        cout << "------------------\n";
        cout << "1. Penjual\n";
        cout << "2. Pembeli\n";
        cout << "------------------\n";
        cout << "Pilihan : ";
        cin >> pilihan;
        
        if (pilihan == 1) {
            role = "penjual";
        } else if (pilihan == 2) {
            role = "pembeli";
        } else {
            cout << "\n[!] Pilihan tidak valid!\n";
            return;
        }
        
        tambahUser(username, password, role);
        saveUsers(); // Simpan ke file
        cout << "\n[^^] Registrasi berhasil!\n";
        cout << "Username : " << username << endl;
        cout << "Role     : " << role << endl;
    }
    
    // Fungsi Login
    bool login(string &loggedUsername, string &loggedRole) {
        string username, password, role;
        int pilihan;
        
        cout << "\n=======================================\n";
        cout << "                 LOGIN\n";
        cout << "=======================================\n";
        cout << "Username : ";
        cin >> username;
        cout << "Password : ";
        cin >> password;
        
        cout << "\nPilih Role:\n";
        cout << "------------------\n";
        cout << "1. Penjual\n";
        cout << "2. Pembeli\n";
        cout << "------------------\n";
        cout << "Pilihan : ";
        cin >> pilihan;
        
        if (pilihan == 1) {
            role = "penjual";
        } else if (pilihan == 2) {
            role = "pembeli";
        } else {
            cout << "\n[!] Pilihan tidak valid!\n";
            return false;
        }
        
        if (checkLogin(username, password, role)) {
            loggedUsername = username;
            loggedRole = role;
            cout << "\n[^^] Login berhasil!\n";
            return true;
        } else {
            cout << "\n[!] Login gagal!\n";
            return false;
        }
    }
    
    // Tampilkan semua user
    void showAllUsers() {
        if (head == nullptr) {
            cout << "\n[!] Tidak ada user terdaftar\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "               DAFTAR USER\n";
        cout << "=======================================\n";
        UserNode* temp = head;
        int count = 1;
        
        do {
            cout << count++ << ". " << temp->username 
                 << " (" << temp->role << ")\n";
            temp = temp->next;
        } while (temp != head);
    }
    
    // Menu utama login/registrasi
    void mainMenu() {
        int choice;
        
        do {
            system("cls");
            cout << "\n*******************************************************************************************" << endl;
	        cout << "*      \\\\////\\\\\\\\//                                                     \\\\////\\\\\\\\//      *" << endl;
	        cout << "*      //\\\\\\\\////\\\\    //\\\\      //\\\\      //\\\\      //\\\\      //\\\\     //\\\\\\\\////\\\\      *" << endl;
	        cout << "*      \\\\////\\\\\\\\//    //\\\\      //\\\\      //\\\\      //\\\\      //\\\\     \\\\////\\\\\\\\//      *" << endl;
	        cout << "*      //\\\\\\\\////\\\\    \\\\//      \\\\//      \\\\//      \\\\//      \\\\//     //\\\\\\\\////\\\\      *" << endl;
	        cout << "*      \\\\////\\\\\\\\//    \\\\//      \\\\//      \\\\//      \\\\//      \\\\//     \\\\////\\\\\\\\//      *" << endl;
	        cout << "*      //\\\\\\\\////\\\\                                                     //\\\\\\\\////\\\\      *" << endl;
	        cout << "*      \\\\////\\\\\\\\//                                                     \\\\////\\\\\\\\//      *" << endl;
	        cout << "*      //\\\\\\\\////\\\\                                                     //\\\\\\\\////\\\\      *" << endl;
	        cout << "*******************************************************************************************" << endl;
	        cout << "@      \\\\//    \\\\//                                                     \\\\//    \\\\//      @" << endl;
	        cout << "@      //\\\\    //\\\\         W E L C O M E   T O   M a k a n Y u k       //\\\\    //\\\\      @" << endl;
	        cout << "@      \\\\//    \\\\//             YOUR ONLINE FOOD ORDER APP              \\\\//    \\\\//      @" << endl;
	        cout << "@      //\\\\    //\\\\                                                     //\\\\    //\\\\      @" << endl;
	        cout << "===========================================================================================" << endl;
            cout << "1. Register\n";
            cout << "2. Login\n";
            cout << "3. Lihat Semua User\n";
            cout << "4. Keluar\n";
            cout << "===========================================================================================\n";
            cout << "[!] Silahkan pilih 1 jika Anda belum punya Akun, pilih 2 jika Anda sudah punya Akun :)\n";
            cout << "===========================================================================================\n";
            cout << "Masukkan Pilihan Anda : ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                    registrasi();
                    break;
                case 2:
                    return; // Kembali ke main untuk login
                case 3:
                    showAllUsers();
                    break;
                case 4:
                    cout << "\n[!] Terima kasih!\n";
                    exit(0);
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            if (choice != 4) {
                cout << "\nTekan Enter untuk melanjutkan...";
                cin.ignore();
                cin.get();
            }
        } while(true);
    }
};

// ==================== INFORMASI TOKO STRUCT ====================

struct InformasiToko {
    string namaToko;
    string alamat;
    string email;
    string telepon;
    string jamOperasional;
};

// ==================== MENU INFORMASI TOKO CLASS ====================

class MenuInformasiToko {
private:
    string username;
    InformasiToko infoToko;
    const string infoTokoFile = "info_toko.txt";
    bool adaData;
    
    // Load informasi toko dari file
    void loadInfoToko() {
        ifstream file(infoTokoFile);
        if (!file.is_open()) {
            adaData = false;
            return;
        }
        
        // Baca data dari file
        getline(file, infoToko.namaToko);
        getline(file, infoToko.alamat);
        getline(file, infoToko.email);
        getline(file, infoToko.telepon);
        getline(file, infoToko.jamOperasional);
        
        file.close();
        adaData = true;
    }
    
    // Simpan informasi toko ke file
    void saveInfoToko() {
        ofstream file(infoTokoFile);
        
        file << infoToko.namaToko << endl;
        file << infoToko.alamat << endl;
        file << infoToko.email << endl;
        file << infoToko.telepon << endl;
        file << infoToko.jamOperasional << endl;
        
        file.close();
        adaData = true;
    }
    
    // Reset semua data ke default
    void resetData() {
        infoToko.namaToko = "[Belum diisi]";
        infoToko.alamat = "[Belum diisi]";
        infoToko.email = "[Belum diisi]";
        infoToko.telepon = "[Belum diisi]";
        infoToko.jamOperasional = "[Belum diisi]";
        adaData = false;
    }

public:
    MenuInformasiToko(string user) : username(user) {
        resetData();
        loadInfoToko();
    }
    
    ~MenuInformasiToko() {
        if (adaData) {
            saveInfoToko();
        }
    }
    
    // 1. TAMBAH/EDIT INFORMASI TOKO (gabung karena cuma satu data)
    void kelolaInfoToko() {
        int pilihan;
        
        do {
            cout << "\n=======================================\n";
            cout << "         KELOLA INFORMASI TOKO\n";
            cout << "=======================================\n";
            cout << "Pilih bagian yang ingin diatur:\n";
            cout << "1. Nama Toko\n";
            cout << "2. Alamat Toko\n";
            cout << "3. Email\n";
            cout << "4. Telepon\n";
            cout << "5. Jam Operasional\n";
            cout << "6. Tampilkan Semua Data\n";
            cout << "7. Kembali ke Menu Utama\n";
            cout << "=======================================\n";
            cout << "Pilihan: ";
            cin >> pilihan;
            
            switch(pilihan) {
                case 1:
                    cout << "\nNama Toko saat ini: " << infoToko.namaToko << endl;
                    cout << "Masukkan Nama Toko baru: ";
                    cin.ignore();
                    getline(cin, infoToko.namaToko);
                    saveInfoToko();
                    cout << "[^^] Nama toko berhasil diupdate!\n";
                    break;
                    
                case 2:
                    cout << "\nAlamat saat ini: " << infoToko.alamat << endl;
                    cout << "Masukkan Alamat baru: ";
                    cin.ignore();
                    getline(cin, infoToko.alamat);
                    saveInfoToko();
                    cout << "[^^] Alamat berhasil diupdate!\n";
                    break;
                    
                case 3:
                    cout << "\nEmail saat ini: " << infoToko.email << endl;
                    cout << "Masukkan Email baru: ";
                    cin.ignore();
                    getline(cin, infoToko.email);
                    saveInfoToko();
                    cout << "[^^] Email berhasil diupdate!\n";
                    break;
                    
                case 4:
                    cout << "\nTelepon saat ini: " << infoToko.telepon << endl;
                    cout << "Masukkan Telepon baru: ";
                    cin.ignore();
                    getline(cin, infoToko.telepon);
                    saveInfoToko();
                    cout << "[^^] Telepon berhasil diupdate!\n";
                    break;
                    
                case 5:
                    cout << "\nJam Operasional saat ini: " << infoToko.jamOperasional << endl;
                    cout << "Masukkan Jam Operasional baru: ";
                    cin.ignore();
                    getline(cin, infoToko.jamOperasional);
                    saveInfoToko();
                    cout << "[^^] Jam operasional berhasil diupdate!\n";
                    break;
                    
                case 6:
                    tampilkanInfoToko();
                    break;
                    
                case 7:
                    return;
                    
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            system("cls");
            
        } while(true);
    }
    
    // 2. HAPUS INFORMASI (bisa hapus per field)
    void hapusInfoToko() {
        int pilihan;
        
        cout << "\n=======================================\n";
        cout << "         HAPUS INFORMASI TOKO\n";
        cout << "=======================================\n";
        cout << "Pilih bagian yang ingin dihapus:\n";
        cout << "1. Hapus Nama Toko\n";
        cout << "2. Hapus Alamat\n";
        cout << "3. Hapus Email\n";
        cout << "4. Hapus Telepon\n";
        cout << "5. Hapus Jam Operasional\n";
        cout << "6. Hapus Semua Data\n";
        cout << "7. Batal\n";
        cout << "=======================================\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        
        switch(pilihan) {
            case 1:
                infoToko.namaToko = "[Belum diisi]";
                cout << "\n[^^] Nama toko telah dihapus!\n";
                break;
                
            case 2:
                infoToko.alamat = "[Belum diisi]";
                cout << "\n[^^] Alamat telah dihapus!\n";
                break;
                
            case 3:
                infoToko.email = "[Belum diisi]";
                cout << "\n[^^] Email telah dihapus!\n";
                break;
                
            case 4:
                infoToko.telepon = "[Belum diisi]";
                cout << "\n[^^] Telepon telah dihapus!\n";
                break;
                
            case 5:
                infoToko.jamOperasional = "[Belum diisi]";
                cout << "\n[^^] Jam operasional telah dihapus!\n";
                break;
                
            case 6:
                resetData();
                // Hapus file
                remove(infoTokoFile.c_str());
                adaData = false;
                cout << "\n[^^] Semua data toko telah dihapus!\n";
                break;
                
            case 7:
                cout << "\n[!] Penghapusan dibatalkan.\n";
                return;
                
            default:
                cout << "\n[!] Pilihan tidak valid!\n";
                return;
        }
        
        if (adaData) {
            saveInfoToko();
        }
    }
    
    // 3. TAMPILKAN INFORMASI TOKO
    void tampilkanInfoToko() {
        cout << "\n=======================================\n";
        cout << "         INFORMASI TOKO\n";
        cout << "=======================================\n";
        
        if (!adaData || (infoToko.namaToko == "[Belum diisi]" && 
                        infoToko.alamat == "[Belum diisi]" &&
                        infoToko.email == "[Belum diisi]" &&
                        infoToko.telepon == "[Belum diisi]" &&
                        infoToko.jamOperasional == "[Belum diisi]")) {
            cout << "[!] Belum ada informasi toko yang diisi.\n";
            cout << "Silakan tambah informasi toko terlebih dahulu.\n";
        } else {
            cout << "Nama Toko       : " << infoToko.namaToko << endl;
            cout << "Alamat          : " << infoToko.alamat << endl;
            cout << "Email           : " << infoToko.email << endl;
            cout << "Telepon         : " << infoToko.telepon << endl;
            cout << "Jam Operasional : " << infoToko.jamOperasional << endl;
        }
        cout << "=======================================\n";
    }
    
    // Menu utama informasi toko
    void mainMenu() {
        int choice;
        
        do {
            system("cls");
            cout << "\n=======================================\n";
            cout << "     INFORMASI TOKO - " << username << endl;
            cout << "=======================================\n";
            cout << "1. Kelola Informasi Toko (Tambah/Edit)\n";
            cout << "2. Hapus Informasi Toko\n";
            cout << "3. Tampilkan Informasi Toko\n";
            cout << "4. Kembali ke Menu Penjual\n";
            cout << "=======================================\n";
            cout << "Pilihan: ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                    kelolaInfoToko();
                    break;
                case 2:
                    hapusInfoToko();
                    break;
                case 3:
                    tampilkanInfoToko();
                    break;
                case 4:
                    cout << "\n[^^] Kembali ke menu penjual...\n";
                    return;
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            
        } while(true);
    }
};

// ==================== MENU PENJUAL CLASS ====================

class MenuPenjual {
private:
    string username;
    MenuNode* head;
    const string menuFile = "menu.txt";
    
    // Load menu dari file
    void loadMenu() {
        ifstream file(menuFile);
        if (!file.is_open()) return;
        
        int id, harga, stok;
        string nama;
        
        while (file >> id) {
            file.ignore();
            getline(file, nama);
            file >> harga >> stok;
            addToMenuList(id, nama, harga, stok);
        }
        file.close();
    }
    
    // Simpan menu ke file
    void saveMenu() {
        ofstream file(menuFile);
        MenuNode* temp = head;
        
        while (temp != nullptr) {
            file << temp->id << endl;
            file << temp->nama << endl;
            file << temp->harga << endl;
            file << temp->stok << endl;
            temp = temp->next;
        }
        file.close();
    }
    
    // Tambah ke linked list
    void addToMenuList(int id, string nama, int harga, int stok) {
        MenuNode* baru = new MenuNode;
        baru->id = id;
        baru->nama = nama;
        baru->harga = harga;
        baru->stok = stok;
        baru->next = nullptr;
        
        if (head == nullptr) {
            head = baru;
        } else {
            MenuNode* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = baru;
        }
    }
    
    // Cek apakah ID sudah ada
    bool idExists(int id) {
        MenuNode* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) return true;
            temp = temp->next;
        }
        return false;
    }
    
    // Cari menu by ID
    MenuNode* findMenuById(int id) {
        MenuNode* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }
    
    // Hapus semua menu dari memory
    void clearMenu() {
        MenuNode* temp = head;
        while (temp != nullptr) {
            MenuNode* next = temp->next;
            delete temp;
            temp = next;
        }
        head = nullptr;
    }
    
    // Hitung total menu
    int countMenu() {
        int count = 0;
        MenuNode* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        return count;
    }

public:
    MenuPenjual(string user) : username(user), head(nullptr) {
        loadMenu();
    }
    
    ~MenuPenjual() {
        saveMenu();
        clearMenu();
    }
    
    // 1. TAMPIL MENU
    void showMenu() {
        if (head == nullptr) {
            cout << "\n[!] Tidak ada menu tersedia\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "               DAFTAR MENU\n";
        cout << "=======================================\n";
        cout << "ID\tNama\t\tHarga\t  Stok\n";
        cout << "---------------------------------------\n";
        
        MenuNode* temp = head;
        while (temp != nullptr) {
            cout << temp->id << "\t";
            cout << temp->nama;
            if (temp->nama.length() < 8) cout << "\t";
            cout << "\tRp" << temp->harga << "\t  ";
            cout << temp->stok << endl;
            temp = temp->next;
        }
        
        cout << "---------------------------------------\n";
        cout << "Total menu: " << countMenu() << endl;
    }
    
    // 2. TAMBAH MENU
    void addMenu() {
        int id, harga, stok;
        string nama;
        
        cout << "\n=======================================\n";
        cout << "               TAMBAH MENU\n";
        cout << "=======================================\n";
        cout << "ID Menu: ";
        cin >> id;
        
        if (idExists(id)) {
            cout << "\n[!] ID menu sudah digunakan!\n";
            return;
        }
        
        cout << "Nama Menu : ";
        cin.ignore();
        getline(cin, nama);
        
        cout << "Harga     : Rp ";
        cin >> harga;
        
        cout << "Stok      : ";
        cin >> stok;
        
        addToMenuList(id, nama, harga, stok);
        saveMenu(); // Simpan ke file
        cout << "\n[^^] Menu berhasil ditambahkan!\n";
    }
    
    // 3. EDIT MENU
    void editMenu() {
        if (head == nullptr) {
            cout << "\n[!] Tidak ada menu untuk diedit\n";
            return;
        }
        
        showMenu();
        int id;
        cout << "\nMasukkan ID menu yang akan diedit: ";
        cin >> id;
        
        MenuNode* menu = findMenuById(id);
        if (menu == nullptr) {
            cout << "\n[!] Menu dengan ID " << id << " tidak ditemukan\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "               EDIT MENU\n";
        cout << "=======================================\n";
        cout << "[!] Data lama : \n";
        cout << "Nama  : " << menu->nama << endl;
        cout << "Harga : Rp " << menu->harga << endl;
        cout << "Stok  : " << menu->stok << endl;
        cout << "---------------------------------------\n";
        
        cout << "\n[!] Masukkan data baru :\n";
        cout << "Nama Menu : ";
        cin.ignore();
        getline(cin, menu->nama);
        
        cout << "Harga     : Rp ";
        cin >> menu->harga;
        
        cout << "Stok      : ";
        cin >> menu->stok;
        
        saveMenu(); // Simpan perubahan ke file
        cout << "\n[^^] Menu berhasil diupdate!\n";
    }
    
    // 4. HAPUS MENU
    void deleteMenu() {
        if (head == nullptr) {
            cout << "\n[!] Tidak ada menu untuk dihapus\n";
            return;
        }
        
        showMenu();
        int id;
        cout << "\nMasukkan ID menu yang akan dihapus: ";
        cin >> id;
        
        // Jika menghapus node pertama
        if (head->id == id) {
            MenuNode* temp = head;
            head = head->next;
            cout << "\n[^^] Menu '" << temp->nama << "' berhasil dihapus\n";
            delete temp;
            saveMenu(); // Simpan ke file
            return;
        }
        
        // Cari menu yang akan dihapus
        MenuNode* prev = head;
        MenuNode* current = head->next;
        
        while (current != nullptr && current->id != id) {
            prev = current;
            current = current->next;
        }
        
        if (current == nullptr) {
            cout << "\n[!] Menu dengan ID " << id << " tidak ditemukan\n";
            return;
        }
        
        // Hapus node
        prev->next = current->next;
        cout << "\n[^^] Menu '" << current->nama << "' berhasil dihapus\n";
        delete current;
        saveMenu(); // Simpan ke file
    }
    
    // ==================== SORTING FUNCTIONS ====================
	
	// Fungsi untuk sorting ascending berdasarkan harga
	void sortByHargaAscending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->harga > current->next->harga) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk sorting descending berdasarkan harga
	void sortByHargaDescending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->harga < current->next->harga) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk sorting ascending berdasarkan nama
	void sortByNamaAscending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->nama > current->next->nama) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk sorting descending berdasarkan nama
	void sortByNamaDescending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->nama < current->next->nama) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk sorting ascending berdasarkan stok
	void sortByStokAscending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->stok > current->next->stok) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk sorting descending berdasarkan stok
	void sortByStokDescending() {
	    if (head == nullptr || head->next == nullptr) return;
	    
	    bool swapped;
	    do {
	        swapped = false;
	        MenuNode* current = head;
	        MenuNode* prev = nullptr;
	        
	        while (current->next != nullptr) {
	            if (current->stok < current->next->stok) {
	                // Tukar node
	                MenuNode* nextNode = current->next;
	                current->next = nextNode->next;
	                nextNode->next = current;
	                
	                if (prev == nullptr) {
	                    head = nextNode;
	                } else {
	                    prev->next = nextNode;
	                }
	                
	                prev = nextNode;
	                swapped = true;
	            } else {
	                prev = current;
	                current = current->next;
	            }
	        }
	    } while (swapped);
	}
	
	// Fungsi untuk backup dan restore linked list
	void backupList() {
	    // Simpan head asli
	    MenuNode* originalHead = head;
	    
	    // Buat salinan linked list untuk sorting
	    MenuNode* temp = head;
	    while (temp != nullptr) {
	        // Copy node (tidak perlu deep copy, cukup reference)
	        temp = temp->next;
	    }
	}
	
	void restoreList(MenuNode* originalHead) {
	    // Restore ke urutan semula
	    head = originalHead;
	}
	
	// Menu sorting
	void menuSorting() {
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "           SORTING MENU\n";
	        cout << "=======================================\n";
	        cout << "Pilih kriteria sorting:\n";
	        cout << "1. Sorting berdasarkan Harga\n";
	        cout << "2. Sorting berdasarkan Nama\n";
	        cout << "3. Sorting berdasarkan Stok\n";
	        cout << "4. Kembali ke Menu Penjual\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        switch(pilihan) {
	            case 1:
	                menuSortingHarga();
	                break;
	            case 2:
	                menuSortingNama();
	                break;
	            case 3:
	                menuSortingStok();
	                break;
	            case 4:
	                cout << "\n[^^] Kembali ke menu penjual...\n";
	                return;
	            default:
	                cout << "\n[!] Pilihan tidak valid!\n";
	        }
	        
	        if (pilihan != 4) {
	            cout << "\nTekan Enter untuk melanjutkan...";
	            cin.ignore();
	            cin.get();
	        }
	        
	    } while(true);
	}
	
	// Sub-menu sorting harga
	void menuSortingHarga() {
	    int pilihan;
	    
	    cout << "\n=======================================\n";
	    cout << "       SORTING BERDASARKAN HARGA\n";
	    cout << "=======================================\n";
	    cout << "Pilih urutan sorting:\n";
	    cout << "1. Ascending (Termurah ke Termahal)\n";
	    cout << "2. Descending (Termahal ke Termurah)\n";
	    cout << "3. Kembali\n";
	    cout << "=======================================\n";
	    cout << "Pilihan: ";
	    cin >> pilihan;
	    
	    switch(pilihan) {
	        case 1:
	            sortByHargaAscending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Harga (Ascending)!\n";
	            showMenu();
	            break;
	        case 2:
	            sortByHargaDescending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Harga (Descending)!\n";
	            showMenu();
	            break;
	        case 3:
	            return;
	        default:
	            cout << "\n[!] Pilihan tidak valid!\n";
	    }
	}
	
	// Sub-menu sorting nama
	void menuSortingNama() {
	    int pilihan;
	    
	    cout << "\n=======================================\n";
	    cout << "       SORTING BERDASARKAN NAMA\n";
	    cout << "=======================================\n";
	    cout << "Pilih urutan sorting:\n";
	    cout << "1. Ascending (A-Z)\n";
	    cout << "2. Descending (Z-A)\n";
	    cout << "3. Kembali\n";
	    cout << "=======================================\n";
	    cout << "Pilihan: ";
	    cin >> pilihan;
	    
	    switch(pilihan) {
	        case 1:
	            sortByNamaAscending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Nama (A-Z)!\n";
	            showMenu();
	            break;
	        case 2:
	            sortByNamaDescending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Nama (Z-A)!\n";
	            showMenu();
	            break;
	        case 3:
	            return;
	        default:
	            cout << "\n[!] Pilihan tidak valid!\n";
	    }
	}
	
	// Sub-menu sorting stok
	void menuSortingStok() {
	    int pilihan;
	    
	    cout << "\n=======================================\n";
	    cout << "       SORTING BERDASARKAN STOK\n";
	    cout << "=======================================\n";
	    cout << "Pilih urutan sorting:\n";
	    cout << "1. Ascending (Stok terkecil ke terbesar)\n";
	    cout << "2. Descending (Stok terbesar ke terkecil)\n";
	    cout << "3. Kembali\n";
	    cout << "=======================================\n";
	    cout << "Pilihan: ";
	    cin >> pilihan;
	    
	    switch(pilihan) {
	        case 1:
	            sortByStokAscending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Stok (Ascending)!\n";
	            showMenu();
	            break;
	        case 2:
	            sortByStokDescending();
	            cout << "\n[^^] Menu telah diurutkan berdasarkan Stok (Descending)!\n";
	            showMenu();
	            break;
	        case 3:
	            return;
	        default:
	            cout << "\n[!] Pilihan tidak valid!\n";
	    }
	}
    
    // ==================== SEARCHING FUNCTIONS ====================

	// Fungsi untuk searching berdasarkan nama (linear search)
	void searchByNama() {
	    if (head == nullptr) {
	        cout << "\n[!] Tidak ada menu untuk dicari\n";
	        return;
	    }
	    
	    string keyword;
	    cout << "\n=======================================\n";
	    cout << "       SEARCHING BERDASARKAN NAMA\n";
	    cout << "=======================================\n";
	    cout << "Masukkan nama menu atau kata kunci: ";
	    cin.ignore();
	    getline(cin, keyword);
	    
	    // Konversi ke lowercase untuk case-insensitive search
	    string keywordLower = "";
	    for(char c : keyword) {
	        keywordLower += tolower(c);
	    }
	    
	    cout << "\n=======================================\n";
	    cout << "      HASIL PENCARIAN: '" << keyword << "'\n";
	    cout << "=======================================\n";
	    cout << "ID\tNama\t\tHarga\t  Stok\n";
	    cout << "---------------------------------------\n";
	    
	    bool found = false;
	    MenuNode* temp = head;
	    int count = 0;
	    
	    while (temp != nullptr) {
	        // Konversi nama menu ke lowercase
	        string namaLower = "";
	        for(char c : temp->nama) {
	            namaLower += tolower(c);
	        }
	        
	        // Cek apakah keyword ada di nama menu
	        if (namaLower.find(keywordLower) != string::npos) {
	            cout << temp->id << "\t";
	            cout << temp->nama;
	            if (temp->nama.length() < 8) cout << "\t";
	            cout << "\tRp" << temp->harga << "\t  ";
	            cout << temp->stok << endl;
	            found = true;
	            count++;
	        }
	        temp = temp->next;
	    }
	    
	    if (!found) {
	        cout << "[!] Tidak ditemukan menu dengan kata kunci '" << keyword << "'\n";
	    } else {
	        cout << "---------------------------------------\n";
	        cout << "Ditemukan: " << count << " menu\n";
	    }
	}
	
	// Fungsi untuk searching berdasarkan range harga
	void searchByRangeHarga() {
	    if (head == nullptr) {
	        cout << "\n[!] Tidak ada menu untuk dicari\n";
	        return;
	    }
	    
	    int minHarga, maxHarga;
	    cout << "\n=======================================\n";
	    cout << "     SEARCHING BERDASARKAN RANGE HARGA\n";
	    cout << "=======================================\n";
	    cout << "Masukkan harga minimum: Rp ";
	    cin >> minHarga;
	    cout << "Masukkan harga maksimum: Rp ";
	    cin >> maxHarga;
	    
	    if (minHarga > maxHarga) {
	        cout << "\n[!] Harga minimum tidak boleh lebih besar dari harga maksimum!\n";
	        return;
	    }
	    
	    cout << "\n=======================================\n";
	    cout << "   HASIL PENCARIAN: Rp" << minHarga << " - Rp" << maxHarga << "\n";
	    cout << "=======================================\n";
	    cout << "ID\tNama\t\tHarga\t  Stok\n";
	    cout << "---------------------------------------\n";
	    
	    bool found = false;
	    MenuNode* temp = head;
	    int count = 0;
	    
	    while (temp != nullptr) {
	        if (temp->harga >= minHarga && temp->harga <= maxHarga) {
	            cout << temp->id << "\t";
	            cout << temp->nama;
	            if (temp->nama.length() < 8) cout << "\t";
	            cout << "\tRp" << temp->harga << "\t  ";
	            cout << temp->stok << endl;
	            found = true;
	            count++;
	        }
	        temp = temp->next;
	    }
	    
	    if (!found) {
	        cout << "[!] Tidak ditemukan menu dalam range harga Rp" 
	             << minHarga << " - Rp" << maxHarga << "\n";
	    } else {
	        cout << "---------------------------------------\n";
	        cout << "Ditemukan: " << count << " menu\n";
	    }
	}
	
	// Fungsi untuk searching berdasarkan stok tersedia
	void searchByStok() {
	    if (head == nullptr) {
	        cout << "\n[!] Tidak ada menu untuk dicari\n";
	        return;
	    }
	    
	    int kriteriaStok;
	    cout << "\n=======================================\n";
	    cout << "     SEARCHING BERDASARKAN STOK\n";
	    cout << "=======================================\n";
	    cout << "Pilih kriteria stok:\n";
	    cout << "1. Stok tersedia (stok > 0)\n";
	    cout << "2. Stok habis (stok = 0)\n";
	    cout << "3. Stok menipis (stok <= 5)\n";
	    cout << "=======================================\n";
	    cout << "Pilihan: ";
	    cin >> kriteriaStok;
	    
	    cout << "\n=======================================\n";
	    cout << "ID\tNama\t\tHarga\t  Stok\n";
	    cout << "---------------------------------------\n";
	    
	    bool found = false;
	    MenuNode* temp = head;
	    int count = 0;
	    string kriteriaText = "";
	    
	    while (temp != nullptr) {
	        bool match = false;
	        
	        switch(kriteriaStok) {
	            case 1: // Stok tersedia
	                match = (temp->stok > 0);
	                kriteriaText = "Stok tersedia";
	                break;
	            case 2: // Stok habis
	                match = (temp->stok == 0);
	                kriteriaText = "Stok habis";
	                break;
	            case 3: // Stok menipis
	                match = (temp->stok <= 5 && temp->stok > 0);
	                kriteriaText = "Stok menipis (=5)";
	                break;
	            default:
	                cout << "\n[!] Pilihan tidak valid!\n";
	                return;
	        }
	        
	        if (match) {
	            cout << temp->id << "\t";
	            cout << temp->nama;
	            if (temp->nama.length() < 8) cout << "\t";
	            cout << "\tRp" << temp->harga << "\t  ";
	            cout << temp->stok << endl;
	            found = true;
	            count++;
	        }
	        temp = temp->next;
	    }
	    
	    if (!found) {
	        cout << "[!] Tidak ditemukan menu dengan kriteria '" << kriteriaText << "'\n";
	    } else {
	        cout << "---------------------------------------\n";
	        cout << "Ditemukan: " << count << " menu (" << kriteriaText << ")\n";
	    }
	}
	
	// Fungsi untuk searching berdasarkan ID
	void searchByID() {
	    if (head == nullptr) {
	        cout << "\n[!] Tidak ada menu untuk dicari\n";
	        return;
	    }
	    
	    int idCari;
	    cout << "\n=======================================\n";
	    cout << "        SEARCHING BERDASARKAN ID\n";
	    cout << "=======================================\n";
	    cout << "Masukkan ID menu: ";
	    cin >> idCari;
	    
	    MenuNode* temp = head;
	    bool found = false;
	    
	    while (temp != nullptr) {
	        if (temp->id == idCari) {
	            cout << "\n=======================================\n";
	            cout << "       DETAIL MENU - ID: " << idCari << "\n";
	            cout << "=======================================\n";
	            cout << "ID Menu       : " << temp->id << endl;
	            cout << "Nama Menu     : " << temp->nama << endl;
	            cout << "Harga         : Rp " << temp->harga << endl;
	            cout << "Stok Tersedia : " << temp->stok << " porsi" << endl;
	            
	            // Tambahan informasi
	            if (temp->stok == 0) {
	                cout << "Status        : STOK HABIS\n";
	            } else if (temp->stok <= 5) {
	                cout << "Status        : STOK MENIPIS\n";
	            } else {
	                cout << "Status        : TERSEDIA\n";
	            }
	            
	            found = true;
	            break;
	        }
	        temp = temp->next;
	    }
	    
	    if (!found) {
	        cout << "\n[!] Menu dengan ID " << idCari << " tidak ditemukan!\n";
	    }
	}
	
	// Menu searching utama
	void menuSearching() {
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "           SEARCHING MENU\n";
	        cout << "=======================================\n";
	        cout << "Pilih metode searching:\n";
	        cout << "1. Searching berdasarkan Nama\n";
	        cout << "2. Searching berdasarkan Range Harga\n";
	        cout << "3. Searching berdasarkan Stok\n";
	        cout << "4. Searching berdasarkan ID\n";
	        cout << "5. Kembali ke Menu Penjual\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        switch(pilihan) {
	            case 1:
	                searchByNama();
	                break;
	            case 2:
	                searchByRangeHarga();
	                break;
	            case 3:
	                searchByStok();
	                break;
	            case 4:
	                searchByID();
	                break;
	            case 5:
	                cout << "\n[^^] Kembali ke menu penjual...\n";
	                return;
	            default:
	                cout << "\n[!] Pilihan tidak valid!\n";
	        }
	        
	        if (pilihan != 5) {
	            cout << "\nTekan Enter untuk melanjutkan...";
	            cin.ignore();
	            cin.get();
	        }
	        
	    } while(true);
	}

	// Menu lihat riwayat transaksi
	void lihatRiwayatTransaksiPenjual() {
	    ifstream file("semua_transaksi.txt");
	    
	    if (!file.is_open()) {
	        cout << "\n[!] Belum ada transaksi.\n";
	        return;
	    }
	    
	    cout << "\n=======================================\n";
	    cout << "     RIWAYAT TRANSAKSI PENJUAL\n";
	    cout << "=======================================\n";
	    
	    string idTransaksi, usernamePembeli, tanggal, status;
	    int totalHarga, ongkir, totalBayar;
	    int count = 0;
	    int totalPendapatan = 0;
	    
	    while (getline(file, idTransaksi)) {
	        if (idTransaksi.empty()) continue;
	        
	        getline(file, usernamePembeli);
	        getline(file, tanggal);
	        file >> totalHarga >> ongkir >> totalBayar;
	        file.ignore();
	        getline(file, status);
	        
	        cout << "\nID Transaksi : " << idTransaksi << endl;
	        cout << "Pembeli      : " << usernamePembeli << endl;
	        cout << "Tanggal      : " << tanggal << endl;
	        cout << "Total Harga  : Rp " << totalHarga << endl;
	        cout << "Ongkir       : Rp " << ongkir;
	        if (ongkir == 0) cout << " (GRATIS)";
	        cout << endl;
	        cout << "Total Bayar  : Rp " << totalBayar << endl;
	        cout << "Status       : " << status << endl;
	        cout << "---------------------------------------\n";
	        
	        totalPendapatan += totalBayar;
	        count++;
	    }
	    
	    if (count == 0) {
	        cout << "[!] Belum ada transaksi.\n";
	    } else {
	        cout << "\n=======================================\n";
	        cout << "STATISTIK:\n";
	        cout << "Total Transaksi : " << count << endl;
	        cout << "Total Pendapatan: Rp " << totalPendapatan << endl;
	        
	        // Hitung rata-rata
	        if (count > 0) {
	            double rataRata = (double)totalPendapatan / count;
	            cout << "Rata-rata/transaksi: Rp " << rataRata << endl;
	        }
	    }
	    cout << "=======================================\n";
	    
	    file.close();
	}
	
	// ==================== MENU DATA KTP UNTUK PENJUAL ====================
	void kelolaDataKTPPenjual() {
	    DataManager dataManager;
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "         KELOLA DATA KTP - " << username << endl;
	        cout << "=======================================\n";
	        
	        // Cek apakah sudah ada data KTP
	        DataKTP ktp = dataManager.muatDataKTP(username);
	        
	        if (dataManager.cekDataKTPAda(username)) {
	            dataManager.tampilkanDataKTP(ktp);
	        } else {
	            cout << "[!] Data KTP belum terdaftar.\n";
	        }
	        
	        cout << "\nPilihan:\n";
	        cout << "1. Registrasi Data KTP\n";
	        cout << "2. Edit Data KTP\n";
	        cout << "3. Hapus Data KTP\n";
	        cout << "4. Kembali ke Menu Penjual\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        switch(pilihan) {
	            case 1:
	            case 2:
	                if (pilihan == 1 && dataManager.cekDataKTPAda(username)) {
	                    cout << "\n[!] Data KTP sudah terdaftar.\n";
	                    cout << "Gunakan menu Edit untuk mengubah data.\n";
	                    break;
	                }
	                
	                // Input data KTP
	                cout << "\n=======================================\n";
	                cout << "        INPUT DATA KTP\n";
	                cout << "=======================================\n";
	                
	                cin.ignore();
	                cout << "NIK (16 digit): ";
	                getline(cin, ktp.nik);
	                
	                cout << "Nama Lengkap: ";
	                getline(cin, ktp.nama);
	                
	                cout << "Tempat Lahir: ";
	                getline(cin, ktp.tempatLahir);
	                
	                cout << "Tanggal Lahir (DD-MM-YYYY): ";
	                getline(cin, ktp.tanggalLahir);
	                
	                cout << "Jenis Kelamin (L/P): ";
	                getline(cin, ktp.jenisKelamin);
	                
	                cout << "Alamat (sesuai KTP): ";
	                getline(cin, ktp.alamatKTP);
	                
	                cout << "Agama: ";
	                getline(cin, ktp.agama);
	                
	                cout << "Status Perkawinan: ";
	                getline(cin, ktp.statusPerkawinan);
	                
	                cout << "Pekerjaan: ";
	                getline(cin, ktp.pekerjaan);
	                
	                cout << "Kewarganegaraan: ";
	                getline(cin, ktp.kewarganegaraan);
	                
	                cout << "Berlaku Hingga (DD-MM-YYYY): ";
	                getline(cin, ktp.berlakuHingga);
	                
	                ktp.username = username;
	                dataManager.simpanDataKTP(ktp);
	                break;
	                
	            case 3:
	                if (dataManager.cekDataKTPAda(username)) {
	                    char konfirmasi;
	                    cout << "\n[!] Apakah yakin menghapus data KTP? (y/n): ";
	                    cin >> konfirmasi;
	                    
	                    if (konfirmasi == 'y' || konfirmasi == 'Y') {
	                        // Hapus dengan membuat file baru tanpa data user ini
	                        hapusDataKTPUser(username);
	                        cout << "\n[^^] Data KTP berhasil dihapus!\n";
	                    }
	                } else {
	                    cout << "\n[!] Data KTP tidak ditemukan.\n";
	                }
	                break;
	                
	            case 4:
	                return;
	                
	            default:
	                cout << "\n[!] Pilihan tidak valid!\n";
	        }
	        
	        cout << "\nTekan Enter untuk melanjutkan...";
	        cin.ignore();
	        cin.get();
	        
	    } while(true);
	}
	
	// Fungsi untuk menghapus data KTP user
	void hapusDataKTPUser(const string& username) {
	    ifstream fileIn("data_ktp.txt");
	    ofstream fileOut("data_ktp_temp.txt");
	    
	    if (!fileIn.is_open()) return;
	    
	    string line;
	    bool skipUser = false;
	    int linesToSkip = 0;
	    
	    while (getline(fileIn, line)) {
	        if (line == username && !skipUser) {
	            skipUser = true;
	            linesToSkip = 12; // Skip 12 baris data KTP + separator
	            continue;
	        }
	        
	        if (skipUser && linesToSkip > 0) {
	            linesToSkip--;
	            continue;
	        }
	        
	        if (skipUser && linesToSkip == 0) {
	            skipUser = false;
	            continue;
	        }
	        
	        fileOut << line << endl;
	    }
	    
	    fileIn.close();
	    fileOut.close();
	    
	    remove("data_ktp.txt");
	    rename("data_ktp_temp.txt", "data_ktp.txt");
	}
	
	// ==================== FUNGSI PEMBATALAN ANTRIAN DENGAN STACK ====================
	void batalkanTransaksiDariAntrian() {
	    if (antrianGlobal.isEmpty()) {
	        cout << "\n[!] Antrian kosong, tidak ada yang bisa dibatalkan\n";
	        return;
	    }
	    
	    cout << "\n=======================================\n";
	    cout << "        PEMBATALAN TRANSAKSI (STACK)\n";
	    cout << "=======================================\n";
	    
	    // Tampilkan antrian saat ini
	    antrianGlobal.tampilkanAntrian();
	    
	    string idTransaksi;
	    cout << "\nMasukkan ID Transaksi yang akan dibatalkan: ";
	    cin >> idTransaksi;
	    
	    // Cari transaksi di antrian
	    AntrianTransaksi transaksi = antrianGlobal.cariTransaksi(idTransaksi);
	    if (transaksi.idTransaksi == "") {
	        cout << "\n[!] Transaksi tidak ditemukan dalam antrian\n";
	        return;
	    }
	    
	    cout << "\nDetail transaksi yang akan dibatalkan:\n";
	    cout << "ID Transaksi : " << transaksi.idTransaksi << endl;
	    cout << "Pembeli      : " << transaksi.usernamePembeli << endl;
	    cout << "Total Bayar  : Rp " << transaksi.totalBayar << endl;
	    cout << "Status       : " << transaksi.status << endl;
	    
	    // Input alasan pembatalan
	    string alasan;
	    cout << "\nAlasan pembatalan: ";
	    cin.ignore();
	    getline(cin, alasan);
	    
	    if (alasan.empty()) {
	        alasan = "Tidak disebutkan";
	    }
	    
	    // Konfirmasi
	    char konfirmasi;
	    cout << "\n[!] Yakin ingin membatalkan transaksi ini? (y/n): ";
	    cin >> konfirmasi;
	    
	    if (konfirmasi == 'y' || konfirmasi == 'Y') {
	        // Simpan ke stack pembatalan (UNDO)
	        stackPembatalan.push(transaksi, alasan);
	        
	        // Hapus dari antrian
	        hapusDariAntrian(idTransaksi);
	        
	        cout << "\n[^^] Transaksi " << idTransaksi << " berhasil dibatalkan!\n";
	        cout << "Alasan: " << alasan << endl;
	        cout << "Transaksi disimpan di stack untuk UNDO.\n";
	        
	        // Update status di file transaksi
	        updateStatusTransaksi(idTransaksi, "dibatalkan");
	    } else {
	        cout << "\n[!] Pembatalan dibatalkan\n";
	    }
	}
	
	// Fungsi untuk menghapus transaksi dari antrian global
	void hapusDariAntrian(string idTransaksi) {
	    // Buat antrian sementara
	    QueueAntrian antrianSementara;
	    
	    // Pindahkan semua transaksi kecuali yang dibatalkan
	    while (!antrianGlobal.isEmpty()) {
	        AntrianTransaksi transaksi = antrianGlobal.prosesAntrian();
	        if (transaksi.idTransaksi != idTransaksi) {
	            antrianSementara.tambahAntrian(
	                transaksi.idTransaksi, 
	                transaksi.usernamePembeli, 
	                transaksi.totalBayar,
	                transaksi.waktuOrder
	            );
	            // Set status yang sesuai
	            antrianSementara.ubahStatus(transaksi.idTransaksi, transaksi.status);
	        }
	    }
	    
	    // Kembalikan ke antrian global
	    while (!antrianSementara.isEmpty()) {
	        AntrianTransaksi transaksi = antrianSementara.prosesAntrian();
	        antrianGlobal.tambahAntrian(
	            transaksi.idTransaksi, 
	            transaksi.usernamePembeli, 
	            transaksi.totalBayar,
	            transaksi.waktuOrder
	        );
	        antrianGlobal.ubahStatus(transaksi.idTransaksi, transaksi.status);
	    }
	}
	
	// Fungsi untuk mengupdate status di file transaksi
	void updateStatusTransaksi(string idTransaksi, string statusBaru) {
	    // Update di file semua_transaksi
	    ifstream fileIn("semua_transaksi.txt");
	    ofstream fileOut("semua_transaksi_temp.txt");
	    
	    if (!fileIn.is_open()) return;
	    
	    string id, pembeli, tanggal, status;
	    int totalHarga, ongkir, totalBayar;
	    
	    while (getline(fileIn, id)) {
	        if (id.empty()) continue;
	        
	        getline(fileIn, pembeli);
	        getline(fileIn, tanggal);
	        fileIn >> totalHarga >> ongkir >> totalBayar;
	        fileIn.ignore();
	        getline(fileIn, status);
	        
	        if (id == idTransaksi) {
	            status = statusBaru;
	        }
	        
	        fileOut << id << endl;
	        fileOut << pembeli << endl;
	        fileOut << tanggal << endl;
	        fileOut << totalHarga << endl;
	        fileOut << ongkir << endl;
	        fileOut << totalBayar << endl;
	        fileOut << status << endl;
	    }
	    
	    fileIn.close();
	    fileOut.close();
	    
	    remove("semua_transaksi.txt");
	    rename("semua_transaksi_temp.txt", "semua_transaksi.txt");
	}
	
	// Fungsi untuk restore/undo pembatalan dari stack
	void restoreTransaksiDibatalkan() {
	    if (stackPembatalan.isEmpty()) {
	        cout << "\n[!] Stack pembatalan kosong, tidak ada yang bisa direstore\n";
	        return;
	    }
	    
	    cout << "\n=======================================\n";
	    cout << "        RESTORE TRANSAKSI (UNDO)\n";
	    cout << "=======================================\n";
	    
	    // Tampilkan stack teratas
	    StackPembatalan pembatalan = stackPembatalan.peek();
	    
	    cout << "\nTransaksi teratas di stack:\n";
	    cout << "ID Transaksi : " << pembatalan.data.idTransaksi << endl;
	    cout << "Pembeli      : " << pembatalan.data.usernamePembeli << endl;
	    cout << "Total Bayar  : Rp " << pembatalan.data.totalBayar << endl;
	    cout << "Alasan batal : " << pembatalan.alasanPembatalan << endl;
	    
	    char konfirmasi;
	    cout << "\n[!] Yakin ingin merestore transaksi ini dari stack? (y/n): ";
	    cin >> konfirmasi;
	    
	    if (konfirmasi == 'y' || konfirmasi == 'Y') {
	        // Pop dari stack
	        pembatalan = stackPembatalan.pop();
	        
	        // Tambah kembali ke antrian
	        antrianGlobal.tambahAntrian(
	            pembatalan.data.idTransaksi,
	            pembatalan.data.usernamePembeli,
	            pembatalan.data.totalBayar,
	            pembatalan.data.waktuOrder
	        );
	        antrianGlobal.ubahStatus(pembatalan.data.idTransaksi, "menunggu");
	        
	        // Update status di file
	        updateStatusTransaksi(pembatalan.data.idTransaksi, "sukses");
	        
	        cout << "\n[^^] Transaksi berhasil direstore dari stack ke antrian!\n";
	        cout << "ID Transaksi: " << pembatalan.data.idTransaksi << endl;
	    } else {
	        cout << "\n[!] Restore dibatalkan\n";
	    }
	}
	
	// Menu pembatalan dengan stack
	void menuPembatalanStack() {
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "        MANAJEMEN PEMBATALAN (STACK)\n";
	        cout << "=======================================\n";
	        
	        // Statistik
	        int totalPembatalan = stackPembatalan.getJumlahPembatalan();
	        int totalAntrian = antrianGlobal.getJumlah();
	        
	        cout << "STATISTIK:\n";
	        cout << "Transaksi dalam antrian  : " << totalAntrian << endl;
	        cout << "Transaksi dalam stack    : " << totalPembatalan << endl;
	        cout << "=======================================\n";
	        
	        cout << "1. Batalkan Transaksi dari Antrian (PUSH ke Stack)\n";
	        cout << "2. Lihat History Pembatalan (Isi Stack)\n";
	        cout << "3. Restore Transaksi dari Stack (POP dari Stack)\n";
	        cout << "4. Kembali ke Menu Antrian\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        switch(pilihan) {
	            case 1:
	                batalkanTransaksiDariAntrian();
	                break;
	            case 2:
	                stackPembatalan.tampilkanHistory();
	                break;
	            case 3:
	                restoreTransaksiDibatalkan();
	                break;
	            case 4:
	                return;
	            default:
	                cout << "\n[!] Pilihan tidak valid\n";
	        }
	        
	        cout << "\nTekan Enter untuk melanjutkan...";
	        cin.ignore();
	        cin.get();
	        
	    } while(true);
	}

	void kelolaAntrian() {
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "        KELOLA ANTRIAN TRANSAKSI\n";
	        cout << "=======================================\n";
	        
	        // Statistik
	        int menunggu = antrianGlobal.hitungStatus("menunggu");
	        int diproses = antrianGlobal.hitungStatus("diproses");
	        
	        cout << "STATUS ANTRIAN:\n";
	        cout << "Menunggu: " << menunggu << " transaksi\n";
	        cout << "Diproses: " << diproses << " transaksi\n";
	        cout << "Total   : " << antrianGlobal.getJumlah() << " transaksi\n";
	        cout << "Stack Pembatalan: " << stackPembatalan.getJumlahPembatalan() << " transaksi\n";
	        cout << "=======================================\n";
	        
	        cout << "1. Tampilkan Antrian\n";
	        cout << "2. Proses Transaksi Berikutnya\n";
	        cout << "3. Cari Transaksi\n";
	        cout << "4. Ubah Status Transaksi\n";
	        cout << "5. Manajemen Pembatalan (Stack)\n";
	        cout << "6. Kembali\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        switch(pilihan) {
	            case 1:
	                antrianGlobal.tampilkanAntrian();
	                break;
	            case 2:
	                {
	                    AntrianTransaksi transaksi = antrianGlobal.prosesAntrian();
	                    if (transaksi.idTransaksi != "") {
	                        cout << "\n[^^] Transaksi diproses: " << transaksi.idTransaksi << endl;
	                        cout << "Pembeli: " << transaksi.usernamePembeli << endl;
	                        cout << "Total : Rp " << transaksi.totalBayar << endl;
	                    } else {
	                        cout << "\n[!] Antrian kosong\n";
	                    }
	                }
	                break;
	            case 3:
	                {
	                    string id;
	                    cout << "\nMasukkan ID Transaksi: ";
	                    cin >> id;
	                    AntrianTransaksi transaksi = antrianGlobal.cariTransaksi(id);
	                    if (transaksi.idTransaksi != "") {
	                        cout << "\nDitemukan:\n";
	                        cout << "ID: " << transaksi.idTransaksi << endl;
	                        cout << "Pembeli: " << transaksi.usernamePembeli << endl;
	                        cout << "Total: Rp " << transaksi.totalBayar << endl;
	                        cout << "Status: " << transaksi.status << endl;
	                    } else {
	                        cout << "\n[!] Transaksi tidak ditemukan\n";
	                    }
	                }
	                break;
	            case 4:
	                {
	                    string id, status;
	                    cout << "\nMasukkan ID Transaksi: ";
	                    cin >> id;
	                    cout << "Status baru (menunggu/diproses/selesai): ";
	                    cin >> status;
	                    if (antrianGlobal.ubahStatus(id, status)) {
	                        cout << "\n[^^] Status berhasil diubah\n";
	                    } else {
	                        cout << "\n[!] Transaksi tidak ditemukan\n";
	                    }
	                }
	                break;
	            case 5:
	            	menuPembatalanStack();
	            	break;
	            case 6:
	                return;
	            default:
	                cout << "\n[!] Pilihan tidak valid\n";
	        }
	        
	        cout << "\nTekan Enter untuk melanjutkan...";
	        cin.ignore();
	        cin.get();
	        
	    } while(true);
	}

    // Menu utama penjual
    void mainMenu() {
        int choice;
        
        do {
            system("cls");
            cout << "\n=======================================\n";
	        cout << "          MENU PENJUAL - " << username <<endl;
	        cout << "=======================================\n";
            cout << "1. Informasi Toko\n";
            cout << "2. Informasi Menu\n";
            cout << "3. Sorting Menu\n";
            cout << "4. Seaching Menu\n";
            cout << "5. Lihat Riwayat Transaksi\n";
            cout << "6. Kelola Data KTP Penjual\n";
            cout << "7. Kelola Antrian Pesanan\n";
            cout << "8. Logout\n";
            cout << "=======================================\n";
            cout << "Pilihan: ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                	{
                    	MenuInformasiToko infoToko(username);
                    	infoToko.mainMenu();
					}
                    break;
                case 2:
                    menuInformasiMenu();
                    break;
                case 3:
                	menuSorting();
                	break;
                case 4:
                	menuSearching();
                	break;
                case 5:
                	lihatRiwayatTransaksiPenjual();
                	break;
                case 6:
                	kelolaDataKTPPenjual();
                	break;
                case 7:
                	kelolaAntrian();
                	break;
                case 8:
                    cout << "\n[^^] Logout berhasil!\n";
                    return;
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
        } while(true);
    }
    
    void menuInformasiMenu() {
	    int choice;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "          INFORMASI MENU\n";
	        cout << "=======================================\n";
	        cout << "1. Tampilkan Menu\n";
	        cout << "2. Tambah Menu\n";
	        cout << "3. Edit Menu\n";
	        cout << "4. Hapus Menu\n";
	        cout << "5. Kembali ke Menu Penjual\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> choice;
	        
	        switch(choice) {
	            case 1:
	                showMenu();
	                break;
	            case 2:
	                addMenu();
	                break;
	            case 3:
	                editMenu();
	                break;
	            case 4:
	                deleteMenu();
	                break;
	            case 5:
	                return;
	            default:
	                cout << "\n[!] Pilihan tidak valid!\n";
	        }
	        
	        cout << "\nTekan Enter untuk melanjutkan...";
	        cin.ignore();
	        cin.get();
	    } while(true);
	}
};

// ==================== PROFIL PEMBELI STRUCT ====================  

struct ProfilPembeli {
    string username;     
    string namaLengkap;
    string alamat;
    string noHP;
    string email;
};

// ==================== STRUCT UNTUK KERANJANG ====================

struct KeranjangItem {
    int menuID;
    string namaMenu;
    int hargaSatuan;
    int jumlah;
    int subtotal;
    KeranjangItem* next;
};

// ==================== STRUCT UNTUK TRANSAKSI ====================

struct Transaksi {
    string idTransaksi;
    string usernamePembeli;
    string tanggal;
    int totalHarga;
    int ongkir;
    int totalBayar;
    string status; // "sukses", "gagal"
    Transaksi* next;
};

// ==================== MENU PEMBELI CLASS ====================

class MenuPembeli {
private:
    string username;
    ProfilPembeli profil;
    const string profilFile;
    KeranjangItem* keranjangHead;
    int jumlahItemKeranjang;
    
    // Generate nama file berdasarkan username
    string generateProfilFilename() {
        return "profil_" + username + ".txt";
    }
    
    // Load profil dari file
    void loadProfil() {
        ifstream file(profilFile);
        if (!file.is_open()) {
            // Inisialisasi dengan data default
            profil.username = username;
            profil.namaLengkap = "[Belum diisi]";
            profil.alamat = "[Belum diisi]";
            profil.noHP = "[Belum diisi]";
            profil.email = "[Belum diisi]";
            return;
        }
        
        // Baca data dari file
        getline(file, profil.namaLengkap);
        getline(file, profil.alamat);
        getline(file, profil.noHP);
        getline(file, profil.email);
        
        file.close();
        profil.username = username;
    }
    
    // Simpan profil ke file
    void saveProfil() {
        ofstream file(profilFile);
        
        file << profil.namaLengkap << endl;
        file << profil.alamat << endl;
        file << profil.noHP << endl;
        file << profil.email << endl;
        
        file.close();
    }
    
    // Fungsi untuk edit/tambah data
    void editDataProfil(int pilihan) {
        switch(pilihan) {
            case 1: // Nama Lengkap
                cout << "\nNama Lengkap saat ini: " << profil.namaLengkap << endl;
                cout << "Masukkan Nama Lengkap baru: ";
                cin.ignore();
                getline(cin, profil.namaLengkap);
                cout << "\n[^^] Nama lengkap berhasil diupdate!\n";
                break;
                
            case 2: // Alamat
                cout << "\nAlamat saat ini: " << profil.alamat << endl;
                cout << "Masukkan Alamat baru: ";
                cin.ignore();
                getline(cin, profil.alamat);
                cout << "\n[^^] Alamat berhasil diupdate!\n";
                break;
                
            case 3: // Nomor HP
                cout << "\nNomor HP saat ini: " << profil.noHP << endl;
                cout << "Masukkan Nomor HP baru: ";
                cin.ignore();
                getline(cin, profil.noHP);
                cout << "\n[^^] Nomor HP berhasil diupdate!\n";
                break;
                
            case 4: // Email
                cout << "\nEmail saat ini: " << profil.email << endl;
                cout << "Masukkan Email baru: ";
                cin.ignore();
                getline(cin, profil.email);
                cout << "\n[^^] Email berhasil diupdate!\n";
                break;
                
            case 5: // Hapus semua
                profil.namaLengkap = "[Belum diisi]";
                profil.alamat = "[Belum diisi]";
                profil.noHP = "[Belum diisi]";
                profil.email = "[Belum diisi]";
                cout << "\n[^^] Semua data profil telah dihapus!\n";
                break;
        }
        saveProfil();
    }
    
    // Hapus data spesifik
    void hapusDataSpesifik(int pilihan) {
        switch(pilihan) {
            case 1:
                profil.namaLengkap = "[Belum diisi]";
                cout << "\n[^^] Nama lengkap telah dihapus!\n";
                break;
            case 2:
                profil.alamat = "[Belum diisi]";
                cout << "\n[^^] Alamat telah dihapus!\n";
                break;
            case 3:
                profil.noHP = "[Belum diisi]";
                cout << "\n[^^] Nomor HP telah dihapus!\n";
                break;
            case 4:
                profil.email = "[Belum diisi]";
                cout << "\n[^^] Email telah dihapus!\n";
                break;
        }
        saveProfil();
    }
    
    void tambahKeKeranjang(int id, string nama, int harga, int jumlah) {
        KeranjangItem* baru = new KeranjangItem;
        baru->menuID = id;
        baru->namaMenu = nama;
        baru->hargaSatuan = harga;
        baru->jumlah = jumlah;
        baru->subtotal = harga * jumlah;
        baru->next = nullptr;
        
        if (keranjangHead == nullptr) {
            keranjangHead = baru;
        } else {
            KeranjangItem* temp = keranjangHead;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = baru;
        }
        jumlahItemKeranjang++;
        cout << "\n[^^] " << nama << " ditambahkan ke keranjang!\n";
    }
	
	// Generate ID transaksi unik
	string generateIDTransaksi() {
	    static int counter = 1000;  // Mulai dari 1000
	    return "T" + to_string(counter++);
	}
    
    // Simpan transaksi ke file
    void simpanTransaksi(int totalHarga, int ongkir, int totalBayar) {
        string idTransaksi = generateIDTransaksi();
        
        // ===== INPUT TANGGAL MANUAL =====
	    string tanggal;
	    cout << "\n=======================================\n";
	    cout << "        INPUT TANGGAL TRANSAKSI\n";
	    cout << "=======================================\n";
	    cout << "Format: DD-MM-YYYY\n";
	    cout << "Contoh: 09-12-2023\n";
	    cout << "Masukkan tanggal transaksi: ";
	    cin.ignore();  // Clear buffer
	    getline(cin, tanggal);
	    
	    // Validasi sederhana
	    if (tanggal.empty()) {
	        tanggal = "[TANGGAL-TIDAK-DIISI]";
	    }
	    
        string transaksiFile = "transaksi_" + username + ".txt";
        
        // Simpan transaksi user
        ofstream fileUser(transaksiFile, ios::app);
        fileUser << idTransaksi << endl;
        fileUser << tanggal << endl;
        fileUser << totalHarga << endl;
        fileUser << ongkir << endl;
        fileUser << totalBayar << endl;
        fileUser << "sukses" << endl;
        
        // Simpan detail items
        KeranjangItem* temp = keranjangHead;
        while (temp != nullptr) {
            fileUser << temp->menuID << " " << temp->namaMenu << " " 
                     << temp->jumlah << " " << temp->subtotal << endl;
            temp = temp->next;
        }
        fileUser << "---" << endl; // Separator antar transaksi
        fileUser.close();
        
        // Simpan ke file master transaksi (untuk penjual)
        ofstream fileMaster("semua_transaksi.txt", ios::app);
        fileMaster << idTransaksi << endl;
        fileMaster << username << endl;
        fileMaster << tanggal << endl;
        fileMaster << totalHarga << endl;
        fileMaster << ongkir << endl;
        fileMaster << totalBayar << endl;
        fileMaster << "sukses" << endl;
        fileMaster.close();
        
        cout << "\n[?] Transaksi berhasil! ID: " << idTransaksi << endl;
        cout << "Tanggal: " << tanggal << endl;
        cout << "Detail transaksi disimpan.\n";
        
        antrianGlobal.tambahAntrian(idTransaksi, username, totalBayar, tanggal);
		cout << "\n[?] Transaksi masuk antrian: " << idTransaksi << endl;
    }
    
    // Update stok di file menu.txt
    void updateStokMenu() {
	    // Buat file temporary
	    ofstream tempFile("menu_temp.txt");
	    ifstream fileIn("menu.txt");
	    
	    if (!fileIn.is_open()) return;
	    
	    // Proses setiap menu di file
	    while (!fileIn.eof()) {
	        int id, harga, stok;
	        string nama;
	        
	        fileIn >> id;
	        if (fileIn.eof()) break;
	        
	        fileIn.ignore();
	        getline(fileIn, nama);
	        fileIn >> harga >> stok;
	        
	        // Cek apakah menu ini ada di keranjang
	        KeranjangItem* tempKeranjang = keranjangHead;
	        bool ditemukan = false;
	        int jumlahDibeli = 0;
	        
	        while (tempKeranjang != nullptr && !ditemukan) {
	            if (tempKeranjang->menuID == id) {
	                ditemukan = true;
	                jumlahDibeli = tempKeranjang->jumlah;
	            }
	            tempKeranjang = tempKeranjang->next;
	        }
	        
	        // Update stok jika ditemukan
	        if (ditemukan) {
	            stok -= jumlahDibeli;
	        }
	        
	        // Tulis ke file temporary
	        tempFile << id << endl;
	        tempFile << nama << endl;
	        tempFile << harga << endl;
	        tempFile << stok << endl;
	    }
	    
	    fileIn.close();
	    tempFile.close();
	    
	    // Ganti file asli dengan temporary
	    remove("menu.txt");
	    rename("menu_temp.txt", "menu.txt");
	}

public:
    MenuPembeli(string user) : username(user), profilFile(generateProfilFilename()), 
                                keranjangHead(nullptr), jumlahItemKeranjang(0) {
        loadProfil();
    }
    
    ~MenuPembeli() {
        saveProfil();
        hapusKeranjang();
    }
    
    // ========== MENU 1: KELOLA PROFIL (TAMBAH/EDIT/HAPUS/LIHAT) ==========
    void kelolaProfil() {
        int pilihan;
        
        do {
            system("cls");
            cout << "\n=======================================\n";
            cout << "         KELOLA PROFIL PEMBELI\n";
            cout << "=======================================\n";
            
            // Tampilkan profil saat ini
            cout << "PROFIL SAAT INI:\n";
            cout << "Nama  : " << profil.namaLengkap << endl;
            cout << "Alamat: " << profil.alamat << endl;
            cout << "No HP : " << profil.noHP << endl;
            cout << "Email : " << profil.email << endl;
            cout << "=======================================\n";
            
            cout << "Pilih aksi:\n";
            cout << "1. Edit/Tambah Nama Lengkap\n";
            cout << "2. Edit/Tambah Alamat\n";
            cout << "3. Edit/Tambah Nomor HP\n";
            cout << "4. Edit/Tambah Email\n";
            cout << "5. Hapus Data Profil\n";
            cout << "6. Tampilkan Profil Lengkap\n";
            cout << "7. Kembali ke Menu Utama\n";
            cout << "=======================================\n";
            cout << "Pilihan: ";
            cin >> pilihan;
            
            switch(pilihan) {
                case 1:
                case 2:
                case 3:
                case 4:
                    editDataProfil(pilihan);
                    break;
                    
                case 5:
                    menuHapusData();
                    break;
                    
                case 6:
                    tampilkanProfilLengkap();
                    break;
                    
                case 7:
                    cout << "\n[^^] Kembali ke menu utama...\n";
                    return;
                    
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            if (pilihan != 7) {
                cout << "\nTekan Enter untuk melanjutkan...";
                cin.ignore();
                cin.get();
            }
            
        } while(true);
    }
    
    // Sub-menu untuk hapus data
    void menuHapusData() {
        int pilihan;
        
        cout << "\n=======================================\n";
        cout << "         HAPUS DATA PROFIL\n";
        cout << "=======================================\n";
        cout << "Pilih data yang ingin dihapus:\n";
        cout << "1. Hapus Nama Lengkap\n";
        cout << "2. Hapus Alamat\n";
        cout << "3. Hapus Nomor HP\n";
        cout << "4. Hapus Email\n";
        cout << "5. Hapus Semua Data\n";
        cout << "6. Batal\n";
        cout << "=======================================\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        
        if (pilihan >= 1 && pilihan <= 4) {
            hapusDataSpesifik(pilihan);
        } else if (pilihan == 5) {
            editDataProfil(5); // Hapus semua
        } else if (pilihan == 6) {
            cout << "\n[!] Penghapusan dibatalkan.\n";
        } else {
            cout << "\n[!] Pilihan tidak valid!\n";
        }
    }
    
    // Tampilkan profil lengkap dengan status
    void tampilkanProfilLengkap() {
        cout << "\n=======================================\n";
        cout << "          PROFIL LENGKAP\n";
        cout << "=======================================\n";
        cout << "Username      : " << username << endl;
        cout << "Nama Lengkap  : " << profil.namaLengkap << endl;
        cout << "Alamat        : " << profil.alamat << endl;
        cout << "Nomor HP      : " << profil.noHP << endl;
        cout << "Email         : " << profil.email << endl;
        cout << "=======================================\n";
        
        // Status kelengkapan
        int dataTerisi = 0;
        if (profil.namaLengkap != "[Belum diisi]") dataTerisi++;
        if (profil.alamat != "[Belum diisi]") dataTerisi++;
        if (profil.noHP != "[Belum diisi]") dataTerisi++;
        if (profil.email != "[Belum diisi]") dataTerisi++;
        
        cout << "STATUS        : ";
        if (dataTerisi == 4) {
            cout << "[^^] PROFIL LENGKAP\n";
        } else if (dataTerisi == 0) {
            cout << "[!] BELUM ADA DATA\n";
        } else {
            cout << "[!] " << dataTerisi << "/4 DATA TERISI\n";
        }
        cout << "=======================================\n";
    }
    
    // ========== MENU 2: LIHAT MENU ==========
    void lihatMenu() {
        // Baca file menu.txt
        ifstream file("menu.txt");
        if (!file.is_open()) {
            cout << "\n[!] Menu makanan belum tersedia.\n";
            cout << "Silakan tunggu penjual menambahkan menu.\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "          DAFTAR MENU MAKANAN\n";
        cout << "=======================================\n";
        
        // Baca data toko terlebih dahulu (jika ada)
        ifstream fileToko("info_toko.txt");
        if (fileToko.is_open()) {
            string namaToko, alamat, email, telepon, jamOperasional;
            getline(fileToko, namaToko);
            getline(fileToko, alamat);
            getline(fileToko, email);
            getline(fileToko, telepon);
            getline(fileToko, jamOperasional);
            
            if (namaToko != "[Belum diisi]") {
                cout << "TOKO: " << namaToko << endl;
                if (jamOperasional != "[Belum diisi]") {
                    cout << "Jam Buka: " << jamOperasional << endl;
                }
                cout << "---------------------------------------\n";
            }
            fileToko.close();
        }
        
        cout << "ID\tNama\t\tHarga\t  Stok\n";
        cout << "---------------------------------------\n";
        
        int id, harga, stok;
        string nama;
        int count = 0;
        int totalMenu = 0;
        
        while (file >> id) {
            file.ignore();
            getline(file, nama);
            file >> harga >> stok;
            
            // Hanya tampilkan jika stok > 0
            if (stok > 0) {
                cout << id << "\t";
                cout << nama;
                if (nama.length() < 8) cout << "\t";
                cout << "\tRp" << harga << "\t  ";
                cout << stok << endl;
                count++;
            }
            totalMenu++;
        }
        
        file.close();
        
        if (count == 0) {
            if (totalMenu == 0) {
                cout << "[!] Belum ada menu yang tersedia.\n";
            } else {
                cout << "[!] Semua menu sedang habis stok.\n";
            }
        } else {
            cout << "---------------------------------------\n";
            cout << "Menu tersedia: " << count << " dari " << totalMenu << " menu\n";
            
            // Tampilkan menu dengan stok menipis (= 5)
            cout << "\n[!] PERHATIAN - Stok Menipis (<= 5):\n";
            file.open("menu.txt");
            while (file >> id) {
                file.ignore();
                getline(file, nama);
                file >> harga >> stok;
                
                if (stok > 0 && stok <= 5) {
                    cout << ">> " << nama << " (Stok: " << stok << ")\n";
                }
            }
            file.close();
        }
        cout << "=======================================\n";
    }
    
	// Fungsi tambah untuk keranjang
    void tambahKeKeranjangMenu() {
	    char pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "       TAMBAH ITEM KE KERANJANG\n";
	        cout << "=======================================\n";
	        
	        lihatMenu();
	        
	        ifstream file("menu.txt");
	        if (!file.is_open()) {
	            cout << "\n[!] Tidak ada menu tersedia.\n";
	            cout << "\nTekan Enter untuk kembali...";
	            cin.ignore();
	            cin.get();
	            return;
	        }
	        
	        int idPilih, jumlah;
	        cout << "\nMasukkan ID menu yang ingin dibeli: ";
	        cin >> idPilih;
	        
	        // Cek apakah menu ID valid
	        bool idValid = false;
	        int id, harga, stok;
	        string nama;
	        
	        file.clear();
	        file.seekg(0);
	        
	        while (file >> id) {
	            file.ignore();
	            getline(file, nama);
	            file >> harga >> stok;
	            
	            if (id == idPilih) {
	                idValid = true;
	                cout << "Menu: " << nama << endl;
	                cout << "Harga: Rp " << harga << endl;
	                cout << "Stok tersedia: " << stok << endl;
	                break;
	            }
	        }
	        
	        if (!idValid) {
	            cout << "\n[!] Menu dengan ID " << idPilih << " tidak ditemukan.\n";
	            cout << "\nTekan Enter untuk melanjutkan...";
	            cin.ignore();
	            cin.get();
	            continue;
	        }
	        
	        // Input jumlah
	        cout << "Masukkan jumlah: ";
	        cin >> jumlah;
	        
	        // Cek stok lagi
	        file.clear();
	        file.seekg(0);
	        bool stokCukup = false;
	        
	        while (file >> id) {
	            file.ignore();
	            getline(file, nama);
	            file >> harga >> stok;
	            
	            if (id == idPilih) {
	                if (stok <= 0) {
	                    cout << "\n[!] Maaf, stok menu ini habis.\n";
	                } else if (jumlah > stok) {
	                    cout << "\n[!] Stok tidak mencukupi. Stok tersedia: " << stok << endl;
	                } else {
	                    // Cek apakah item sudah ada di keranjang
	                    bool itemSudahAda = false;
	                    KeranjangItem* temp = keranjangHead;
	                    while (temp != nullptr) {
	                        if (temp->menuID == idPilih) {
	                            // Update jumlah jika sudah ada
	                            temp->jumlah += jumlah;
	                            temp->subtotal = temp->hargaSatuan * temp->jumlah;
	                            itemSudahAda = true;
	                            cout << "\n[^^] Jumlah " << nama << " diupdate di keranjang!\n";
	                            cout << "Jumlah sekarang: " << temp->jumlah << endl;
	                            break;
	                        }
	                        temp = temp->next;
	                    }
	                    
	                    if (!itemSudahAda) {
	                        tambahKeKeranjang(id, nama, harga, jumlah);
	                    }
	                    stokCukup = true;
	                }
	                break;
	            }
	        }
	        file.close();
	        
	        if (!stokCukup) {
	            cout << "\n[!] Gagal menambahkan ke keranjang.\n";
	        }
	        
	        // Tampilkan keranjang saat ini
	        cout << "\n=======================================\n";
	        cout << "      KERANJANG SAAT INI\n";
	        cout << "=======================================\n";
	        tampilkanKeranjang();
	        
	        // Tanya apakah ingin tambah lagi
	        cout << "\n=======================================\n";
	        cout << "Apakah ingin menambah item lain? (y/n): ";
	        cin >> pilihan;
	        
	    } while (pilihan == 'y' || pilihan == 'Y');
	    
	    cout << "\n[^^] Kembali ke menu utama...\n";
	}
    
    // Fungsi hapus keranjang
    void hapusDariKeranjang() {
	    if (keranjangHead == nullptr) {
	        cout << "\n[!] Keranjang belanja kosong.\n";
	        return;
	    }
	    
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "        HAPUS ITEM DARI KERANJANG\n";
	        cout << "=======================================\n";
	        
	        // Tampilkan keranjang dengan nomor urut
	        cout << "No  Menu\t\tJml  Harga  Subtotal\n";
	        cout << "---------------------------------------\n";
	        
	        KeranjangItem* temp = keranjangHead;
	        int no = 1;
	        while (temp != nullptr) {
	            cout << no << ".  " << temp->namaMenu;
	            if (temp->namaMenu.length() < 8) cout << "\t";
	            cout << "\t" << temp->jumlah << "   ";
	            cout << temp->hargaSatuan << "   ";
	            cout << temp->subtotal << endl;
	            temp = temp->next;
	            no++;
	        }
	        
	        cout << "=======================================\n";
	        cout << "0. Kembali ke Menu Utama\n";
	        cout << "=======================================\n";
	        cout << "Pilih nomor item yang akan dihapus: ";
	        cin >> pilihan;
	        
	        if (pilihan == 0) {
	            return;
	        }
	        
	        if (pilihan < 1 || pilihan >= no) {
	            cout << "\n[!] Pilihan tidak valid!\n";
	            cout << "\nTekan Enter untuk melanjutkan...";
	            cin.ignore();
	            cin.get();
	            continue;
	        }
	        
	        // Hapus item berdasarkan nomor urut
	        if (pilihan == 1) {
	            // Hapus item pertama
	            KeranjangItem* toDelete = keranjangHead;
	            keranjangHead = keranjangHead->next;
	            cout << "\n[^^] " << toDelete->namaMenu << " dihapus dari keranjang!\n";
	            delete toDelete;
	            jumlahItemKeranjang--;
	        } else {
	            // Hapus item di tengah/akhir
	            KeranjangItem* prev = keranjangHead;
	            KeranjangItem* current = keranjangHead->next;
	            int currentNo = 2;
	            
	            while (current != nullptr && currentNo < pilihan) {
	                prev = current;
	                current = current->next;
	                currentNo++;
	            }
	            
	            if (current != nullptr) {
	                prev->next = current->next;
	                cout << "\n[^^] " << current->namaMenu << " dihapus dari keranjang!\n";
	                delete current;
	                jumlahItemKeranjang--;
	            }
	        }
	        
	        // Tanya apakah ingin hapus lagi
	        if (keranjangHead != nullptr) {
	            char hapusLagi;
	            cout << "\nApakah ingin menghapus item lain? (y/n): ";
	            cin >> hapusLagi;
	            
	            if (hapusLagi != 'y' && hapusLagi != 'Y') {
	                break;
	            }
	        } else {
	            cout << "\n[!] Keranjang sekarang kosong.\n";
	            break;
	        }
	        
	    } while (true);
	}
    
    // Fungsi edit keranjang
    void editJumlahKeranjang() {
	    if (keranjangHead == nullptr) {
	        cout << "\n[!] Keranjang belanja kosong.\n";
	        return;
	    }
	    
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "        EDIT JUMLAH ITEM KERANJANG\n";
	        cout << "=======================================\n";
	        
	        // Tampilkan keranjang
	        cout << "No  Menu\t\tJml  Harga  Subtotal\n";
	        cout << "---------------------------------------\n";
	        
	        KeranjangItem* temp = keranjangHead;
	        int no = 1;
	        while (temp != nullptr) {
	            cout << no << ".  " << temp->namaMenu;
	            if (temp->namaMenu.length() < 8) cout << "\t";
	            cout << "\t" << temp->jumlah << "   ";
	            cout << temp->hargaSatuan << "   ";
	            cout << temp->subtotal << endl;
	            temp = temp->next;
	            no++;
	        }
	        
	        cout << "=======================================\n";
	        cout << "0. Kembali ke Menu Utama\n";
	        cout << "=======================================\n";
	        cout << "Pilih nomor item yang akan diedit: ";
	        cin >> pilihan;
	        
	        if (pilihan == 0) return;
	        
	        if (pilihan < 1 || pilihan >= no) {
	            cout << "\n[!] Pilihan tidak valid!\n";
	            cout << "\nTekan Enter untuk melanjutkan...";
	            cin.ignore();
	            cin.get();
	            continue;
	        }
	        
	        // Cari item yang akan diedit
	        KeranjangItem* item = keranjangHead;
	        int currentNo = 1;
	        while (item != nullptr && currentNo < pilihan) {
	            item = item->next;
	            currentNo++;
	        }
	        
	        if (item != nullptr) {
	            // Cek stok tersedia
	            ifstream file("menu.txt");
	            int stokTersedia = 0;
	            if (file.is_open()) {
	                int id, harga, stok;
	                string nama;
	                while (file >> id) {
	                    file.ignore();
	                    getline(file, nama);
	                    file >> harga >> stok;
	                    if (id == item->menuID) {
	                        stokTersedia = stok;
	                        break;
	                    }
	                }
	                file.close();
	            }
	            
	            cout << "\nItem: " << item->namaMenu << endl;
	            cout << "Stok tersedia: " << stokTersedia << endl;
	            cout << "Jumlah saat ini: " << item->jumlah << endl;
	            
	            int jumlahBaru;
	            cout << "Masukkan jumlah baru: ";
	            cin >> jumlahBaru;
	            
	            if (jumlahBaru <= 0) {
	                // Jika jumlah 0 atau negatif, hapus item
	                cout << "\n[!] Jumlah 0, menghapus item dari keranjang...\n";
	                hapusDariKeranjang(); // Panggil fungsi hapus
	            } else if (jumlahBaru > stokTersedia) {
	                cout << "\n[!] Stok tidak mencukupi! Stok tersedia: " << stokTersedia << endl;
	            } else {
	                item->jumlah = jumlahBaru;
	                item->subtotal = item->hargaSatuan * jumlahBaru;
	                cout << "\n[^^] Jumlah " << item->namaMenu << " diupdate!\n";
	                cout << "Jumlah baru: " << item->jumlah << endl;
	                cout << "Subtotal baru: Rp " << item->subtotal << endl;
	            }
	        }
	        
	        // Tanya apakah ingin edit lagi
	        char editLagi;
	        cout << "\nApakah ingin mengedit item lain? (y/n): ";
	        cin >> editLagi;
	        
	        if (editLagi != 'y' && editLagi != 'Y') {
	            break;
	        }
	        
	    } while (true);
	}
    
	void tampilkanKeranjang() {
        if (keranjangHead == nullptr) {
            cout << "\n[!] Keranjang belanja kosong.\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "          KERANJANG BELANJA\n";
        cout << "=======================================\n";
        cout << "No  Menu\t\tJml  Harga  Subtotal\n";
        cout << "---------------------------------------\n";
        
        KeranjangItem* temp = keranjangHead;
        int no = 1;
        int totalHarga = 0;
        
        while (temp != nullptr) {
            cout << no++ << ".  " << temp->namaMenu;
            if (temp->namaMenu.length() < 8) cout << "\t";
            cout << "\t" << temp->jumlah << "   ";
            cout << temp->hargaSatuan << "   ";
            cout << temp->subtotal << endl;
            totalHarga += temp->subtotal;
            temp = temp->next;
        }
        
        cout << "---------------------------------------\n";
        cout << "Total Harga: Rp " << totalHarga << endl;
        cout << "Jumlah Item: " << jumlahItemKeranjang << endl;
        cout << "=======================================\n";
    }
    
    void hapusKeranjang() {
        KeranjangItem* temp = keranjangHead;
        while (temp != nullptr) {
            KeranjangItem* next = temp->next;
            delete temp;
            temp = next;
        }
        keranjangHead = nullptr;
        jumlahItemKeranjang = 0;
    }
     
    // Proses checkout
    void prosesCheckout() {
        if (keranjangHead == nullptr) {
            cout << "\n[!] Keranjang belanja kosong.\n";
            return;
        }
        
        tampilkanKeranjang();
        
        // Hitung total
        int totalHarga = 0;
        KeranjangItem* temp = keranjangHead;
        while (temp != nullptr) {
            totalHarga += temp->subtotal;
            temp = temp->next;
        }
        
        // Hitung ongkir
        int ongkir = (totalHarga > 50000) ? 0 : 15000;
        int totalBayar = totalHarga + ongkir;
        
        cout << "\n=======================================\n";
        cout << "          RINCIAN PEMBAYARAN\n";
        cout << "=======================================\n";
        cout << "Total Harga Barang : Rp " << totalHarga << endl;
        cout << "Biaya Pengiriman   : Rp " << ongkir;
        if (ongkir == 0) cout << " (GRATIS ONGKIR!)";
        cout << endl;
        cout << "---------------------------------------\n";
        cout << "TOTAL PEMBAYARAN   : Rp " << totalBayar << endl;
        cout << "=======================================\n";
        
        // Konfirmasi pembayaran
        char konfirmasi;
        cout << "\nApakah Anda ingin melanjutkan pembayaran? (y/n): ";
        cin >> konfirmasi;
        
        if (konfirmasi == 'y' || konfirmasi == 'Y') {
            // Update stok
            updateStokMenu();
            
            // Simpan transaksi
            simpanTransaksi(totalHarga, ongkir, totalBayar);
            
            // Kosongkan keranjang
            hapusKeranjang();
            
            cout << "\n[?] Terima kasih telah berbelanja!\n";
            cout << "Pesanan Anda akan diproses segera.\n";
        } else {
            cout << "\n[!] Checkout dibatalkan.\n";
        }
    }
    
    // Tampilkan riwayat transaksi
    void lihatRiwayatTransaksi() {
        string transaksiFile = "transaksi_" + username + ".txt";
        ifstream file(transaksiFile);
        
        if (!file.is_open()) {
            cout << "\n[!] Belum ada riwayat transaksi.\n";
            return;
        }
        
        cout << "\n=======================================\n";
        cout << "          RIWAYAT TRANSAKSI\n";
        cout << "=======================================\n";
        
        string idTransaksi, tanggal, status;
        int totalHarga, ongkir, totalBayar;
        int count = 0;
        
        while (getline(file, idTransaksi)) {
            if (idTransaksi.empty()) continue;
            
            getline(file, tanggal);
            file >> totalHarga >> ongkir >> totalBayar;
            file.ignore();
            getline(file, status);
            
            cout << "\nID Transaksi : " << idTransaksi << endl;
            cout << "Tanggal      : " << tanggal << endl;
            cout << "Total Harga  : Rp " << totalHarga << endl;
            cout << "Ongkir       : Rp " << ongkir;
            if (ongkir == 0) cout << " (GRATIS)";
            cout << endl;
            cout << "Total Bayar  : Rp " << totalBayar << endl;
            cout << "Status       : " << status << endl;
            
            // Baca detail items
            string line;
            cout << "Detail Pesanan:\n";
            while (getline(file, line) && line != "---") {
                cout << "  - " << line << endl;
            }
            
            count++;
            cout << "---------------------------------------\n";
        }
        
        if (count == 0) {
            cout << "[!] Belum ada riwayat transaksi.\n";
        } else {
            cout << "Total transaksi: " << count << endl;
        }
        cout << "=======================================\n";
        
        file.close();
    }
    
    // ==================== MENU DATA KTP UNTUK PEMBELI ====================
	void kelolaDataKTPPembeli() {
	    DataManager dataManager;
	    int pilihan;
	    
	    do {
	        system("cls");
	        cout << "\n=======================================\n";
	        cout << "         KELOLA DATA KTP - " << username << endl;
	        cout << "=======================================\n";
	        
	        // Cek apakah sudah ada data KTP
	        DataKTP ktp = dataManager.muatDataKTP(username);
	        dataManager.tampilkanDataKTP(ktp);
	        
	        cout << "\nPilihan:\n";
	        cout << "1. Registrasi/Edit Data KTP\n";
	        cout << "2. Kembali ke Menu Pembeli\n";
	        cout << "=======================================\n";
	        cout << "Pilihan: ";
	        cin >> pilihan;
	        
	        if (pilihan == 1) {
	            // Input data KTP
	            cout << "\n=======================================\n";
	            cout << "        INPUT DATA KTP\n";
	            cout << "=======================================\n";
	            
	            cin.ignore();
	            cout << "NIK (16 digit): ";
	            getline(cin, ktp.nik);
	            
	            cout << "Nama Lengkap: ";
	            getline(cin, ktp.nama);
	            
	            cout << "Tempat Lahir: ";
	            getline(cin, ktp.tempatLahir);
	            
	            cout << "Tanggal Lahir (DD-MM-YYYY): ";
	            getline(cin, ktp.tanggalLahir);
	            
	            cout << "Jenis Kelamin (L/P): ";
	            getline(cin, ktp.jenisKelamin);
	            
	            cout << "Alamat (sesuai KTP): ";
	            getline(cin, ktp.alamatKTP);
	            
	            cout << "Agama: ";
	            getline(cin, ktp.agama);
	            
	            cout << "Status Perkawinan: ";
	            getline(cin, ktp.statusPerkawinan);
	            
	            cout << "Pekerjaan: ";
	            getline(cin, ktp.pekerjaan);
	            
	            cout << "Kewarganegaraan: ";
	            getline(cin, ktp.kewarganegaraan);
	            
	            cout << "Berlaku Hingga (DD-MM-YYYY): ";
	            getline(cin, ktp.berlakuHingga);
	            
	            ktp.username = username;
	            dataManager.simpanDataKTP(ktp);
	        }
	        else if (pilihan == 2) {
	            return;
	        }
	        else {
	            cout << "\n[!] Pilihan tidak valid!\n";
	        }
	        
	        cout << "\nTekan Enter untuk melanjutkan...";
	        cin.ignore();
	        cin.get();
	        
	    } while(true);
	}
	
	// ==================== AVL TREE SEDERHANA UNTUK RATING RESTO ====================
	
	// Struktur node AVL
	struct AVLNode {
	    int rating;      // Rating restoran 1-5
	    int height;      // Tinggi node
	    AVLNode* left;
	    AVLNode* right;
	    
	    AVLNode(int r) : rating(r), height(1), left(nullptr), right(nullptr) {}
	};
	
	// AVL Tree Sederhana
	class AVLRating {
	private:
	    AVLNode* root;
	    int nodeCount;
	    
	    // Helper functions
	    int height(AVLNode* node) {
	        return node ? node->height : 0;
	    }
	    
	    int max(int a, int b) {
	        return (a > b) ? a : b;
	    }
	    
	    int getBalance(AVLNode* node) {
	        return node ? height(node->left) - height(node->right) : 0;
	    }
	    
	    // Right rotate
	    AVLNode* rightRotate(AVLNode* y) {
	        AVLNode* x = y->left;
	        AVLNode* T2 = x->right;
	        
	        x->right = y;
	        y->left = T2;
	        
	        y->height = max(height(y->left), height(y->right)) + 1;
	        x->height = max(height(x->left), height(x->right)) + 1;
	        
	        return x;
	    }
	    
	    // Left rotate
	    AVLNode* leftRotate(AVLNode* x) {
	        AVLNode* y = x->right;
	        AVLNode* T2 = y->left;
	        
	        y->left = x;
	        x->right = T2;
	        
	        x->height = max(height(x->left), height(x->right)) + 1;
	        y->height = max(height(y->left), height(y->right)) + 1;
	        
	        return y;
	    }
	    
	    // Insert rating ke AVL Tree
	    AVLNode* insert(AVLNode* node, int rating) {
	        if (node == nullptr) {
	            nodeCount++;
	            return new AVLNode(rating);
	        }
	        
	        if (rating < node->rating) {
	            node->left = insert(node->left, rating);
	        } else if (rating > node->rating) {
	            node->right = insert(node->right, rating);
	        } else {
	            // Rating sudah ada, bisa ditambahkan di kanan
	            node->right = insert(node->right, rating);
	        }
	        
	        // Update height
	        node->height = 1 + max(height(node->left), height(node->right));
	        
	        // Cek balance factor
	        int balance = getBalance(node);
	        
	        // 4 kasus rotasi
	        // Left Left
	        if (balance > 1 && rating < node->left->rating) {
	            return rightRotate(node);
	        }
	        
	        // Right Right
	        if (balance < -1 && rating > node->right->rating) {
	            return leftRotate(node);
	        }
	        
	        // Left Right
	        if (balance > 1 && rating > node->left->rating) {
	            node->left = leftRotate(node->left);
	            return rightRotate(node);
	        }
	        
	        // Right Left
	        if (balance < -1 && rating < node->right->rating) {
	            node->right = rightRotate(node->right);
	            return leftRotate(node);
	        }
	        
	        return node;
	    }
	    
	    // Tampilkan tree secara visual
	    void printTree(AVLNode* node, int space = 0, int count = 10) {
	        if (node == nullptr) return;
	        
	        space += count;
	        
	        // Print kanan dulu
	        printTree(node->right, space);
	        
	        // Print node saat ini
	        cout << endl;
	        for (int i = count; i < space; i++) cout << " ";
	        cout << node->rating << " (h:" << node->height << ")";
	        
	        // Print kiri
	        printTree(node->left, space);
	    }
	    
	    // In-order traversal (rating terendah ke tertinggi)
	    void inOrder(AVLNode* node) {
	        if (node == nullptr) return;
	        inOrder(node->left);
	        cout << node->rating << " ";
	        inOrder(node->right);
	    }
	    
	    // Pre-order traversal
	    void preOrder(AVLNode* node) {
	        if (node == nullptr) return;
	        cout << node->rating << " ";
	        preOrder(node->left);
	        preOrder(node->right);
	    }
	
	public:
	    AVLRating() : root(nullptr), nodeCount(0) {}
	    
	    // Tambah rating
	    void tambahRating() {
	        int rating;
	        cout << "\nMasukkan rating restoran (1-5): ";
	        cin >> rating;
	        
	        if (rating < 1 || rating > 5) {
	            cout << "\n[!] Rating harus 1-5\n";
	            return;
	        }
	        
	        root = insert(root, rating);
	        cout << "\n[?] Rating " << rating << " ditambahkan ke AVL Tree\n";
	        cout << "Total node: " << nodeCount << endl;
	    }
	    
	    // Tampilkan tree
	    void tampilkanPohon() {
	        cout << "\n------------------------------\n";
	        cout << "     STRUKTUR AVL TREE\n";
	        cout << "------------------------------\n";
	        
	        if (root == nullptr) {
	            cout << "[!] Tree kosong\n";
	            return;
	        }
	        
	        cout << "Visualisasi Tree:\n";
	        cout << "-----------------\n";
	        printTree(root);
	        cout << "\n\n";
	        
	        cout << "Info Tree:\n";
	        cout << "• Root: " << root->rating << endl;
	        cout << "• Tinggi root: " << root->height << endl;
	        cout << "• Balance factor root: " << getBalance(root) << endl;
	        cout << "• Total node: " << nodeCount << endl;
	        
	        cout << "\nTraversal:\n";
	        cout << "• In-order (terurut): ";
	        inOrder(root);
	        cout << "\n• Pre-order: ";
	        preOrder(root);
	        cout << endl;
	    }
	    
	    // Tambah beberapa rating sekaligus
	    void tambahBanyakRating() {
	        cout << "\n------------------------------\n";
	        cout << "   TAMBAH BANYAK RATING\n";
	        cout << "------------------------------\n";
	        
	        int n;
	        cout << "Berapa rating yang akan ditambahkan? ";
	        cin >> n;
	        
	        cout << "Masukkan " << n << " rating (1-5), pisahkan dengan spasi:\n";
	        for (int i = 0; i < n; i++) {
	            int rating;
	            cin >> rating;
	            if (rating >= 1 && rating <= 5) {
	                root = insert(root, rating);
	                cout << rating << " ";
	            }
	        }
	        
	        cout << "\n\n[?] " << n << " rating ditambahkan\n";
	        cout << "Total node: " << nodeCount << endl;
	    }
	    
	    // Cek apakah tree seimbang
	    void cekKeseimbangan() {
	        cout << "\n------------------------------\n";
	        cout << "     CEK KESEIMBANGAN AVL\n";
	        cout << "------------------------------\n";
	        
	        if (root == nullptr) {
	            cout << "[!] Tree kosong\n";
	            return;
	        }
	        
	        bool seimbang = true;
	        cout << "Balance factor setiap node:\n";
	        cekBalanceRecursive(root, seimbang);
	        
	        if (seimbang) {
	            cout << "\n[?] AVL Tree SEIMBANG sempurna!\n";
	        } else {
	            cout << "\n[!] Tree tidak seimbang\n";
	        }
	    }
	    
	    void cekBalanceRecursive(AVLNode* node, bool& seimbang) {
	        if (node == nullptr) return;
	        
	        int balance = getBalance(node);
	        cout << "Node " << node->rating << ": balance = " << balance;
	        
	        if (balance < -1 || balance > 1) {
	            cout << " ?? TIDAK SEIMBANG!";
	            seimbang = false;
	        }
	        cout << endl;
	        
	        cekBalanceRecursive(node->left, seimbang);
	        cekBalanceRecursive(node->right, seimbang);
	    }
	    
	    // Menu sederhana
	    void menuAVLSederhana() {
	        int pilihan;
	        
	        do {
	            system("cls");
	            cout << "\n------------------------------\n";
	            cout << "     AVL TREE - RATING RESTO\n";
	            cout << "------------------------------\n";
	            cout << "Total node: " << nodeCount << endl;
	            cout << "------------------------------\n";
	            cout << "1. Tambah 1 Rating\n";
	            cout << "2. Tambah Banyak Rating\n";
	            cout << "3. Lihat Struktur Pohon\n";
	            cout << "4. Cek Keseimbangan AVL\n";
	            cout << "5. Reset Tree\n";
	            cout << "6. Kembali\n";
	            cout << "------------------------------\n";
	            cout << "Pilihan: ";
	            cin >> pilihan;
	            
	            switch(pilihan) {
	                case 1:
	                    tambahRating();
	                    break;
	                case 2:
	                    tambahBanyakRating();
	                    break;
	                case 3:
	                    tampilkanPohon();
	                    break;
	                case 4:
	                    cekKeseimbangan();
	                    break;
	                case 5:
	                    root = nullptr;
	                    nodeCount = 0;
	                    cout << "\n[?] Tree direset\n";
	                    break;
	                case 6:
	                    cout << "\n[?] Kembali...\n";
	                    return;
	                default:
	                    cout << "\n[!] Pilihan salah\n";
	            }
	            
	            if (pilihan != 6) {
	                cout << "\nTekan Enter...";
	                cin.ignore();
	                cin.get();
	            }
	            
	        } while(true);
	    }
	};
    
	// Menu utama pembeli
    void mainMenu() {
        int choice;
        
        do {
            system("cls");
            cout << "\n=======================================\n";
            cout << "     MENU PEMBELI - " << username << endl;
            cout << "=======================================\n";
            cout << "1. Kelola Profil\n";
            cout << "2. Kelola Data KTP Pembeli\n";
            cout << "3. Lihat Menu Makanan\n";
            cout << "4. Tambah ke Keranjang\n";
            cout << "5. Lihat Keranjang\n";
            cout << "6. Edit Jumlah Keranjang\n";
	        cout << "7. Hapus dari Keranjang\n";
	        cout << "8. Checkout\n";
	        cout << "9. Riwayat Transaksi\n";
	        cout << "10. Rating Makanan (AVL Tree)\n";
	        cout << "11. Logout\n";
            cout << "=======================================\n";
            cout << "Pilihan: ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                    kelolaProfil();
                    break;
                case 2:
                	kelolaDataKTPPembeli();
                	break;
                case 3:
                    lihatMenu();
                    break;
                case 4:
                    tambahKeKeranjangMenu();
                    break;
                case 5:
	                tampilkanKeranjang();
	                break;
	            case 6:
	                editJumlahKeranjang();  
	                break;
	            case 7:
	                hapusDariKeranjang();
	                break;
	            case 8:
	                prosesCheckout();
	                break;
	            case 9:
	                lihatRiwayatTransaksi();
	                break;
	            case 10:
	            	{
	            		AVLRating ar;
	            		ar.menuAVLSederhana();
					}
	            	break;
                case 11:
                    cout << "\n[^^] Logout berhasil!\n";
                    return;
                default:
                    cout << "\n[!] Pilihan tidak valid!\n";
            }
            
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            
        } while(true);
    }
};


#endif
