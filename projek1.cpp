#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
using namespace std;

// Fungsi
void inputData(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int &jumlahMahasiswa);
void nilaiAkhir(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa);
double dataMahasiswa(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa);
void cariMahasiswa(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa);
bool sortingData();

// Sub Fungsi
void sortingNama();
void sortingNPM();
void sortingNilaiAkhir();

// Funsi Tambahan
bool hurufDanSpasi(string teks);

int main() {
    // Kamus Data
    string nama[5];
    int npm[5];
    double nilai[5][3];    
    double akhir[5];
    int jumlahMahasiswa = 0;
    bool ulang = true;
    int opsi;

    // Tahap
    do {
        cout << "===== Menu Program Nilai Mahasiswa =====" << endl;
        cout << "1. Input Data Mahasiswa" << endl;
        cout << "2. Nilai Akhir Mahasiswa" << endl;
        cout << "3. Tampilkan Data Mahasiswa" << endl;
        cout << "4. Cari Data Mahasiswa" << endl;
        cout << "5. Keluar" << endl;
        cout << "========== Pilih Menu (1-5) ==========" << endl;

        cout << "Pilihan Anda : ";
        cin >> opsi;

        cout << endl;

        if(opsi == 1) {
            opsi = 1;
        } else if (opsi == 2) {
            opsi = 2;
        } else if (opsi == 3) {
            opsi = 3;
        } else if (opsi == 4) {
            opsi = 4;
        } else if (opsi == 5) {
            opsi = 5;
            ulang = false;
        } else {
            ulang = true;
        }

        switch (opsi) {
            case 1 :
                inputData(nama, npm, nilai, akhir, jumlahMahasiswa);
                break;

            case 2 :
                nilaiAkhir(nama, npm, nilai, akhir, jumlahMahasiswa);
                break;

            case 3 :
                dataMahasiswa(nama, npm, nilai, akhir, jumlahMahasiswa);
                break;

            case 4 :
                cariMahasiswa(nama, npm, nilai, akhir, jumlahMahasiswa);
                break;

            case 5 :
                cout << "Terima Kasih!" << endl;
                break;

            default :
                cout << "Pilihan tidak valid. Silakan coba lagi." << endl; 
                cout << endl;    
                break;
        }
    } while (ulang == true);

    return 0;
}

void inputData(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int &jumlahMahasiswa) {
    // Kamus Data
    char pilihan;
    int i, j;
    bool ulang = true;

    // Tahap
    cout << "===== Input Data Mahasiswa =====" << endl;
    do {
        if(jumlahMahasiswa >= 5) {
            cout << "Data mahasiswa sudah penuh." << endl;
            break;
        }

        i = jumlahMahasiswa;
        
        cout << "Nama : ";
        cin >> nama[i];
        cout << "NPM : ";
        cin >> npm[i];

        for(j = 0; j < 3; j++) {
            if (j == 0) {
                cout << "Nilai Tugas : ";
            } else if (j == 1) {
                cout << "Nilai UTS : ";
            } else {
                cout << "Nilai UAS: ";
            }

            do {
                // Inputan angka dengan validasi
                cin >> nilai[i][j];
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Input harus angka. Masukkan ulang: ";
                } else if (nilai[i][j] < 0 || nilai[i][j] > 100) { 
                    cout << "\nNilai tidak valid. Masukkan nilai antara 0-100!\n";
                    j--;
                } else {
                    break;
                }
            } while (true);
            
        }
        
        jumlahMahasiswa++;

        dataMahasiswa(nama, npm, nilai, akhir, jumlahMahasiswa);

        cout << endl;
        cout << "Apakah Anda ingin menambah data mahasiswa lagi? (y/n): ";
        cin >> pilihan;
        ulang = (pilihan == 'y' || pilihan == 'Y');
        cout << "==================================" << endl;
        cout << endl;
    } while (ulang);
}

void nilaiAkhir(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa) {
    // Kamus Data
    int i;
    char pilihan;
    bool ulang = true;
    int cariNPM;

    // Tahap
    do {
        cout << "====== Nilai Akhir Mahasiswa ======" << endl;
        cout << "Cari NPM Mahasiswa : ";
        cin >> cariNPM;
        cout << endl;

        if (jumlahMahasiswa == 0) {
            cout << "Data mahasiswa masih kosong." << endl;
            cout << endl;
            return;
        } else {
            for(i = 0; i < jumlahMahasiswa; i++) {
                if(npm[i] == cariNPM) {
                    akhir[i] = 
                        ((0.3 * nilai[i][0]) + 
                        (0.35 * nilai[i][1]) + 
                        (0.35 * nilai[i][2]) / 3);
                    cout << "nilai akhir mahasiswa ke-" << (i + 1) << " adalah: " << fixed << setprecision(2) << akhir[i] << endl;
                }
            }
        }
        

        cout << endl;
        cout << "Apakah Anda ingin mencari nilai akhir mahasiswa lagi? (y/n): ";
        cin >> pilihan;
        ulang = (pilihan == 'y' || pilihan == 'Y');
        cout << endl;

    } while (ulang);
}

double dataMahasiswa(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa) {
    // Kamus Data
    int i, j;

    // Tahap
    if(jumlahMahasiswa == 0) {
        cout << "Data mahasiswa masih kosong." << endl;
        cout << endl;
        return 0;
    } else {
        cout << "========================= Data Mahasiswa ===========================" << endl;
        cout << "| No |     Nama     |      NPM     |   Tugas   |   UTS   |   UAS   |" << endl;
        cout << "====================================================================" << endl;

        for(i = 0; i < jumlahMahasiswa; i++) {
            cout << "| " << setw(1) << (i + 1) << setw(2) << " ";
            cout << "| " << setw(9) << nama[i] << setw(4) << " ";
            cout << "| " << setw(7) << npm[i] << setw(6) << " ";
            for(j = 0; j < 3; j++) {
                if(j == 0) {
                    cout << "| " << setw(6) << nilai[i][j] << setw(4) << " ";
                } else {
                    cout << "| " << setw(5) << nilai[i][j] << setw(3) << " ";
                }
            }
            cout << "|" << endl;
            cout << "--------------------------------------------------------------------" << endl;
        }
    }
    
    cout << "====================================================================" << endl;
    cout << endl;

    // Opsi tidak muncul jika mahasiswa kurang dari 2
    if(jumlahMahasiswa < 2) {
        cout << "Jumlah data mahasiswa kurang untuk diurutkan." << endl;
        return 0;
    } else {
        bool lanjut = sortingData();
        if (!lanjut) {
            return 0;
        }
    }
    cout << endl;

}

void cariMahasiswa(string nama[5], int npm[5], double nilai[5][3], double akhir[5], int jumlahMahasiswa) {
    // Kamus Data
    int cariNPM;
    int i;
    bool ditemukan = false;

    // Tahap
    cout << "Masukkan NPM yang ingin dicari: ";
    cin >> cariNPM;

    for(i = 0; i < jumlahMahasiswa; i++) {
        if(npm[i] == cariNPM) {
            cout << "Data Mahasiswa Ditemukan:" << endl;
            cout << "Nama: " << nama[i] << endl;
            cout << "NPM: " << npm[i] << endl;
            cout << "Nilai Tugas: " << nilai[i][0] << endl;
            cout << "Nilai UTS: " << nilai[i][1] << endl;
            cout << "Nilai UAS: " << nilai[i][2] << endl;
            cout << "Nilai Akhir: " << fixed << setprecision(2) << akhir[i] << endl;
            ditemukan = true;
            break;
        }
    }

    if(!ditemukan) {
        cout << "Data Mahasiswa dengan NPM " << cariNPM << " tidak ditemukan." << endl;
    }
    
}

bool sortingData() {
    // Kamus Data
    int i, j, opsi;
    char pilihan;
    bool ulang = true;

    // Tahap
    do {
        cout << "====== Sorting Data ======" << endl;
        cout << "1. Berdasarkan Nama" << endl;
        cout << "2. Berdasarkan NPM" << endl;
        cout << "3. Berdasarkan Nilai Akhir" << endl;
        cout << "4. Keluar" << endl;
        cout << "========== Pilih Menu (1-4) ==========" << endl;

        cout << "Pilihan Anda : ";
        cin >> opsi;
        cout << endl;

        switch (opsi) {
            case 1:
                sortingNama();
                break;

            case 2 :
                sortingNPM();
                break;

            case 3 :
                sortingNilaiAkhir();
                break;
            
            default:
                return false;
                break;
        }

        if(!ulang) {
            break;
        }

        cout << endl;
        cout << "Apakah Anda ingin mengurutkan data mahasiswa lagi? (y/n): ";
        cin >> pilihan;
        ulang = (pilihan == 'y' || pilihan == 'Y');
        cout << endl;
    } while (ulang);
}

// Sub Fungsi
void sortingNama() {

}

void sortingNPM() {

}

void sortingNilaiAkhir() {

}

// Fungsi Validasi
bool hurufDanSpasi(string teks) {
    for (char c : teks) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

bool hanyaAngka(string teks) {
    for (char c : teks) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}