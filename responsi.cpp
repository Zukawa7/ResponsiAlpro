#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

void cls(){ system("cls"); }
void key(){ cin.get(); }

class Login {
    friend ostream& operator <<(ostream&, const Login&);
    friend istream& operator >>(istream&, Login&);
    
    public: 
        bool getLoggedIn() {
            return LoggedIn; 
        }
    private:
        string UserName = "admin";
        string UserPw = "admin123";
        void AccLogin();
        bool LoggedIn = false;
};

class Menu {
    public:
        void Process();
        
    private:
        int Input;
        string kode[100], nama[100];
        int harga[100], stok[100];
        int jml_barang = 0;
        int jml_transaksi = 0;

        void MenuAdmin();
        void MenuPembeli();
};

istream& operator>>(istream& input, Login& Acc){
    Acc.AccLogin();
    return input;
}

ostream& operator<<(ostream& output, const Login& Acc){
    return output;
}

void Login::AccLogin(){
    string InName, InPw;
    cout << "+=======================+" << endl;
    cout << "|      LOGIN ADMIN      |" << endl;
    cout << "+=======================+" << endl;
    cout << "Masukkan Username : ";
    getline(cin, InName);
    cout << "Masukkan Password : ";
    getline(cin, InPw);
    
    if(InName == UserName && InPw == UserPw){
        cls();
        cout << "Login Berhasil! Tekan enter untuk lanjut..." << endl;
        LoggedIn = true;
        key();
    } else {
        cls();
        cout << "Username/Password salah!!\nCoba lagi!!!\n";
        AccLogin();
    }
}

void Menu::MenuAdmin() {
    int pil;
    do {
        cls();
        cout << "+===== MENU ADMIN =====+" << endl;
        cout << "1. Tambah Data Barang" << endl;
        cout << "2. Hapus Data Barang" << endl;
        cout << "3. Kembali" << endl;
        cout << "Masukkan Pilihan (1-3) : ";
        cin >> pil;
        cin.ignore(1000, '\n');

        if (pil == 1) {
            cls();
            cout << "Masukkan Kode Barang : "; getline(cin, kode[jml_barang]);
            cout << "Masukkan Nama Barang : "; getline(cin, nama[jml_barang]);
            cout << "Masukkan Harga       : "; cin >> harga[jml_barang]; cin.ignore(1000, '\n');
            cout << "Masukkan Stok        : "; cin >> stok[jml_barang]; cin.ignore(1000, '\n');
            jml_barang++;
            cout << "\nData barang berhasil ditambahkan! Tekan enter...";
            key();
        } else if (pil == 2) {
            cls();
            string del_kode;
            bool found = false;
            cout << "Masukkan Kode Barang yang akan dihapus: "; getline(cin, del_kode);
            for (int i = 0; i < jml_barang; i++) {
                if (kode[i] == del_kode) {
                    found = true;
                    for (int j = i; j < jml_barang - 1; j++) {
                        kode[j] = kode[j+1];
                        nama[j] = nama[j+1];
                        harga[j] = harga[j+1];
                        stok[j] = stok[j+1];
                    }
                    jml_barang--;
                    cout << "\nBarang berhasil dihapus! Tekan enter...";
                    break;
                }
            }
            if (!found) cout << "\nBarang tidak ditemukan! Tekan enter...";
            key();
        }
    } while (pil != 3);
}

void Menu::MenuPembeli() {
    cls();
    if (jml_barang == 0) {
        cout << "Barang kosong! Minta admin menambah barang." << endl;
        key();
        return;
    }

    long total_belanja = 0, total_akhir = 0, diskon = 0;
    string beli_kode;
    int beli_qty;
    char lanjut;

    string struk_nama[100];
    int struk_qty[100], struk_subtotal[100];
    int jml_beli = 0;

    do {
        cls();
        cout << "+===== DAFTAR BARANG ELEKTRONIK =====+" << endl;
        for (int i = 0; i < jml_barang; i++) {
            cout << kode[i] << " | " << nama[i] << " | Rp" << harga[i] << " | Stok: " << stok[i] << endl;
        }

        cout << "\nMasukkan Kode Barang : "; getline(cin, beli_kode);
        bool found = false;
        for (int i = 0; i < jml_barang; i++) {
            if (kode[i] == beli_kode) {
                found = true;
                cout << "Masukkan Jumlah Beli : "; cin >> beli_qty; cin.ignore(1000, '\n');
                if (stok[i] >= beli_qty) {
                    stok[i] -= beli_qty;
                    int sub = harga[i] * beli_qty;
                    total_belanja += sub;

                    struk_nama[jml_beli] = nama[i];
                    struk_qty[jml_beli] = beli_qty;
                    struk_subtotal[jml_beli] = sub;
                    jml_beli++;

                    cout << "\nBarang berhasil masuk keranjang!" << endl;
                } else {
                    cout << "\nStok tidak mencukupi!" << endl;
                }
                break;
            }
        }
        if (!found) cout << "\nKode barang tidak ditemukan!" << endl;

        cout << "Beli barang lain? (Y/N): "; cin >> lanjut; cin.ignore(1000, '\n');
    } while (lanjut == 'Y' || lanjut == 'y');

    if (total_belanja > 500000) {
        diskon = total_belanja * 0.10;
    }
    total_akhir = total_belanja - diskon;

    cls();
    cout << "+===== STRUK PEMBELIAN =====+" << endl;
    for(int i = 0; i < jml_beli; i++){
        cout << struk_nama[i] << " x" << struk_qty[i] << " = Rp" << struk_subtotal[i] << endl;
    }
    cout << "-----------------------------" << endl;
    cout << "Total Belanja : Rp" << total_belanja << endl;
    cout << "Diskon 10%    : Rp" << diskon << endl;
    cout << "Total Bayar   : Rp" << total_akhir << endl;

    ofstream fileStruk("struk.txt");
    fileStruk << "+===== STRUK FAKHRI ELEKTRONIK =====+" << endl;
    for(int i = 0; i < jml_beli; i++){
        fileStruk << struk_nama[i] << " x" << struk_qty[i] << " = Rp" << struk_subtotal[i] << endl;
    }
    fileStruk << "-------------------------------------" << endl;
    fileStruk << "Total Belanja : Rp" << total_belanja << endl;
    fileStruk << "Diskon 10%    : Rp" << diskon << endl;
    fileStruk << "Total Bayar   : Rp" << total_akhir << endl;
    fileStruk.close();

    jml_transaksi++;
    cout << "\nStruk telah dicetak ke 'struk.txt'! Tekan enter...";
    key();
}

void Menu::Process(){
    do {
        cls();
        cout << "+===== FAKHRI ELEKTRONIK =====+" << endl;
        cout << "1. Menu Admin" << endl;
        cout << "2. Menu Pembeli" << endl;
        cout << "3. Keluar & Rekap Transaksi" << endl;
        cout << "Masukkan Pilihan (1-3) : ";
        cin >> Input;
        cin.ignore(1000, '\n');

        switch (Input) {
            case 1 :
                MenuAdmin();
                break;
            case 2 :
                MenuPembeli();
                break;
            case 3 :
                cls();
                cout << "Total transaksi hari ini: " << jml_transaksi << endl;
                cout << "Terima kasih telah menggunakan sistem!" << endl;
                key();
                break;
            default :
                cls();
                cout << "Hanya Masukkan Pilihan 1-3 !!!" << endl;
                key();
        }
    } while(Input != 3);
} 

int main(){
    Login In;
    cin >> In;
    
    if(In.getLoggedIn()){
        Menu M;
        M.Process();
    }
    return 0;
}
