#include <iostream>
#include <vector>
using namespace std;

struct Umur{
	int umur_sekarang, umur_pensiun, umur_mati;
	
	void edit(){
		cout << "Masukkan usia Anda saat ini (tahun): ";
		cin >> umur_sekarang;
		cout << "Masukkan target usia pensiun Anda (tahun): ";
		cin >> umur_pensiun;
		cout << "Masukkan perkiraan usia harapan hidup Anda (tahun): ";
		cin >> umur_mati;
	}
};

struct Tabungan{
	double tabungan_sekarang, penghasilan_tahunan, rate_tabungan, tabungan_tahunan;
	
	void edit(){
		cout << "Masukkan jumlah tabungan Anda saat ini (Rp): ";
		cin >> tabungan_sekarang;
		cout << "Masukkan penghasilan tahunan Anda (Rp): ";
		cin >> penghasilan_tahunan;
		cout << "Masukkan persentase penghasilan yang Anda tabung (%): ";
		cin >> rate_tabungan;
		
		tabungan_tahunan = rate_tabungan * 0.01 * penghasilan_tahunan;
	}
};

struct Asumsi{
	double return_investasi, inflasi, kenaikan_gaji;
	
	void edit(){
		cout << "Masukkan perkiraan return investasi per tahun (%): ";
		cin >> return_investasi;
		cout << "Masukkan perkiraan tingkat inflasi per tahun (%): ";
		cin >> inflasi;
		cout << "Masukkan perkiraan kenaikan gaji per tahun (%): ";
		cin >> kenaikan_gaji;
	}
};

struct Pribadi{
	Umur umur;
	Tabungan tabungan;
	double pengeluaran_tahunan;
	Asumsi asumsi;
	
	void setup(){
		umur.edit();
		tabungan.edit();
		cout << "Masukkan pengeluaran tahunan Anda saat ini (Rp): ";
		cin >> pengeluaran_tahunan;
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
		cin.ignore();
		getline(cin, nama);
		cout << "Masukkan usia Anda saat anak ini lahir (tahun): ";
		cin >> umur_ortu_lahir;
		cout << "Masukkan usia anak saat masuk kuliah (tahun): ";
		cin >> umur_kuliah;
		cout << "Masukkan biaya pendidikan saat ini (Rp): ";
		cin >> biaya_pendidikan;
	}
	
	void print(){
		cout << "Nama :" << nama << '\n';
		cout << "Total biaya pendidikan: " << total_biaya << '\n';
	}
};

struct Summary{
	double tabungan = 0, kebutuhan = 0, total_biaya_anak = 0, total_kebutuhan = 0;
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
	setup();
	
	bool UserKeluar = false, PilihanValid = false;
	while(!UserKeluar){
		summaryTotal();
		
		PilihanValid = false;
		
		while(!PilihanValid){
			cout << "Command List" << '\n';
			cout << "1. Edit rencana pribadi" << '\n';
			cout << "2. Edit rencana anak" << '\n';
			cout << "0. Exit" << '\n';
			
			short pilihan;
			cout << "Masukkan Pilihan: ";
			cin >> pilihan;
			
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
	pribadi.setup();
	
	int jumlah_anak;
	cin >> jumlah_anak;
	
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
			cout << "Command List" << '\n';
			cout << "1. Edit data anak" << '\n';
			cout << "2. Tambah anak" << '\n';
			cout << "3. Hapus anak" << '\n';
			cout << "0. Exit" << '\n';
			
			short pilihan;
			cout << "Masukkan Pilihan: ";
			cin >> pilihan;
			
			switch(pilihan){
				case 1:{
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
					tambahAnak();
					PilihanValid = true;
					break;
				}
				case 3:{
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
				cout << "Command List" << '\n';
				cout << "1. Edit umur" << '\n';
				cout << "2. Edit tabungan" << '\n';
				cout << "3. Edit pengeluaran" << '\n';
				cout << "4. Edit asumsi" << '\n';
				cout << "0. Exit" << '\n';
				
				short pilihan;
				cout << "Masukkan Pilihan: ";
				cin >> pilihan;
				
				switch(pilihan){
					case 1:
						pribadi.umur.edit();
						PilihanValid = true;
						break;
					case 2:
						pribadi.tabungan.edit();
						PilihanValid = true;
						break;
					case 3:
						cin >> pribadi.pengeluaran_tahunan;
						PilihanValid = true;
						break;
					case 4:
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
	summary.total_biaya_anak = 0;
	int idx = 1;
	for(auto anak: daftar_anak){
		cout << "Anak ke-" << idx << '\n';
		anak.print();
		summary.total_biaya_anak += anak.total_biaya;
		idx += 1;
	}
}

void summaryPribadi(){
	summary.tabungan = 0;
	summary.kebutuhan = 0;
	
	double idk = (1 + pribadi.asumsi.inflasi * 0.01), idk2 = (1 + pribadi.asumsi.return_investasi * 0.01);
	summary.tabungan = pribadi.tabungan.tabungan_sekarang;
	double kebutuhan_pensiun = pribadi.pengeluaran_tahunan;
	for(int i = 0, sebelum_pensiun = pribadi.umur.umur_pensiun - pribadi.umur.umur_sekarang; i < sebelum_pensiun; i++){
		summary.tabungan *= idk2;
		kebutuhan_pensiun *= idk;
		summary.tabungan += pribadi.tabungan.tabungan_tahunan;
	}
	
	for(int i = 0, sebelum_mati = pribadi.umur.umur_mati - pribadi.umur.umur_pensiun; i < sebelum_mati; i++){
		summary.kebutuhan += kebutuhan_pensiun;
		kebutuhan_pensiun *= idk;
	}
	
	cout << "Tabungan tekumpul memasuki masa pensiun: " << summary.tabungan << '\n';
	cout << "Total biaya yang diperlukan saat pensiun: " << summary.kebutuhan << '\n';
}

void summaryTotal(){
	summaryPribadi();
	summaryAnak();
	
	summary.total_kebutuhan = summary.total_biaya_anak + summary.kebutuhan;
	
	rekomendasi();
}

void rekomendasi(){
	double selisih = summary.tabungan - summary.total_kebutuhan;
	if(selisih >= 0){
		cout << "Kelebihan: " << selisih << '\n';
		cout << "Tabungan sudah cukup" << '\n';
	}else{
		cout << "Kekurangan: " << -selisih << '\n';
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
			cout << "\t- Mengurangi pengeluaran tahunan sebesar Rp." << peng << '\n';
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
