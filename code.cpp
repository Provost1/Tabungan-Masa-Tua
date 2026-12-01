#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <cmath>
using namespace std;

const double MAKS_RP = 1e15;

template<typename T>
T inputAngka(string pertanyaan, T bawah, T atas){
	bool input_valid = false; 
	int input = 0;
	while(!input_valid){
		cout << pertanyaan;
		cin >> input;
		if(cin.fail()){
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Input tidak valid" << '\n';
			continue;
		}
		
		if(input < bawah || input > atas){
			cout << "Input tidak valid" << '\n';
			continue;
		}
		
		input_valid = true;
	}
	
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	
	return input;
}

void outputUang(double uang){
	long long nilai = ceil(uang);
	
	cout << "Rp.";
	
	int cnt = 0;
	vector<char> output;
	while(nilai > 0){
		if(cnt > 0 && cnt % 3 == 0){
			output.push_back('.');
		}
		output.push_back('0' + nilai % 10);
		nilai /= 10;
		cnt += 1;
	}

	for(int i = output.size() - 1; i >= 0; i--){
		cout << output[i];
	}
}

const int LEBAR = 50;

void garis(char c = '-'){
	cout << string(LEBAR, c) << '\n';
}

void judulAplikasi(const string& teks){
	int kiri = max(0, (LEBAR - (int)teks.size()) / 2);
	garis('=');
	cout << string(kiri, ' ') << teks << '\n';
	garis('=');
}

void bagian(const string& teks){
	string isi = " " + teks + " ";
	int sisa = max(0, LEBAR - (int)isi.size());
	int kiri = sisa / 2, kanan = sisa - kiri;
	cout << '\n' << string(kiri, '-') << isi << string(kanan, '-') << '\n';
}

struct Umur{
	int umur_sekarang, umur_pensiun, umur_mati;
	
	void edit(){
		umur_sekarang = inputAngka<int>("Masukkan usia Anda saat ini (tahun): ", 0, 1000);
		umur_pensiun = inputAngka<int>("Masukkan target usia pensiun Anda (tahun): ", 0, 1000);
		umur_mati = inputAngka<int>("Masukkan perkiraan usia harapan hidup Anda (tahun): ", 0, 1000);
	}
};

struct Tabungan{
	double tabungan_sekarang, penghasilan_tahunan, rate_tabungan, tabungan_tahunan;
	
	void edit(){
		tabungan_sekarang   = inputAngka<double>("Masukkan jumlah tabungan Anda saat ini (Rp): ", 0.0, MAKS_RP);
		penghasilan_tahunan = inputAngka<double>("Masukkan penghasilan tahunan Anda (Rp): ", 0.0, MAKS_RP);
		rate_tabungan       = inputAngka<double>("Masukkan persentase penghasilan yang Anda tabung (%): ", 0.0, 100.0);
		
		tabungan_tahunan = rate_tabungan * 0.01 * penghasilan_tahunan;
	}
};

struct Asumsi{
	double return_investasi, inflasi, kenaikan_gaji;
	
	void edit(){
		return_investasi = inputAngka<double>("Masukkan perkiraan return investasi per tahun (%): ", 0.0, 100.0);
		inflasi          = inputAngka<double>("Masukkan perkiraan tingkat inflasi per tahun (%): ", 0.0, 100.0);
		kenaikan_gaji    = inputAngka<double>("Masukkan perkiraan kenaikan gaji per tahun (%): ", 0.0, 100.0);
	}
};

struct Pribadi{
	Umur umur;
	Tabungan tabungan;
	double pengeluaran_tahunan;
	Asumsi asumsi;
	
	void setup(){
		bagian("Bagian Umur");
		umur.edit();
		bagian("Bagian Tabungan dan Pengluaran");
		tabungan.edit();
		bagian("Bagian Pengeluaran");
		pengeluaran_tahunan = inputAngka<double>("Masukkan pengeluaran tahunan Anda saat ini (Rp): ", 0.0, MAKS_RP);
		bagian("Bagian Asumsi");
		asumsi.edit();
	}
	
};

struct Anak{
	string nama;
	int umur_ortu_lahir, umur_kuliah, biaya_pendidikan;
	double total_biaya = 0;
	
	void hitung(int umur_ortu_sekarang, double inflasi){
        int tahun = umur_ortu_lahir + umur_kuliah - umur_ortu_sekarang;
        if(tahun < 0) tahun = 0;
        total_biaya = biaya_pendidikan;
        for(int i = 0; i < tahun; i++) total_biaya *= (1 + inflasi * 0.01);
    }
	
	void edit(){
		cout << "Masukkan nama anak: ";
		getline(cin, nama);   // buffer sudah bersih karena inputAngka membuang sisa baris
		umur_ortu_lahir  = inputAngka<int>("Masukkan usia Anda saat anak ini lahir (tahun): ", 0, 1000);
		umur_kuliah      = inputAngka<int>("Masukkan usia anak saat masuk kuliah (tahun): ", 0, 1000);
		biaya_pendidikan = inputAngka<double>("Masukkan biaya pendidikan saat ini (Rp): ", 0.0, MAKS_RP);
	}
	
	void print(){
		cout << "Nama :" << nama << '\n';
		cout << "Total biaya pendidikan: ";
		outputUang(total_biaya);
		cout << '\n';
	}
};

struct Summary{
	double tabungan = 0, kebutuhan = 0, total_biaya_anak = 0, total_kebutuhan = 0, saldo_akhir = 0;
	int umur_habis = -1;
};

// Deklarasi variabel
Pribadi pribadi;
vector<Anak> daftar_anak;
Summary summary;

// Deklarasi fungsi
void setup();
void rencanaPribadi();
void rencanaAnak();
void tambahAnak();
void summaryPribadi();
void summaryAnak();
void summaryTotal();
void rekomendasi();
double binarySearchInvestasi();
double binarySearchTabungan();
double binarySearchPengeluaran();
int binarySearchUmur();

int main(){
	cout << fixed << setprecision(0);
	
	judulAplikasi("Tabungan Masa Tua"); 
	
	setup();
	
	bool UserKeluar = false, PilihanValid = false;
	while(!UserKeluar){
		summaryTotal();
		
		PilihanValid = false;
		
		while(!PilihanValid){
			bagian("Menu Utama");
			cout << "Command List" << '\n';
			cout << "1. Edit rencana pribadi" << '\n';
			cout << "2. Edit rencana anak" << '\n';
			cout << "0. Exit" << '\n';
			
			int pilihan = inputAngka<int>("Masukkan Pilihan: ", 0, 2);
			
			switch(pilihan){
				case 1:{
					rencanaPribadi();
					PilihanValid = true;
					break;
				}
				case 2:{
					rencanaAnak();
					PilihanValid = true;
					break;
				}
				case 0:{
					PilihanValid = true;
					UserKeluar = true;
					break;
				}
				default:
					cout << "Pilihan Tidak Valid" << '\n';
					break;
			}
		}
	}
	
	return 0;
}

void setup(){
	bagian("Data Pribadi"); 
	pribadi.setup();
	
	bagian("Data Anak"); 
	int jumlah_anak = inputAngka<int>("Masukkan jumlah anak: ", 0, 50);
	
	for(int i = 0; i < jumlah_anak; i++){
		tambahAnak();
	}
}

void rencanaAnak(){
	bool UserKeluar = false, PilihanValid = false;
	while(!UserKeluar){
		summaryAnak();
		
		PilihanValid = false;
		
		while(!PilihanValid){
			bagian("Menu Rencana Anak"); 
			cout << "Command List" << '\n';
			cout << "1. Edit data anak" << '\n';
			cout << "2. Tambah anak" << '\n';
			cout << "3. Hapus anak" << '\n';
			cout << "0. Exit" << '\n';
			
			int pilihan = inputAngka<int>("Masukkan Pilihan: ", 0, 3);
			
			switch(pilihan){
				case 1:{
					bagian("Edit Data Anak");
					if(daftar_anak.empty()){
						cout << "Tidak ada anak untuk diedit" << '\n';
						break;
					}
					
					for(size_t i = 0; i < daftar_anak.size(); i++){
						cout << i + 1 << ". ";
						daftar_anak[i].print();
					}
					
					int idx;
					cout << "Masukkan nomor anak yang diedit: ";
					cin >> idx;
					idx -= 1;
					
					if(idx < 0 || idx >= (int)daftar_anak.size()){
						cout << "Pilih di antara 1 sampai " << daftar_anak.size() << '\n';
					}else{
						daftar_anak.erase(daftar_anak.begin() + idx);
						tambahAnak();
						PilihanValid = true;
					}
					break;
				}
				case 2: {
					bagian("Tambah Data Anak");
					tambahAnak();
					PilihanValid = true;
					break;
				}
				case 3:{
					bagian("Hapus Data Anak");
					if(daftar_anak.empty()){
						cout << "Tidak ada anak untuk dihapus" << '\n';   // sebelumnya tertulis "diedit"
						break;
					}
					
					for(size_t i = 0; i < daftar_anak.size(); i++){
						cout << i + 1 << ". ";
						daftar_anak[i].print();
					}
					
					int idx;
					cout << "Masukkan nomor anak yang dihapus: ";
					cin >> idx;
					idx -= 1;
					
					if(idx < 0 || idx >= (int)daftar_anak.size()){
						cout << "Pilih di antara 1 sampai " << daftar_anak.size() << '\n';
					}else{
						daftar_anak.erase(daftar_anak.begin() + idx);
						PilihanValid = true;
					}
					break;
				}
				case 0:{
					PilihanValid = true;
					UserKeluar = true;
					break;
				}
				default:
					cout << "Pilihan Tidak Valid" << '\n';
					break;
			}
		}
	}
}

void tambahAnak(){
	Anak anak;
	anak.edit();
	anak.hitung(pribadi.umur.umur_sekarang, pribadi.asumsi.inflasi);
	daftar_anak.push_back(anak);
	int idx = daftar_anak.size() - 1;
	while(idx > 0 && daftar_anak[idx].total_biaya < daftar_anak[idx - 1].total_biaya){
		swap(daftar_anak[idx], daftar_anak[idx - 1]);
		idx -= 1;
	}
}

void rencanaPribadi(){
	bool UserKeluar = false, PilihanValid = false;
	while(!UserKeluar){
		summaryPribadi();
		
		PilihanValid = false;
		
		while(!PilihanValid){
			bagian("Menu Rencana Pribadi"); 
			cout << "Command List" << '\n';
			cout << "1. Edit umur" << '\n';
			cout << "2. Edit tabungan" << '\n';
			cout << "3. Edit pengeluaran" << '\n';
			cout << "4. Edit asumsi" << '\n';
			cout << "0. Exit" << '\n';
			
			int pilihan = inputAngka<int>("Masukkan Pilihan: ", 0, 4);
			
			switch(pilihan){
				case 1:
					bagian("Edit Umur");
					pribadi.umur.edit();
					PilihanValid = true;
					break;
				case 2:
					bagian("Edit Tabungan dan Penghasilan");
					pribadi.tabungan.edit();
					PilihanValid = true;
					break;
				case 3:
					bagian("Edit Pengeluaran");
					cin >> pribadi.pengeluaran_tahunan;
					PilihanValid = true;
					break;
				case 4:
					bagian("Edit Asumsi");
					pribadi.asumsi.edit();
					PilihanValid = true;
					break;
				case 0:
					PilihanValid = true;
					UserKeluar = true;
					break;
				default:
					cout << "Pilihan Tidak Valid" << '\n';
					break;
			}
		}
	}
}
	
void summaryAnak(){
	bagian("Ringkasan Rencana Anak"); 
	
	if(daftar_anak.size() <= 0){
		cout << "Anda belum berencana punya anak" << '\n';
		return;
	}
	
	summary.total_biaya_anak = 0;
	int idx = 1;
	for(auto anak: daftar_anak){
		cout << "Anak ke-" << idx << '\n';
		anak.print();
		summary.total_biaya_anak += anak.total_biaya;
		idx += 1;
	}
	
	cout << "Total biaya yang diperlukan untuk mensekolahkan semua anak: ";
	outputUang(summary.total_biaya_anak);
	cout << '\n';
}

void summaryPribadi(){
	bagian("Ringkasan Rencana Pribadi"); 
	
	summary.tabungan = 0;
	summary.kebutuhan = 0;
	
	double idk  = 1 + pribadi.asumsi.inflasi * 0.01;
	double idk2 = 1 + pribadi.asumsi.return_investasi * 0.01;
	int sebelum_pensiun = pribadi.umur.umur_pensiun - pribadi.umur.umur_sekarang;
	int sebelum_mati    = pribadi.umur.umur_mati - pribadi.umur.umur_pensiun;

	double saldo = pribadi.tabungan.tabungan_sekarang;
	double kebutuhan_pensiun = pribadi.pengeluaran_tahunan;

	for(int i = 0; i < sebelum_pensiun; i++){
		saldo = saldo * idk2 + pribadi.tabungan.tabungan_tahunan;
		kebutuhan_pensiun *= idk;
	}
	summary.tabungan = saldo;

	summary.kebutuhan = 0;
	for(int i = 0; i < sebelum_mati; i++){
		summary.kebutuhan += kebutuhan_pensiun;
		
		if(saldo > 0) saldo *= idk2;
		saldo -= kebutuhan_pensiun;
	
		if(saldo < 0 && summary.umur_habis == -1){
			summary.umur_habis = pribadi.umur.umur_pensiun + i;   // tahun ini sudah tidak tertutup penuh
		}
		
		kebutuhan_pensiun *= idk;
	}
	summary.saldo_akhir = saldo;
	
	cout << "Tabungan tekumpul memasuki masa pensiun: ";
	outputUang(summary.tabungan);
	cout << '\n';
	cout << "Total biaya yang diperlukan saat pensiun: ";
	outputUang(summary.kebutuhan);
	cout << '\n';
}

void summaryTotal(){
	summaryPribadi();
	summaryAnak();
	
	summary.total_kebutuhan = summary.total_biaya_anak + summary.kebutuhan;
	
	rekomendasi();
}

void rekomendasi(){
	bagian("Ringkasan Semua dan Rekomendasi"); 
	
	double selisih = summary.saldo_akhir;
	if(selisih >= 0){
		cout << "Dana cukup sampai usia " << pribadi.umur.umur_mati << '\n';
		cout << "Sisa dana: ";
		outputUang(selisih);
		cout << '\n';
		cout << "Tabungan sudah cukup" << '\n';
	}else{
		cout << "Dana habis pada usia " << summary.umur_habis << '\n';
		cout << "Pengeluaran yang tidak tertutup hingga usia " << pribadi.umur.umur_mati << ": ";
		cout << '\n';
		cout << "Rekomendasi: " << '\n';
	
		bool adaSolusi = false;
	
		double inv = binarySearchInvestasi();
		if(inv >= 0){
			cout << "\t- Mencari investasi dengan return " << inv << "% per tahun" << '\n';
			adaSolusi = true;
		}else{
			cout << "\t- Return investasi saja tidak cukup (bahkan 100%)" << '\n';
		}
	
		double tab = binarySearchTabungan();
		if(tab >= 0){
			cout << "\t- Menabung sebesar " << tab << "% dari gaji" << '\n';
			adaSolusi = true;
		}else{
			cout << "\t- Menabung saja tidak cukup (bahkan 100% dari gaji)" << '\n';
		}
	
		double peng = binarySearchPengeluaran();
		if(peng >= 0){
			cout << "\t- Mengurangi pengeluaran tahunan sebesar Rp.";
			outputUang(peng);
			cout << '\n';
			adaSolusi = true;
		}else{
			cout << "\t- Mengurangi pengeluaran saja tidak cukup" << '\n';
		}
	
		int umur = binarySearchUmur();
		if(umur >= 0){
			cout << "\t- Menunda pensiun sampai umur " << umur << '\n';
			adaSolusi = true;
		}else{
			cout << "\t- Menunda pensiun saja tidak cukup" << '\n';
		}
	
		if(!adaSolusi){
			cout << "Tidak ada satu langkah pun yang cukup sendirian. Coba kombinasikan beberapa langkah di atas." << '\n';
		}
	}
}

double binarySearchInvestasi(){
	double l = 0, r = 100, ans = -1, e = 0.001;
	while(r - l >= e){
		double mid = (l + r) / 2;
		double idk = (1 + mid * 0.01);
		double total = pribadi.tabungan.tabungan_sekarang;
		for(int i = 0, sebelum_pensiun = pribadi.umur.umur_pensiun - pribadi.umur.umur_sekarang; i < sebelum_pensiun; i++){
			total *= idk;
			total += pribadi.tabungan.tabungan_tahunan;
		}
		
		if(total >= summary.total_kebutuhan){
			r = mid;
			ans = mid;
		}else{
			l = mid;
		}
	}
	
	if(ans > 100 || ans < 0){
		ans = -1;
	}
	return ans;
}

double binarySearchTabungan(){
	double l = 0, r = 100, ans = -1, e = 0.001;
	double idk = (1 + pribadi.asumsi.return_investasi * 0.01);
	int sebelum_pensiun = pribadi.umur.umur_pensiun - pribadi.umur.umur_sekarang;
	while(r - l >= e){
		double mid = (l + r) / 2;
		double total = pribadi.tabungan.tabungan_sekarang, tabungan_tahunan = pribadi.tabungan.penghasilan_tahunan * mid * 0.01;
		for(int i = 0; i < sebelum_pensiun; i++){
			total *= idk;
			total += tabungan_tahunan;
		}
		
		if(total >= summary.total_kebutuhan){
			r = mid;
			ans = mid;
		}else{
			l = mid;
		}
	}
	
	if(ans > 100 || ans < 0){
		ans = -1;
	}
	
	return ans;
}

double binarySearchPengeluaran(){
	double l = 0, r = pribadi.pengeluaran_tahunan, e = 0.001, ans = -1;
	double idk = (1 + pribadi.asumsi.inflasi * 0.01);
	int sebelum_mati = pribadi.umur.umur_mati - pribadi.umur.umur_pensiun , sebelum_pensiun = pribadi.umur.umur_pensiun - pribadi.umur.umur_sekarang;
	while(r - l >= e){
		double mid = (l + r) / 2;
		double kebutuhan_pensiun = mid, kebutuhan_total = 0;
		for(int i = 0; i < sebelum_pensiun; i++){
			kebutuhan_pensiun *= idk;
		}
		
		for(int i = 0; i < sebelum_mati; i++){
			kebutuhan_total += kebutuhan_pensiun;
			kebutuhan_pensiun *= idk;
		}
		
		if(kebutuhan_total + summary.total_biaya_anak <= summary.tabungan){
			ans = mid;
			l = mid;
		}else{
			r = mid;
		}
	}
	
	if(ans <= 0){
		return -1;
	}
	
	return (pribadi.pengeluaran_tahunan - ans);
}

int binarySearchUmur(){
	int l = pribadi.umur.umur_sekarang, r = pribadi.umur.umur_mati, ans = -1;
	double idk = (1 + pribadi.asumsi.inflasi * 0.01), idk2 = (1 + pribadi.asumsi.return_investasi * 0.01);
	
	while(l <= r){
		int mid = (l + r) / 2;
		
		int sebelum_mati = pribadi.umur.umur_mati - mid, sebelum_pensiun = mid - pribadi.umur.umur_sekarang;
		
		double total = pribadi.tabungan.tabungan_sekarang;
		double kebutuhan_pensiun = pribadi.pengeluaran_tahunan, total_kebutuhan = 0;
		for(int i = 0; i < sebelum_pensiun; i++){
			total *= idk2;
			kebutuhan_pensiun *= idk;
			total += pribadi.tabungan.tabungan_tahunan;
		}
		
		for(int i = 0; i < sebelum_mati; i++){
			total_kebutuhan += kebutuhan_pensiun;
			kebutuhan_pensiun *= idk;
		}
		
		if(total >= total_kebutuhan + summary.total_biaya_anak){
			ans = mid;
			r = mid - 1;
		}else{
			l = mid + 1;
		}
	}
	
	if(ans >= pribadi.umur.umur_mati){
		return -1;
	}
	
	return ans;
}
