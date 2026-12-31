/*	SI PENJUALAN BARANG ELEKTRONIK
	Nama    : Camilla Noor Azzahra
	NPM		: 4526210113 
	Materi	:1. Selection/Seleksi
			 2. Repetation/Pengulangan 
			 3. Array
			 4. Function
			 5. String/File
			 6. Selection Sort - Descending */

#include <iostream>
#include <fstream>
#include <string.h>
#include <ctype.h>

using namespace std;

const int CL_MAKS = 50;

char CL_namaBarang[CL_MAKS][30];
long CL_hargaBarang[CL_MAKS];
int CL_jumlahBeli[CL_MAKS];
long CL_subtotal[CL_MAKS];
int CL_N = 0;

char CL_namaPembeli[30];
long CL_totalBelanja = 0;
long CL_potongan = 0;
long CL_totalBayar = 0;
long CL_uangBayar = 0;
long CL_kembalian = 0;

void CL_inputPembelian();
void CL_tampilData();
void CL_urutkanDescending();
void CL_hitungTotal();
void CL_prosesPembayaran();
void CL_cetakStruk();

int main() {
    int CL_pilihMenu;

    cout << endl;
    cout << "SISTEM PENJUALAN BARANG ELEKTRONIK" << endl;
    cout << "-----------------------------------" << endl;

    do {
        cout << endl;
        cout << "1. Input Pembelian" << endl;
        cout << "2. Tampil Data Pembelian" << endl;
        cout << "3. Urutkan Harga (Besar ke Kecil)" << endl;
        cout << "4. Pembayaran & Kode Promo" << endl;
        cout << "5. Cetak Struk (TXT)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu = ";
        cin >> CL_pilihMenu;
        cout << endl;	

        switch (CL_pilihMenu) {
            case 1:
                CL_inputPembelian();
                break;
            case 2:
                CL_tampilData();
                break;
            case 3:
                CL_urutkanDescending(); // Urutkan dulu berdasarkan harga satuan
                CL_tampilData();	// Lalu tampilkan hasil pengurutannya
                break;
            case 4:
                CL_prosesPembayaran();
                break;
            case 5:
                CL_cetakStruk();
                break;
            case 0:
                cout << "Program selesai." << endl;
                break;
            default:
                cout << "Pilihan menu salah" << endl;
                break;
        }
    } while (CL_pilihMenu != 0);

    cin.get();
}

void CL_inputPembelian() {
    int CL_i, CL_k, CL_panjangNama;

    cout << "Nama Pembeli = ";
    cin >> CL_namaPembeli;

    cout << "Jumlah jenis barang yang dibeli = ";
    cin >> CL_N;
    cout << endl;

    if (CL_N > 0 && CL_N <= CL_MAKS) {		// Cek biar nggak kebablasan dari batas array
        for (CL_i = 0; CL_i < CL_N; CL_i++) {
            cout << "Data Barang ke-" << (CL_i + 1) << endl;
            cout << "Nama Barang  = ";
            cin >> CL_namaBarang[CL_i];

            CL_panjangNama = strlen(CL_namaBarang[CL_i]);
            for (CL_k = 0; CL_k < CL_panjangNama; CL_k++) {
                CL_namaBarang[CL_i][CL_k] = toupper(CL_namaBarang[CL_i][CL_k]);	// Ubah tiap huruf jadi kapital
            }

            cout << "Harga Satuan = ";
            cin >> CL_hargaBarang[CL_i];

            cout << "Quantity     = ";
            cin >> CL_jumlahBeli[CL_i];

            CL_subtotal[CL_i] = CL_hargaBarang[CL_i] * CL_jumlahBeli[CL_i]; // Hitung total barang yang di input
            cout << endl;
        }
		
		// Reset nilai pembayaran sebelumnya agar transaksi baru bersih
        CL_potongan = 0;
        CL_totalBayar = 0;
        CL_uangBayar = 0;
        CL_kembalian = 0;
        cout << "Input barang selesai." << endl;
    } else {
        CL_N = 0; // Set 0 agar menu lain menganggap data belum ada
        cout << "Jumlah jenis barang tidak sesuai." << endl;
    }
    cout << endl;
}

void CL_tampilData() {
    int CL_i;

    if (CL_N == 0) {	// Cek kalau belum ada barang yang tersimpan
        cout << "Data barang belum diinput." << endl;
    } else {
        cout << "Pembeli : " << CL_namaPembeli << endl;
        cout << "==================================================================" << endl;
        cout << "No\t| Nama\t\t| Harga\t\t| Quantity\t| Jumlah" << endl;
        cout << "--------|---------------|---------------|---------------|-------" << endl;

        for (CL_i = 0; CL_i < CL_N; CL_i++) {	// Mencetak tiap baris tabel
            cout << (CL_i + 1) << "\t| "
                 << CL_namaBarang[CL_i] << "\t| "
                 << CL_hargaBarang[CL_i] << "\t| "
                 << CL_jumlahBeli[CL_i] << "\t\t| "
                 << CL_subtotal[CL_i] << endl;
        }
        cout << "==================================================================" << endl;
    }
    cout << endl;
}

void CL_urutkanDescending() {
    int CL_i, CL_j, CL_maks;
    long CL_tempHarga, CL_tempSubtotal;
    int CL_tempJumlah;
    char CL_tempNama[30];

    if(CL_N > 1) {	// Butuh minimal 2 item untuk dibandingkan
        for (CL_i = 0; CL_i <= CL_N - 2; CL_i++) {
            CL_maks = CL_i;	// Anggap posisi CL_i sementara yang paling mahal
            for (CL_j = CL_i + 1; CL_j <= CL_N - 1; CL_j++) {	
                if (CL_hargaBarang[CL_j] > CL_hargaBarang[CL_maks]) {	// Bandingkan harga satuan saja
                    CL_maks = CL_j;	// Update harga barang terbesar
                }
            }
			
			// Tukar elemen di CL_i dan CL_maks pada semua array paralel agar tetap sinkron
            CL_tempHarga = CL_hargaBarang[CL_i];
            CL_hargaBarang[CL_i] = CL_hargaBarang[CL_maks];
            CL_hargaBarang[CL_maks] = CL_tempHarga;

            CL_tempJumlah = CL_jumlahBeli[CL_i];
            CL_jumlahBeli[CL_i] = CL_jumlahBeli[CL_maks];
            CL_jumlahBeli[CL_maks] = CL_tempJumlah;

            CL_tempSubtotal = CL_subtotal[CL_i];
            CL_subtotal[CL_i] = CL_subtotal[CL_maks];
            CL_subtotal[CL_maks] = CL_tempSubtotal;

            strcpy(CL_tempNama, CL_namaBarang[CL_i]);
            strcpy(CL_namaBarang[CL_i], CL_namaBarang[CL_maks]);
            strcpy(CL_namaBarang[CL_maks], CL_tempNama);
        }
        cout << "Harga berhasil diurutkan dari terbesar ke terkecil." << endl;
    } else {
        cout << "Data belum cukup untuk diurutkan." << endl;
    }
    cout << endl;
}

void CL_hitungTotal() {
    int CL_i;
    CL_totalBelanja = 0;	// Nol-kan dulu sebelum hitung ulang
    for (CL_i = 0; CL_i < CL_N; CL_i++) {
        CL_totalBelanja = CL_totalBelanja + CL_subtotal[CL_i];
    }
}

void CL_prosesPembayaran() {
    char CL_pakaiPromo;
    char CL_kodePromo[20] = "ELEKTRONIK";
    char CL_inputKode[20];
    char CL_salinanKode[20];
    int CL_i, CL_panjangKode;

    if (CL_N == 0) {
        cout << "Data barang belum diinput." << endl;
        cout << endl;
    } else {
        CL_hitungTotal();	// Hitung ulang CL_totalBelanja dari CL_subtotal

        cout << "Total Belanja = " << CL_totalBelanja << endl;
        cout << "Pakai kode promo? [Y/T] = ";
        cin >> CL_pakaiPromo;

        if (CL_pakaiPromo == 'Y' || CL_pakaiPromo == 'y') {
            cout << "Kode Promo = ";
            cin >> CL_inputKode;

            strcpy(CL_salinanKode, CL_inputKode);
            CL_panjangKode = strlen(CL_salinanKode);
            for (CL_i = 0; CL_i < CL_panjangKode; CL_i++) {
                CL_salinanKode[CL_i] = toupper(CL_salinanKode[CL_i]);	
            }
			
			// Cek apakah input non-kosong merupakan substring dari "ELEKTRONIK"
            if (strstr(CL_kodePromo, CL_salinanKode) != NULL && strlen(CL_salinanKode) > 0) {
                if (strcmp(CL_kodePromo, CL_salinanKode) == 0) { // Sama persis dengan "ELEKTRONIK"
                    CL_potongan = 250000;
                    cout << "Kode promo sesuai. Potongan = " << CL_potongan << endl;
                } else {	// Hanya potongan substring (misal "ELEK" atau "NIK")
                    CL_potongan = 100000;
                    cout << "Kode promo cocok sebagian. Potongan = " << CL_potongan << endl;
                }
            } else {
                CL_potongan = 0;
                cout << "Kode promo tidak sesuai." << endl;
            }
        } else {
            CL_potongan = 0;
        }

        CL_totalBayar = CL_totalBelanja - CL_potongan;
        if (CL_totalBayar < 0) {	// Cegah total bayar jadi negatif
            CL_totalBayar = 0;
        }

        cout << "Total Bayar   = " << CL_totalBayar << endl;
        cout << "Uang Bayar    = ";
        cin >> CL_uangBayar;

        if (CL_uangBayar >= CL_totalBayar) {
            CL_kembalian = CL_uangBayar - CL_totalBayar;
            cout << "Kembalian     = " << CL_kembalian << endl;
            cout << "Terimakasih sudah berbelanja." << endl;
            cout << endl;
            CL_cetakStruk();	// Otomatis tulis struk.txt saat pembayaran cukup
        } else {
            CL_kembalian = 0;
            cout << "Uang pembayaran kurang." << endl;
            cout << endl;
        }
    }
}

void CL_cetakStruk() {
    int CL_i;

    if (CL_N == 0) {
        cout << "Belum ada transaksi untuk dicetak." << endl;
        cout << endl;
    } else {
        ofstream CL_fileStruk("struk.txt");
        if (CL_fileStruk.is_open()) {
            CL_fileStruk << "==================================================================" << endl;
            CL_fileStruk << "                  STRUK PENJUALAN ELEKTRONIK                  " << endl;
            CL_fileStruk << "Pembeli       : " << CL_namaPembeli << endl;
            CL_fileStruk << "==================================================================" << endl;
            CL_fileStruk << "No\t| Nama\t\t| Harga\t\t| Quantity\t| Jumlah" << endl;
            CL_fileStruk << "--------|---------------|---------------|---------------|-------" << endl;

            for (CL_i = 0; CL_i < CL_N; CL_i++) {
                CL_fileStruk << (CL_i + 1) << "\t| "
                             << CL_namaBarang[CL_i] << "\t| "
                             << CL_hargaBarang[CL_i] << "\t| "
                             << CL_jumlahBeli[CL_i] << "\t\t| "
                             << CL_subtotal[CL_i] << endl;
            }

            CL_fileStruk << "==================================================================" << endl;
            CL_fileStruk << "Total Belanja : " << CL_totalBelanja << endl;
            CL_fileStruk << "Potongan      : " << CL_potongan << endl;
            CL_fileStruk << "Total Bayar   : " << CL_totalBayar << endl;
            CL_fileStruk << "Uang Bayar    : " << CL_uangBayar << endl;
            CL_fileStruk << "Kembalian     : " << CL_kembalian << endl;
            CL_fileStruk << "==================================================================" << endl;
            CL_fileStruk << "              Terimakasih sudah berbelanja.                   " << endl;
            CL_fileStruk << "==================================================================" << endl;
            CL_fileStruk.close();
            cout << "Struk berhasil disimpan ke file struk.txt" << endl;
        } else {
            cout << "Gagal menyimpan file struk.txt" << endl;
        }
        cout << endl;
    }
}