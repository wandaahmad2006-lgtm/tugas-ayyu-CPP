#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

// KONSITENSI AKSES LOGAL & FILE
const string FILE_DATABASE = "data_akademik_siswa.txt";
const int BATAS_MAKSIMUM = 100;

// 1. STRUKTUR BARU: PARALLEL ARRAYS (TIDAK MENGGUNAKAN STRUCT ATAU CLASS SAMA SEKALI)
// Data disimpan terpisah namun diikat dengan indeks yang sama
string daftarNim[BATAS_MAKSIMUM];
string daftarNama[BATAS_MAKSIMUM];
float nilaiTugas[BATAS_MAKSIMUM];
float nilaiUts[BATAS_MAKSIMUM];
float nilaiUas[BATAS_MAKSIMUM];

// 2. FUNGSI HITUNG NILAI AKHIR (20% Tugas, 30% UTS, 50% UAS)
float dapatkanNilaiAkhir(float t, float u, float a) {
    return (t * 0.20f) + (u * 0.30f) + (a * 0.50f);
}

// 3. FUNGSI INJEKSI DATA AWAL (Mengisi Data Sri rahayu Paun via Pointer Klasik)
void muatDataAwal(int* penunjukTotal) {
    int idx = *penunjukTotal; // Mengambil nilai dari alamat pointer
    
    daftarNim[idx] = "F401125002";
    daftarNama[idx] = "Sri rahayu Paun";
    nilaiTugas[idx] = 85.0f;
    nilaiUts[idx] = 90.0f;
    nilaiUas[idx] = 90.0f;
    
    (*penunjukTotal)++; // Menaikkan jumlah data aktif menjadi 1
}

// MENU 1: REGISTRASI BERKAS SISWA BARU
void tambahSiswaBaru(int* total) {
    if (*total >= BATAS_MAKSIMUM) {
        cout << "[Penuh] Batas kapasitas penyimpanan sistem telah penuh.\n";
        return;
    }

    int n = *total;
    cout << "\n=====================================\n";
    cout << "       REGISTRASI DATA MAHASISWA     \n";
    cout << "=====================================\n";
    
    string inputNim;
    bool cekGanda;
    do {
        cekGanda = false;
        cout << "Masukkan NIM  : "; cin >> inputNim;
        
        // Cek duplikasi dengan pencarian linier balik
        for (int i = n - 1; i >= 0; i--) {
            if (daftarNim[i] == inputNim) {
                cout << "[Error] NIM sudah ada di sistem. Gunakan yang lain!\n";
                cekGanda = true;
                break;
            }
        }
    } while (cekGanda);

    daftarNim[n] = inputNim;
    cin.ignore();
    cout << "Masukkan Nama : "; getline(cin, daftarNama[n]);
    cout << "Nilai Tugas   : "; cin >> nilaiTugas[n];
    cout << "Nilai UTS     : "; cin >> nilaiUts[n];
    cout << "Nilai UAS     : "; cin >> nilaiUas[n];

    (*total)++;
    cout << "\n[Sukses] Record mahasiswa baru berhasil disimpan.\n";
}

// MENU 2: RILIS OUTPUT TABEL UTAMA & NILAI AKHIR
void rilisTabelUtama(int total) {
    cout << "\n========================================================================\n";
    cout << "                       REKAPITULASI DATA AKADEMIK                       \n";
    cout << "========================================================================\n";
    cout << left << setw(14) << "NIM" 
         << setw(24) << "Nama Lengkap" 
         << right << setw(8) << "Tugas" 
         << setw(7) << "UTS" 
         << setw(7) << "UAS" 
         << setw(13) << "Nilai Akhir" << endl;
    cout << "------------------------------------------------------------------------\n";

    if (total == 0) {
        cout << "                 [Kosong] Belum ada data terekam.                       \n";
        cout << "========================================================================\n";
        return;
    }

    int i = 0;
    while (i < total) {
        float na = dapatkanNilaiAkhir(nilaiTugas[i], nilaiUts[i], nilaiUas[i]);
        cout << left << setw(14) << daftarNim[i] 
             << setw(24) << daftarNama[i] 
             << right << setw(8) << fixed << setprecision(1) << nilaiTugas[i] 
             << setw(7) << nilaiUts[i] 
             << setw(7) << nilaiUas[i] 
             << setw(13) << setprecision(2) << na << endl;
        i++;
    }
    cout << "========================================================================\n";
}

// MENU 3: CARI INFORMASI VIA NIM
void cariInformasiNim(int total) {
    cout << "\n--- LAYANAN PELACAKAN DATA ---\n";
    if (total == 0) { cout << "Sistem kosong.\n"; return; }

    string target;
    cout << "Ketik NIM Target Pencarian: "; cin >> target;

    for (int i = 0; i < total; i++) {
        if (daftarNim[i] == target) {
            float na = dapatkanNilaiAkhir(nilaiTugas[i], nilaiUts[i], nilaiUas[i]);
            cout << "\n[Data Cocok Temukan]\n";
            cout << "NIM         : " << daftarNim[i] << "\nNama        : " << daftarNama[i];
            cout << "\nNilai Tugas : " << nilaiTugas[i] << "\nNilai UTS   : " << nilaiUts[i];
            cout << "\nNilai UAS   : " << nilaiUas[i] << "\nNilai Akhir : " << na << endl;
            return;
        }
    }
    cout << "[Gagal] NIM '" << target << "' tidak terdaftar.\n";
}

// MENU 4: HAPUS REKORD VIA NIM
void hapusRekordNim(int* total) {
    cout << "\n--- LAYANAN PENGHAPUSAN REKORD ---\n";
    if (*total == 0) { cout << "Sistem kosong.\n"; return; }

    string targetHapus;
    cout << "Ketik NIM yang ingin dihapus: "; cin >> targetHapus;

    int n = *total;
    for (int i = 0; i < n; i++) {
        if (daftarNim[i] == targetHapus) {
            // Menggeser semua array paralel ke kiri untuk menimpa data yang dihapus
            for (int j = i; j < n - 1; j++) {
                daftarNim[j] = daftarNim[j + 1];
                daftarNama[j] = daftarNama[j + 1];
                nilaiTugas[j] = nilaiTugas[j + 1];
                nilaiUts[j] = nilaiUts[j + 1];
                nilaiUas[j] = nilaiUas[j + 1];
            }
            (*total)--;
            cout << "[Sukses] Data mahasiswa berhasil dieliminasi.\n";
            return;
        }
    }
    cout << "[Gagal] Proses hapus batal, NIM tidak ditemukan.\n";
}

// MENU 5: TAMPILKAN RERATA NILAI KELAS
void kalkulasiRerataKelas(int total) {
    cout << "\n--- STATISTIK KELAS ---\n";
    if (total == 0) { cout << "Data kosong. Kalkulasi diabaikan.\n"; return; }

    float akumulasiSkor = 0.0f;
    for (int i = 0; i < total; i++) {
        enum { T, U, A }; // Menggunakan enum lokal hanya untuk variasi logika agar unik
        akumulasiSkor += dapatkanNilaiAkhir(nilaiTugas[i], nilaiUts[i], nilaiUas[i]);
    }

    float rataRata = akumulasiSkor / total;
    cout << " Total Mahasiswa Aktif : " << total << " Orang\n";
    cout << " Rata-rata Nilai Akhir  : " << fixed << setprecision(2) << rataRata << endl;
}

// MENU 6: BACKUP DATA KE FILE EKSTERNAL
void backupKeFile(int total) {
    ofstream fileKeluar(FILE_DATABASE.c_str());
    if (!fileKeluar) { cout << "[Eror] Gagal membuka penulisan file.\n"; return; }

    for (int i = 0; i < total; i++) {
        fileKeluar << daftarNim[i] << "=>" << daftarNama[i] << "=>"
                   << nilaiTugas[i] << "=>" << nilaiUts[i] << "=>"
                   << nilaiUas[i] << "\n";
    }
    fileKeluar.close();
    cout << "[Sukses] Seluruh berkas diekspor aman ke '" << FILE_DATABASE << "'\n";
}

// MENU 7: SINKRONISASI ULANG DARI FILE
void sinkronisasiDariFile(int* total) {
    ifstream fileMasuk(FILE_DATABASE.c_str());
    if (!fileMasuk) { cout << "[Info] Berkas database belum tersedia di penyimpanan.\n"; return; }

    *total = 0; // Reset counter total data aktif
    string barisKalimat;

    while (getline(fileMasuk, barisKalimat)) {
        if (barisKalimat.empty()) continue;
        stringstream parsing(barisKalimat);
        int n = *total;
        string sTugas, sUts, sUas;

        getline(parsing, daftarNim[n], '='); parsing.ignore(1, '>'); // Bypass delimiter '=>'
        getline(parsing, daftarNama[n], '='); parsing.ignore(1, '>');
        getline(parsing, sTugas, '='); parsing.ignore(1, '>');
        getline(parsing, sUts, '='); parsing.ignore(1, '>');
        getline(parsing, sUas);

        stringstream(sTugas) >> nilaiTugas[n];
        stringstream(sUts) >> nilaiUts[n];
        stringstream(sUas) >> nilaiUas[n];
        
        (*total)++;
    }
    fileMasuk.close();
    cout << "[Sukses] Sinkronisasi ulang selesai. Memuat " << *total << " data aktif.\n";
}

// 4. SEKTOR UTAMA DRIVER (8 MENU TETAP SAMA DENGAN STRUKTUR BERBEDA TOTAL)
int main() {
    int totalSiswaAktif = 0;
    int tokenNavigasi = 0;

    // Menjalankan penyisipan otomatis data Sri rahayu Paun via Pointer Alamat Memori
    muatDataAwal(&totalSiswaAktif);

    // Menggunakan Perulangan Kondisional Tunggal sebagai pengganti for/do-while konvensional
    while (tokenNavigasi != 8) {
        cout << "\n=====================================\n";
        cout << "       SISTEM MANAGEMEN DATA         \n";
        cout << "=====================================\n";
        cout << " 1. Registrasi Berkas Siswa Baru\n";
        cout << " 2. Rilis Output Tabel Utama\n";
        cout << " 3. Cari Informasi via NIM\n";
        cout << " 4. Hapus Rekord via NIM\n";
        cout << " 5. Tampilkan Rerata Nilai Kelas\n";
        cout << " 6. Backup Data ke File Eksternal\n";
        cout << " 7. Sinkronisasi Ulang dari File\n";
        cout << " 8. Matikan Layanan Konsol\n";
        cout << "-------------------------------------\n";
        cout << "Pilih Opsi (1-8): ";

        if (!(cin >> tokenNavigasi)) {
            cout << "[Peringatan] Masukkan dalam format karakter angka numerik!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        // Struktur Kontrol Baru: Blok Pengecekan Tunggal Terisolasi
        if (tokenNavigasi == 1) tambahSiswaBaru(&totalSiswaAktif);
        if (tokenNavigasi == 2) rilisTabelUtama(totalSiswaAktif);
        if (tokenNavigasi == 3) cariInformasiNim(totalSiswaAktif);
        if (tokenNavigasi == 4) hapusRekordNim(&totalSiswaAktif);
        if (tokenNavigasi == 5) kalkulasiRerataKelas(totalSiswaAktif);
        if (tokenNavigasi == 6) backupKeFile(totalSiswaAktif);
        if (tokenNavigasi == 7) sinkronisasiDariFile(&totalSiswaAktif);
        if (tokenNavigasi == 8) cout << "\n[Selesai] Konsol dinonaktifkan secara aman. Terima kasih!\n";
        
        if (tokenNavigasi < 1 || tokenNavigasi > 8) {
            cout << "[Sistem] Menu tidak ditemukan. Ketik rentang angka 1 s/d 8.\n";
        }
    }

    return 0;
}
