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
	double tabungan_sekarang, penghasilan_bulanan, rate_tabungan, tabungan_bulanan;
	
	void edit(){
		cout << "Masukkan jumlah tabungan Anda saat ini (Rp): ";
		cin >> tabungan_sekarang;
		cout << "Masukkan penghasilan bulanan Anda (Rp): ";
		cin >> penghasilan_bulanan;
		cout << "Masukkan persentase penghasilan yang Anda tabung (%): ";
		cin >> rate_tabungan;
		
		tabungan_bulanan = rate_tabungan * penghasilan_bulanan;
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
	double pengeluaran_bulanan;
	Asumsi asumsi;
};

struct Anak{
	
};

struct Summary{
	
};

void setup();
void rencanaPribadi();
void rencanaAnak();
void summary();
void summaryAnak();
void summaryPribadi();
void tambahAnak();
void editAnak(int);
void hapusAnak(int);
int nilaiMasaDepan(int, int);
void UrutkanAnak();

int main(){
	setup();
	
	bool UserKeluar = false, PilihanValid = false;
	while(!UserKeluar){
//		summary();
		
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
				case 1:
//					rencanaPribadi();
					PilihanValid = true;
					break;
				case 2:
//					rencanaAnak();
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
	
	return 0;
}

void setup(){
	
}
