#include <iostream>
#include <vector>
using namespace std;

struct Pribadi{
	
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
//	setup();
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
