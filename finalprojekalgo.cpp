#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <vector>
#include <fstream>
#include <cstring>

using namespace std;
struct LayananSLL {
    string namaPerawatan;
    int tarif;
    LayananSLL* next;
};

struct PasienBST {
    int id; 
    string nama;
    string keluhan;
    string perawatan;
    int biaya;
    PasienBST* kiri; 
    PasienBST* kanan; 
};

struct PasienDLL {
    int id;
    string nama;
    string status; 
    PasienDLL* kiri;  
    PasienDLL* kanan; 
};

struct LogAksi {
    string tipeAksi; 
    int idPasien;
};

struct AkunPegawai {
    string username;
    string password;
};

AkunPegawai daftarAkun[2] = {{"admin", "gigi123"}, {"dokter", "gigi456"}};

PasienDLL* awalDLL = nullptr;  
PasienDLL* akhirDLL = nullptr; 

PasienBST* rootMaster = nullptr;   
LayananSLL* headLayanan = nullptr; 

queue<int> antrianKlinik;          
stack<LogAksi> riwayatAksi;        

int totalPasienHariIni = 0;

void tambahLayananSLL(LayananSLL* &head, string nama, int harga) {
    LayananSLL* newNode = new LayananSLL; 
    newNode->namaPerawatan = nama;
    newNode->tarif = harga;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    } else {
        LayananSLL* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void inisialisasiLayanan() {
    tambahLayananSLL(headLayanan, "Scaling Gigi", 150000);
    tambahLayananSLL(headLayanan, "Tambal Gigi", 200000);
    tambahLayananSLL(headLayanan, "Cabut Gigi", 250000);
    tambahLayananSLL(headLayanan, "Pemasangan Behel", 5000000);
}

void tampilkanMenuLayanan() {
    cout << "\n--- DAFTAR LAYANAN KLINIK GIGI ---\n";
    LayananSLL* temp = headLayanan;
    int no = 1;
    while (temp != nullptr) {
        cout << no++ << ". " << temp->namaPerawatan << " -> Rp " << temp->tarif << "\n";
        temp = temp->next;
    }
}

PasienBST* insertBST(PasienBST* root, int id, string nama, string keluhan, string perawatan, int biaya) {
    if (root == nullptr) {
        PasienBST* newNode = new PasienBST;
        newNode->id = id;
        newNode->nama = nama;
        newNode->keluhan = keluhan;
        newNode->perawatan = perawatan;
        newNode->biaya = biaya;
        newNode->kiri = nullptr;
        newNode->kanan = nullptr;
        return newNode;
    }
    if (id < root->id) {
        root->kiri = insertBST(root->kiri, id, nama, keluhan, perawatan, biaya);
    } else if (id > root->id) {
        root->kanan = insertBST(root->kanan, id, nama, keluhan, perawatan, biaya);
    }
    return root;
}

PasienBST* cariMinBST(PasienBST* node) {
    PasienBST* saatIni = node;
    while (saatIni && saatIni->kiri != nullptr) {
        saatIni = saatIni->kiri;
    }
    return saatIni;
}

PasienBST* hapusBST(PasienBST* root, int id, bool &terhapus) {
    if (root == nullptr) return root;

    if (id < root->id) {
        root->kiri = hapusBST(root->kiri, id, terhapus);
    } else if (id > root->id) {
        root->kanan = hapusBST(root->kanan, id, terhapus);
    } else {
        terhapus = true;
        if (root->kiri == nullptr) {
            PasienBST* temp = root->kanan;
            delete root;
            return temp;
        } else if (root->kanan == nullptr) {
            PasienBST* temp = root->kiri;
            delete root;
            return temp;
        }
        PasienBST* temp = cariMinBST(root->kanan);
        root->id = temp->id;
        root->nama = temp->nama;
        root->keluhan = temp->keluhan;
        root->perawatan = temp->perawatan;
        root->biaya = temp->biaya;
        root->kanan = hapusBST(root->kanan, temp->id, terhapus);
    }
    return root;
}

bool cekDuplikatID(PasienBST* root, int id) {
    if (root == nullptr) return false;
    if (root->id == id) return true;
    if (id < root->id) return cekDuplikatID(root->kiri, id);
    return cekDuplikatID(root->kanan, id);
}

void tampilkanInOrder(PasienBST* root) {
    if (root != nullptr) {
        tampilkanInOrder(root->kiri);
        cout << " ID: " << root->id << " | Nama: " << root->nama 
             << " | Perawatan: " << root->perawatan << " | Biaya: Rp " << root->biaya << "\n";
        tampilkanInOrder(root->kanan);
    }
}

void tambahKePasienDLL(int id, string nama) {
    PasienDLL* newNode = new PasienDLL;
    newNode->id = id;
    newNode->nama = nama;
    newNode->status = "Menunggu";
    newNode->kiri = nullptr;
    newNode->kanan = nullptr;

    if (awalDLL == nullptr) { 
        awalDLL = newNode;
        akhirDLL = newNode;
    } else {
        akhirDLL->kanan = newNode;
        newNode->kiri = akhirDLL;
        akhirDLL = newNode; 
    }
    totalPasienHariIni++;
}

PasienDLL* cariPasienSekuensial(string namaCari) {
    PasienDLL* bantu = awalDLL; 
    while (bantu != nullptr) {
        if (bantu->nama == namaCari) return bantu; 
        bantu = bantu->kanan; 
    }
    return nullptr; 
}

PasienDLL* cariPasienDLL_ID(int idCari) {
    PasienDLL* bantu = awalDLL;
    while (bantu != nullptr) {
        if (bantu->id == idCari) return bantu;
        bantu = bantu->kanan;
    }
    return nullptr;
}

void hapusPasienDLL(int idHapus) {
    PasienDLL* hapus = cariPasienDLL_ID(idHapus);
    if (hapus == nullptr) return;

    if (hapus == awalDLL && hapus == akhirDLL) { 
        awalDLL = nullptr;
        akhirDLL = nullptr;
    } else if (hapus == awalDLL) { 
        awalDLL = awalDLL->kanan;
        awalDLL->kiri = nullptr;
    } else if (hapus == akhirDLL) { 
        akhirDLL = akhirDLL->kiri;
        akhirDLL->kanan = nullptr;
    } else { 
        hapus->kiri->kanan = hapus->kanan;
        hapus->kanan->kiri = hapus->kiri;
    }
    
    delete hapus;
    totalPasienHariIni--;
}

void kumpulkanDataKeVector(PasienBST* root, vector<PasienBST>& vec) {
    if (root == nullptr) return;
    kumpulkanDataKeVector(root->kiri, vec);
    vec.push_back(*root);
    kumpulkanDataKeVector(root->kanan, vec);
}

void bubbleSortNama(vector<PasienBST>& vec) {
    int n = vec.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (vec[j].nama > vec[j + 1].nama) swap(vec[j], vec[j + 1]);
        }
    }
}

void selectionSortBiaya(vector<PasienBST>& vec) {
    int n = vec.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (vec[j].biaya < vec[min_idx].biaya) min_idx = j;
        }
        swap(vec[i], vec[min_idx]);
    }
}

int binarySearchID(const vector<PasienBST>& vec, int low, int high, int keyID) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (vec[mid].id == keyID) return mid; 
        if (vec[mid].id < keyID) low = mid + 1;
        else high = mid - 1;
    }
    return -1; 
}

void simpanDatabaseKeFile() {
    ofstream fileKeluar("rekam_medis_gigi.txt");
    if (!fileKeluar) return;
    
    vector<PasienBST> dataPasien;
    kumpulkanDataKeVector(rootMaster, dataPasien);
    
    for (size_t i = 0; i < dataPasien.size(); i++) {
        fileKeluar << dataPasien[i].id << ","
                   << dataPasien[i].nama << ","
                   << dataPasien[i].keluhan << ","
                   << dataPasien[i].perawatan << ","
                   << dataPasien[i].biaya << "\n";
    }
    fileKeluar.close();
    cout << " [Auto-Save] Data berhasil diamankan ke dalam file teks.\n";
}

void muatDatabaseDariFile() {
    ifstream fileMasuk("rekam_medis_gigi.txt");
    
    if (!fileMasuk) return; 

    string line;
    while (getline(fileMasuk, line)) {
        if (line.empty()) continue;
        
        size_t p1 = line.find(',');
        size_t p2 = line.find(',', p1 + 1);
        size_t p3 = line.find(',', p2 + 1);
        size_t p4 = line.find(',', p3 + 1);

        if (p1 != string::npos && p2 != string::npos) {
            int id = stoi(line.substr(0, p1));
            string nama = line.substr(p1 + 1, p2 - p1 - 1);
            string keluhan = line.substr(p2 + 1, p3 - p2 - 1);
            string perawatan = line.substr(p3 + 1, p4 - p3 - 1);
            int biaya = stoi(line.substr(p4 + 1));

            rootMaster = insertBST(rootMaster, id, nama, keluhan, perawatan, biaya);
        }
    }
    fileMasuk.close();
}

bool fungsiLogin() {
    string user, pass;
    int batas = 3;
    cout << "=========================================================\n";
    cout << "               SISTEM MANAJEMEN KLINIK GIGI              \n";
    cout << "=========================================================\n";
    while (batas > 0) {
        cout << " Masukkan Username: "; cin >> user;
        cout << " Masukkan Password: "; cin >> pass;
        for (int i = 0; i < 2; i++) {
            if (daftarAkun[i].username == user && daftarAkun[i].password == pass) {
                cout << "\n Login Anda Sukses! Selamat datang, " << user << ".\n";
                return true;
            }
        }
        batas--;
        if (batas > 0) cout << " Login Anda Gagal! Sisa percobaan Anda: " << batas << "\n\n";
    }
    cout << " Anda salah memasukkan sandi 3 kali. Akses diblokir!\n";
    return false;
}

int main() {
    inisialisasiLayanan();
    muatDatabaseDariFile();

    if (!fungsiLogin()) return 0;

    int pilihanMenu;
    do {
        cout << "\n=========================================================\n";
        cout << "         MENU UTAMA SISTEM MANAJEMEN KLINIK GIGI         \n";
        cout << "=========================================================\n";
        cout << " 1. Daftarkan Pasien Baru\n";
        cout << " 2. Tampilkan Daftar Pasien\n";
        cout << " 3. Tambah Antrian Jadwal Hari Ini\n";
        cout << " 4. Panggil Pasien ke Ruang Pemeriksaan\n";
        cout << " 5. Selesaikan Pemeriksaan Gigi Pasien\n";
        cout << " 6. Batalkan Tindakan Terakhir\n";
        cout << " 7. Lihat Antrian\n";
        cout << " 8. Mencari Data Pasien\n";
        cout << " 9. Urutkan Data Rekam Medis\n";
        cout << " 10. Hapus Data Pasien\n";
        cout << " 0. Keluar\n";
        cout << "---------------------------------------------------------\n";
        cout << " Masukkan Pilihan Menu (0-10): ";
        cin >> pilihanMenu;

        switch (pilihanMenu) {
            case 1: {
                int id, harga = 0, pilLayanan;
                string nama, keluhan, perawatan;
                cout << "\n--- INPUT PASIEN BARU ---\n";
                cout << " Masukkan ID Pasien (Unik): "; cin >> id;
                if (cekDuplikatID(rootMaster, id)) {
                    cout << " Gagal: ID tersebut sudah terdaftar di database!\n";
                    break;
                }
                cout << " Masukkan Nama Pasien     : "; cin >> ws; getline(cin, nama);
                cout << " Masukkan Keluhan Gejala  : "; getline(cin, keluhan);
                tampilkanMenuLayanan();
                cout << " Pilih Paket Perawatan (1-4): "; cin >> pilLayanan;

                LayananSLL* curr = headLayanan;
                int idx = 1;
                while (curr != nullptr) {
                    if (idx == pilLayanan) {
                        perawatan = curr->namaPerawatan;
                        harga = curr->tarif;
                        break;
                    }
                    curr = curr->next;
                    idx++;
                }
                if (harga == 0) {
                    cout << " Pilihan tidak valid!\n";
                } else {
                    rootMaster = insertBST(rootMaster, id, nama, keluhan, perawatan, harga);
                    cout << " Pasien " << nama << " berhasil disimpan di database.\n"; 
                }
                break;
            }
            case 2:
                cout << "\n--- DAFTAR PASIEN ---\n";
                if (rootMaster == nullptr) cout << " Belum Ada Data Pasien.\n";
                else tampilkanInOrder(rootMaster);
                break;

            case 3: {
                int idCari;
                cout << "\n Masukkan ID Pasien Untuk Antrian: "; cin >> idCari;
                if (!cekDuplikatID(rootMaster, idCari)) {
                    cout << " Pasien Belum Terdaftar! (Daftarkan di Menu 1).\n";
                } else if (cariPasienDLL_ID(idCari) != nullptr) {
                    cout << " Pasien Sudah Ada dalam Antrian Hari Ini!\n";
                } else {
                    vector<PasienBST> tempV;
                    kumpulkanDataKeVector(rootMaster, tempV);
                    string namaP = "";
                    for(size_t i=0; i<tempV.size(); i++) if(tempV[i].id == idCari) namaP = tempV[i].nama;
                    
                    tambahKePasienDLL(idCari, namaP);
                    antrianKlinik.push(idCari); 
                    cout << " Pasien " << namaP << " berhasil Ditambahkan ke Antrian.\n";
                }
                break;
            }
            case 4: {
                if (antrianKlinik.empty()) {
                    cout << "\n Tidak Ada Pasien dalam Antrian.\n";
                } else {
                    int idSkrg = antrianKlinik.front();
                    antrianKlinik.pop(); 

                    PasienDLL* p = cariPasienDLL_ID(idSkrg);
                    if (p != nullptr) {
                        p->status = "Diperiksa";
                        riwayatAksi.push({ "PANGGIL", idSkrg });
                        cout << "\n Pasien " << p->nama << " dipanggil ke ruang periksa.\n";
                    }
                }
                break;
            }
            case 5: {
                int idS;
                cout << "\n Masukkan ID Pasien yang selesai diperiksa: "; cin >> idS;
                PasienDLL* p = cariPasienDLL_ID(idS);
                if (p != nullptr && p->status == "Diperiksa") {
                    p->status = "Selesai";
                    riwayatAksi.push({ "SELESAI", idS });
                    cout << " Pemeriksaan pasien " << p->nama << " selesai.\n";
                } else {
                    cout << " Pasien tidak ditemukan atau belum dipanggil!\n";
                }
                break;
            }
            case 6: {
                if (riwayatAksi.empty()) {
                    cout << "\n Tidak ada tindakan untuk dibatalkan!\n";
                } else {
                    LogAksi aksi = riwayatAksi.top();
                    riwayatAksi.pop(); 

                    PasienDLL* p = cariPasienDLL_ID(aksi.idPasien);
                    if (p != nullptr) {
                        if (aksi.tipeAksi == "PANGGIL") {
                            p->status = "Menunggu";
                            queue<int> tempQ;
                            tempQ.push(p->id);
                            while (!antrianKlinik.empty()) { tempQ.push(antrianKlinik.front()); antrianKlinik.pop(); }
                            antrianKlinik = tempQ;
                            cout << "\n Undo: Pasien " << p->nama << " dikembalikan ke antrian.\n";
                        } else if (aksi.tipeAksi == "SELESAI") {
                            p->status = "Diperiksa";
                            cout << "\n Undo: Pasien " << p->nama << " dikembalikan ke ruang periksa.\n";
                        }
                    }
                }
                break;
            }
            case 7: {
                cout << "\n--- ANTRIAN BERJALAN ---\n";
                if (awalDLL == nullptr) {
                    cout << " Belum ada antrian berjalan.\n";
                } else {
                    PasienDLL* temp = awalDLL;
                    int urutan = 1;
                    while (temp != nullptr) {
                        cout << " " << urutan++ << ". [ID: " << temp->id << "] " << temp->nama 
                             << " -> Status: " << temp->status << "\n";
                        temp = temp->kanan; 
                    }
                }
                break;
            }
            case 8: {
                int sPil;
                cout << "\n Pilih Metode Cari:\n 1. Cari Berdasarkan Nama\n 2. Cari Berdasarkan ID\n Pilih: "; cin >> sPil;
                if (sPil == 1) {
                    string nm; cout << " Masukkan Nama: "; cin >> ws; getline(cin, nm);
                    PasienDLL* hsl = cariPasienSekuensial(nm);
                    if (hsl != nullptr) cout << " Ditemukan! Status Pasien: " << hsl->status << "\n";
                    else cout << " Pasien Tidak Ditemukan!\n";
                } else if (sPil == 2) {
                    int idC; cout << " Masukkan ID: "; cin >> idC;
                    vector<PasienBST> vecData; kumpulkanDataKeVector(rootMaster, vecData);
                    int i = binarySearchID(vecData, 0, vecData.size() - 1, idC);
                    if (i != -1) cout << " Ditemukan! Nama: " << vecData[i].nama << ", Biaya: " << vecData[i].biaya << "\n";
                    else cout << " Pasien Tidak Ditemukan!\n";
                }
                break;
            }
            case 9: {
                int sSort;
                cout << "\n Pilih Pengurutan:\n 1. Berdasarkan Nama (A-Z)\n 2. Berdasarkan Biaya\n Pilih: "; cin >> sSort;
                vector<PasienBST> v; kumpulkanDataKeVector(rootMaster, v);
                if (sSort == 1) { bubbleSortNama(v); cout << "\n-- URUTAN NAMA --\n"; }
                else if (sSort == 2) { selectionSortBiaya(v); cout << "\n-- URUTAN BIAYA --\n"; }
                
                for (size_t i = 0; i < v.size(); i++) 
                    cout << " ID: " << v[i].id << " | Nama: " << v[i].nama << " | Biaya: Rp " << v[i].biaya << "\n";
                break;
            }
            case 10: {
                int idH; 
                cout << "\n ID Pasien yang akan dihapus permanen: "; cin >> idH;
                
                bool suksesHapus = false;
                rootMaster = hapusBST(rootMaster, idH, suksesHapus);
                
                if (suksesHapus) { 
                    hapusPasienDLL(idH);
                    cout << " Data pasien berhasil dihapus secara permanen dari sistem!\n"; 
                }
                else {
                    cout << " Data pasien tidak ditemukan di database!\n";
                }
                break;
            }
            case 0: 
                simpanDatabaseKeFile(); 
                cout << "\n Keluar program...\n"; 
                break;
            default: 
                cout << "\n Pilihan tidak valid!\n";
        }
    } while (pilihanMenu != 0);

    return 0;
}
