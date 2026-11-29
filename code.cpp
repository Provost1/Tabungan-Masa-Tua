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
		cin >> nama;
		cin >> umur_ortu_lahir;
		cin >> umur_kuliah;
		cin >> biaya_pendidikan;
	}
};

struct Summary{
	double tabungan = 0, kebutuhan = 0, total_biaya_anak = 0;
};

// Deklarasi
Pribadi pribadi;
vector<Anak> daftar_anak;
Summary summary;


void setup();
void rencanaPribadi();
void rencanaAnak();
void tambahAnak();
void summaryPribadi();
void summaryAnak();
void summaryTotal();
void rekomendasi();
//int nilaiMasaDepan(int, int);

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
											
					int idx;
					cin >> idx;
					idx -= 1;
					
					if(idx < 0 || idx >= daftar_anak.size()){
						printf("Pilih di antara %d sampai %d", 1, daftar_anak.size());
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
						cout << "Tidak ada anak untuk diedit" << '\n';
						break;
					}
											
					int idx;
					cin >> idx;
					idx -= 1;
					
					if(idx < 0 || idx >= daftar_anak.size()){
						printf("Pilih di antara %d sampai %d", 1, daftar_anak.size());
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
	//					rencanaAnak();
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
	
	for(auto anak: daftar_anak){
		summary.total_biaya_anak += anak.total_biaya;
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
	}
}

void summaryTotal(){
	summaryPribadi();
	summaryAnak();
	rekomendasi();
}

void rekomendasi(){
	
}
