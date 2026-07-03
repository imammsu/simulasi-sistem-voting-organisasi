#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

vector<string> organisasi;           
vector<vector<string>> calon;        
vector<vector<int>> suara;           

void inputData() {
    int jumlahOrganisasi;
    string tempInput;

    while (true) {
        cout << "\nMasukkan jumlah Organisasi yang ingin didaftarkan: ";
        cin >> tempInput;

        bool valid = true;
        for (char c : tempInput) {
            if (!isdigit(c)) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "(!) Input tidak valid! Harap masukkan angka murni.\n";
            continue;
        }

        jumlahOrganisasi = stoi(tempInput);

        if (jumlahOrganisasi <= 0) {
            cout << "(!) Input tidak valid! Harap masukkan angka > 0.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            break; 
        }
    }

    for (int i = 0; i < jumlahOrganisasi; i++) {
        string namaOrg;
        int jumCalon;
        string tempJmlCalon;

        cout << "\n--- Data Organisasi ke-" << (i + 1) << " ---\n";
        cout << "Nama Organisasi: ";
        getline(cin, namaOrg);
        organisasi.push_back(namaOrg);

        while (true) {
            cout << "Jumlah Calon untuk " << namaOrg << ": ";
            cin >> tempJmlCalon;

            bool validCalon = true;
            for (char c : tempJmlCalon) {
                if (!isdigit(c)) {
                    validCalon = false;
                    break;
                }
            }

            if (!validCalon) {
                cout << "(!) Input tidak valid! Harap masukkan angka murni.\n";
                continue;
            }

            jumCalon = stoi(tempJmlCalon);

            if (jumCalon <= 0) {
                cout << "(!) Input tidak valid! Harap masukkan angka > 0.\n";
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                break; 
            }
        }

        vector<string> tempCalon;
        vector<int> tempSuara;

        for (int j = 0; j < jumCalon; j++) {
            string namaKandidat;
            cout << "  - Nama Calon ke-" << (j + 1) << ": ";
            getline(cin, namaKandidat);
            
            tempCalon.push_back(namaKandidat);
            tempSuara.push_back(0); 
        }

        calon.push_back(tempCalon);
        suara.push_back(tempSuara);
        
        cout << "-> Data " << namaOrg << " berhasil disimpan.\n";
    }
}

void inputSuara() {
    string tempInput;
    int pilOrg, pilCalon;

    cout << "\n=== MENU VOTING ===\n";
    for (size_t i = 0; i < organisasi.size(); i++) {
        cout << i + 1 << ". " << organisasi[i] << endl;
    }
    
    cout << "Pilih Organisasi (Nomor): ";
    cin >> tempInput;

    bool valid = true;
    for (char c : tempInput) {
        if (!isdigit(c)) { valid = false; break; }
    }

    if (!valid) {
        cout << "(!) Input tidak valid! Masukkan angka organisasi.\n";
        return;
    }

    pilOrg = stoi(tempInput);

    if (pilOrg < 1 || pilOrg > organisasi.size()) {
        cout << "(!) Organisasi tidak ditemukan!\n";
        return;
    }

    int idxOrg = pilOrg - 1; 

    cout << "\nDaftar Calon di " << organisasi[idxOrg] << ":\n";
    for (size_t j = 0; j < calon[idxOrg].size(); j++) {
        cout << "  " << j + 1 << ". " << calon[idxOrg][j] << endl;
    }

    cout << "Pilih Calon (Nomor): ";
    cin >> tempInput;

    valid = true;
    for (char c : tempInput) {
        if (!isdigit(c)) { valid = false; break; }
    }

    if (!valid) {
        cout << "(!) Input tidak valid! Masukkan angka calon.\n";
        return;
    }

    pilCalon = stoi(tempInput);

    if (pilCalon < 1 || pilCalon > calon[idxOrg].size()) {
        cout << "(!) Pilihan calon tidak valid!\n";
        return;
    }

    suara[idxOrg][pilCalon - 1]++;
    cout << "-> Terima kasih, suara Anda telah direkam!\n";
}

void bubbleSort(int idxOrg) {
    int n = suara[idxOrg].size();
    bool swapped;

    for (int i = 0; i < n - 1; i++) {
        swapped = false;

        for (int j = 0; j < n - i - 1; j++) {

            if (suara[idxOrg][j] < suara[idxOrg][j + 1]) {

                int tempSuara = suara[idxOrg][j];
                suara[idxOrg][j] = suara[idxOrg][j + 1];
                suara[idxOrg][j + 1] = tempSuara;

                string tempNama = calon[idxOrg][j];
                calon[idxOrg][j] = calon[idxOrg][j + 1];
                calon[idxOrg][j + 1] = tempNama;

                swapped = true;
            }
        }

        if (!swapped) break;
    }
}

void tampilkanHasil() {
    cout << "\n=== HASIL PEMILIHAN (URUT SUARA TERTINGGI) ===\n";

    for (size_t i = 0; i < organisasi.size(); i++) {

        bubbleSort(i);

        cout << "Organisasi: " << organisasi[i] << endl;

        for (size_t j = 0; j < calon[i].size(); j++) {
            cout << "  [" << suara[i][j] << " suara] " << calon[i][j] << endl;
        }

        cout << ">> Pemenang: " << calon[i][0]
             << " (" << suara[i][0] << " suara)\n";

        cout << "---------------------------------\n";
    }
}

void searchCalon() {
    string keyword;
    bool found = false;
    
    cout << "\n=== CARI CALON ===\n";
    cout << "Masukkan nama calon yang dicari: ";
    cin.ignore();
    getline(cin, keyword);

    for (size_t i = 0; i < organisasi.size(); i++) {
        for (size_t j = 0; j < calon[i].size(); j++) {
            if (calon[i][j] == keyword) {
                cout << "DITEMUKAN!\n";
                cout << "Nama       : " << calon[i][j] << endl;
                cout << "Organisasi : " << organisasi[i] << endl;
                cout << "Perolehan  : " << suara[i][j] << " suara" << endl;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "(!) Calon dengan nama '" << keyword << "' tidak ditemukan.\n";
    }
}

int main() {
    int pilihMenu;
    string tempInput;

    do {
        cout << "\n#############################\n";
        cout << "#      E-VOTING SYSTEM      #\n";
        cout << "#############################\n";
        cout << "1. Input Data (Organisasi & Calon)\n";
        cout << "2. Input Suara\n";
        cout << "3. Tampilkan Hasil\n";
        cout << "4. Cari Calon\n";
        cout << "5. Keluar\n";
        cout << "Pilihan Anda [1-5]: ";
        cin >> tempInput;

        bool valid = true;
        for (char c : tempInput) {
            if (!isdigit(c)) { valid = false; break; }
        }

        if (!valid) {
            cout << "(!) Input tidak valid! Masukkan angka 1-5.\n";
            continue;
        }

        pilihMenu = stoi(tempInput);

        if (pilihMenu < 1 || pilihMenu > 5) {
        cout << "(!) Pilihan menu tidak tersedia (1-5).\n";
        continue;
        }

        if ((pilihMenu >= 2 && pilihMenu <= 4) && organisasi.empty()) {
            cout << "(!) DATA MASIH KOSONG. Silakan pilih menu 1 terlebih dahulu.\n";
            continue;
        }


        switch (pilihMenu) {
            case 1:
                inputData();
                break;
            case 2:
                inputSuara();
                break;
            case 3:
                tampilkanHasil();
                break;
            case 4:
                searchCalon();
                break;
            case 5:
                cout << "Program Selesai. Terima kasih!\n";
                break;
            default:
                cout << "(!) Pilihan menu tidak tersedia (1-5).\n";
        }

    } while (pilihMenu != 5);

    return 0;
}