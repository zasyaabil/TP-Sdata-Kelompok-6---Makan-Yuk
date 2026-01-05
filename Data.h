#ifndef DATA_H
#define DATA_H

#include <string>
#include <fstream>
#include <iostream>
using namespace std;

// ==================== DATA KTP STRUCTURE ====================
struct DataKTP {
    string username;
    string nik;
    string nama;
    string tempatLahir;
    string tanggalLahir;
    string jenisKelamin;
    string alamatKTP;
    string agama;
    string statusPerkawinan;
    string pekerjaan;
    string kewarganegaraan;
    string berlakuHingga;
};

// ==================== DATA MANAGER CLASS ====================
class DataManager {
private:
    const string ktpFile = "data_ktp.txt";
    
public:
    DataManager() {}
    
    // Fungsi untuk menyimpan data KTP
    void simpanDataKTP(const DataKTP& ktp) {
        ofstream file(ktpFile, ios::app);
        if (!file.is_open()) {
            cout << "\n[!] Gagal membuka file data KTP\n";
            return;
        }
        
        file << ktp.username << endl;
        file << ktp.nik << endl;
        file << ktp.nama << endl;
        file << ktp.tempatLahir << endl;
        file << ktp.tanggalLahir << endl;
        file << ktp.jenisKelamin << endl;
        file << ktp.alamatKTP << endl;
        file << ktp.agama << endl;
        file << ktp.statusPerkawinan << endl;
        file << ktp.pekerjaan << endl;
        file << ktp.kewarganegaraan << endl;
        file << ktp.berlakuHingga << endl;
        file << "---" << endl; // Separator antar data
        
        file.close();
        cout << "\n[^^] Data KTP berhasil disimpan!\n";
    }
    
    // Fungsi untuk memuat data KTP berdasarkan username
    DataKTP muatDataKTP(const string& username) {
        DataKTP ktp;
        ifstream file(ktpFile);
        
        if (!file.is_open()) {
            ktp.username = username;
            return ktp;
        }
        
        string currentUsername;
        while (getline(file, currentUsername)) {
            if (currentUsername == username) {
                ktp.username = currentUsername;
                getline(file, ktp.nik);
                getline(file, ktp.nama);
                getline(file, ktp.tempatLahir);
                getline(file, ktp.tanggalLahir);
                getline(file, ktp.jenisKelamin);
                getline(file, ktp.alamatKTP);
                getline(file, ktp.agama);
                getline(file, ktp.statusPerkawinan);
                getline(file, ktp.pekerjaan);
                getline(file, ktp.kewarganegaraan);
                getline(file, ktp.berlakuHingga);
                
                string separator;
                getline(file, separator); // Baca separator "---"
                
                file.close();
                return ktp;
            }
            
            // Lewati 12 baris berikutnya + separator jika bukan username yang dicari
            for (int i = 0; i < 12; i++) {
                string dummy;
                getline(file, dummy);
            }
            string separator;
            getline(file, separator);
        }
        
        file.close();
        ktp.username = username;
        return ktp;
    }
    
    // Fungsi untuk menampilkan data KTP
    void tampilkanDataKTP(const DataKTP& ktp) {
        cout << "\n=======================================\n";
        cout << "              DATA KTP\n";
        cout << "=======================================\n";
        
        if (ktp.nik.empty()) {
            cout << "[!] Data KTP belum terdaftar untuk user: " << ktp.username << endl;
            cout << "Silakan registrasi data KTP terlebih dahulu.\n";
        } else {
            cout << "Username          : " << ktp.username << endl;
            cout << "NIK               : " << ktp.nik << endl;
            cout << "Nama              : " << ktp.nama << endl;
            cout << "Tempat/Tgl Lahir  : " << ktp.tempatLahir << ", " << ktp.tanggalLahir << endl;
            cout << "Jenis Kelamin     : " << ktp.jenisKelamin << endl;
            cout << "Alamat (KTP)      : " << ktp.alamatKTP << endl;
            cout << "Agama             : " << ktp.agama << endl;
            cout << "Status Perkawinan : " << ktp.statusPerkawinan << endl;
            cout << "Pekerjaan         : " << ktp.pekerjaan << endl;
            cout << "Kewarganegaraan   : " << ktp.kewarganegaraan << endl;
            cout << "Berlaku Hingga    : " << ktp.berlakuHingga << endl;
        }
        cout << "=======================================\n";
    }
    
    // Fungsi untuk mengecek apakah data KTP sudah ada
    bool cekDataKTPAda(const string& username) {
        ifstream file(ktpFile);
        if (!file.is_open()) return false;
        
        string currentUsername;
        while (getline(file, currentUsername)) {
            if (currentUsername == username) {
                file.close();
                return true;
            }
            
            // Lewati data jika bukan username yang dicari
            for (int i = 0; i < 12; i++) {
                string dummy;
                getline(file, dummy);
            }
            string separator;
            getline(file, separator);
        }
        
        file.close();
        return false;
    }
};

#endif
