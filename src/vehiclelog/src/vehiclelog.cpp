#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream> 
#include "../../vehiclelog/header/vehiclelog.h"
//#include "../../vehiclelogapp/src/vehiclelogapp.cpp"

#ifdef _WIN32
// Windows-specific headers
#include <conio.h>
#include <windows.h>
#else
// Linux-specific headers
#include <termios.h>
#include <unistd.h>
#endif

using namespace Hakan::Vehiclelog;
using namespace std;

int gotoxy(int x, int y);
int drawBox(int x, int y, int width, int height);

struct Vehicle {
	char brand[20];
	char model[50];
	char year[5];
	char plateNumber[50];
	char insuranceInformation[100];
	int firstMil;
};


int readVehicleFile(const string& filename) {
	FILE* dosya = fopen(filename.c_str(), "rb");
	if (dosya != nullptr) {
		Vehicle vehicle;
		while (fread(&vehicle, sizeof(Vehicle), 1, dosya ) == 1) {
			system("cls");
			drawBox(2, 5, 50, 20);
			gotoxy(11, 8);
			cout << "Brand: " << vehicle.brand << endl;
			gotoxy(11, 9);
			cout << "Model: " << vehicle.model << endl;
			gotoxy(11, 10);
			cout << "Year: " << vehicle.year << endl;
			gotoxy(11, 11);
			cout << "Plate Number: " << vehicle.plateNumber << endl;

			if (strlen(vehicle.insuranceInformation) < 15) {
				gotoxy(11, 12);
				cout << "Insurance Information: " << vehicle.insuranceInformation << endl;

				gotoxy(11, 13);
				cout << "------------------------" << endl;
				gotoxy(11, 17);
				cout << "Press Enter To See Other Car" << endl;
			}
			else {
				gotoxy(11, 12);
				cout << "Insurance Information: " << string(vehicle.insuranceInformation, 15) << endl;
				string remainingText = vehicle.insuranceInformation + 15;

				gotoxy(11, 13);
				cout << remainingText << endl;

				gotoxy(11, 14);
				cout << "------------------------" << endl;
				gotoxy(11, 17);
				cout << "Press Enter To See Other Car" << endl;
			}


			_getch();
		}
	}
	else {
		cout << "There is nothing to see" << endl;
		return -1;
	}
	fclose(dosya);
	return 0;
}

int writeVehiclefile(const Vehicle& vehicle, const string& filename) {
	FILE* dosya = fopen(filename.c_str(), "a + b");
	if (dosya != nullptr) {
		fwrite(&vehicle, sizeof(Vehicle), 1, dosya);
		fclose(dosya);
	}
	return 0;
}

int removeVehicle(const string& filename, const string& plate) {
	FILE* dosya = fopen(filename.c_str(), "r+b");
	if (dosya != nullptr) {
		FILE* tempFile = fopen("temp.bin", "a+b");

		Vehicle vehicle;

		while (fread(&vehicle, sizeof(Vehicle), 1, dosya) == 1) {
			if (vehicle.brand == plate) {
				// Set all fields to 0 or appropriate default values
				vehicle.brand == "";
				vehicle.model == "";
				vehicle.year == 0;
				vehicle.plateNumber == "";
				vehicle.insuranceInformation == "";
				gotoxy(11, 12);
				cout << "Vehicle removed successfully." << endl;
				_getch();
				continue; 
			}

			fwrite(&vehicle, sizeof(Vehicle), 1, tempFile);
		}

		fclose(dosya);
		fclose(tempFile);

		remove(filename.c_str());
		rename("temp.bin", filename.c_str());

		return 0;
	}
	else {
		cout << "File could not be opened." << endl;
		_getch();
		return -1;
	}
}

int updateVehiclefunction(const string& filename, const string& plate) {
	system("cls");
	drawBox(2, 5, 50, 20);

	FILE* dosya = fopen(filename.c_str(), "r+b");
	if (dosya != nullptr) {
		FILE* tempFile = fopen("temp.bin", "a+b");

		

		char newbrand[20];
		char newmodel[50];
		char newyear[5];
		char newplateNumber[50];
		char newinsuranceInformation[100];

		Vehicle vehicle;

		while (fread(&vehicle, sizeof(Vehicle), 1, dosya) == 1) {
			if (vehicle.brand == plate) {;
				
				gotoxy(11, 8);
				cout << "Brand [" << vehicle.brand << "]: ";
				
				cin.getline(newbrand, sizeof(newbrand));
				strcpy(vehicle.brand, newbrand);  

				gotoxy(11, 9);
				cout << "Model [" << vehicle.model << "]: ";
				cin.getline(newmodel, sizeof(newmodel));
				strcpy(vehicle.model, newmodel);

				gotoxy(11, 10);
				cout << "Year [" << vehicle.year << "]: ";
				cin.getline(newyear, sizeof(newyear));
				strcpy(vehicle.year, newyear);

				gotoxy(11, 11);
				cout << "Plate Number [" << vehicle.plateNumber << "]: ";
				cin.getline(newplateNumber, sizeof(newplateNumber));
				strcpy(vehicle.plateNumber, newplateNumber);

				gotoxy(11, 12);
				cout << "Insurance Information [" << vehicle.insuranceInformation << "]: ";
				cin.getline(newinsuranceInformation, sizeof(newinsuranceInformation));
				strcpy(vehicle.insuranceInformation, newinsuranceInformation);

				gotoxy(11, 14);
				cout << "Vehicle updated successfully." << endl;
				_getch();
			}

			fwrite(&vehicle, sizeof(Vehicle), 1, tempFile);
		}

		fclose(dosya);
		fclose(tempFile);

		remove(filename.c_str());
		rename("temp.bin", filename.c_str());

		return 0;
	}
	else {
		cout << "File could not be opened." << endl;
		_getch();
		return -1;
	}
}

int addVehicle() {
	system("cls");
	drawBox(2, 5, 50, 20);
	gotoxy(10, 6);

	Vehicle vehicle;
	cout << "------ Adding Vehicle ------" << endl;

	gotoxy(11, 8);
	cout << "Brand: ";
	cin.getline(vehicle.brand, sizeof(vehicle.brand));

	gotoxy(11, 9);
	cout << "Model: ";
	cin.getline(vehicle.model, sizeof(vehicle.model));

	gotoxy(11, 10);
	cout << "Year: ";
	cin.getline(vehicle.year, sizeof(vehicle.year));

	gotoxy(11, 11);
	cout << "Plate Number: ";
	cin.getline(vehicle.plateNumber, sizeof(vehicle.plateNumber));

	gotoxy(11, 12);
	cout << "Insurance Information: ";
	cin.getline(vehicle.insuranceInformation, sizeof(vehicle.insuranceInformation));

    vehicle.firstMil = 0;

	writeVehiclefile(vehicle, "vehicle.bin");

	return 0;

}

int updateVehicle() {
	system("cls"); // Windows 
	// system("clear"); // Linux 
	drawBox(2, 5, 50, 20);
	gotoxy(10, 8);

	string plateToUpdate;
	cout << "Enter The Plate Number Of ";

	gotoxy(10, 9);
	cout << "The Vehicle To Update: ";
	getline(cin, plateToUpdate);

	updateVehiclefunction("vehicle.bin", plateToUpdate);

	return 0;

}

int deleteVehicle() {
	system("cls"); // Windows 
	// system("clear"); // Linux 
	drawBox(2, 5, 50, 20);
	gotoxy(10, 8);

	string plateToDelete;
	cout << "Enter The Plate Number Of " ;

	gotoxy(10, 9);
	cout << "The Vehicle To Delete: ";
	getline(cin, plateToDelete);

	removeVehicle("vehicle.bin", plateToDelete);

	return 0;

}

int listVehicle() {
	system("cls"); // Ekraný temizle
    drawBox(2, 5, 50, 20);
    gotoxy(10, 6);
    cout << "------ List of Vehicles ------" << endl;

	readVehicleFile("vehicle.bin");

    return 0;
}

int logMilageFunc(const string& filename, const string& plate) {
	system("cls");
	drawBox(2, 5, 50, 20);

	FILE* dosya = fopen(filename.c_str(), "r+b");
	if (dosya != nullptr) {
		Vehicle vehicle;

		while (fread(&vehicle, sizeof(Vehicle), 1, dosya) == 1) {
			if (vehicle.brand == plate) {
	
					int newFirstMil;
					gotoxy(11, 11);
					cout << "Enter Your Last Mileage: ";
					cin >> newFirstMil;
					gotoxy(11, 13);
					cout << "You've traveled this many miles: " << newFirstMil -vehicle.firstMil  ;
					vehicle.firstMil = newFirstMil;
					_getch();
				
				fseek(dosya, -sizeof(Vehicle), SEEK_CUR);
				fwrite(&vehicle, sizeof(Vehicle), 1, dosya);
				fseek(dosya, 0, SEEK_CUR);
			}
		}
		//cout << "First Mileage: ";
		//cin >> vehicle.firstMil;
		fclose(dosya);

		return 0;

	}
	else {
		cout << "File could not be opened." << endl;
		_getch();
		return -1;
	}
}

int readMilageFile(const string& filename) {
	FILE* dosya = fopen(filename.c_str(), "rb");
	if (dosya != nullptr) {
		Vehicle vehicle;
		while (fread(&vehicle, sizeof(Vehicle), 1, dosya) == 1) {
			system("cls");
			drawBox(2, 5, 50, 20);
			gotoxy(11, 8);
			cout << vehicle.model << " Miles is " << vehicle.firstMil << endl;
			getch();
		}
	}
	return 0;
}

int logMilage(){
	system("cls"); // Ekraný temizle
	drawBox(2, 5, 50, 20);
	gotoxy(10, 6);

	string plateToDelete;
	
	cout << "The Vehicle To Update Miles: ";
	getline(cin, plateToDelete);

	logMilageFunc("vehicle.bin", plateToDelete);

	return 0;
}

int listMilage() {
	system("cls"); // Ekraný temizle
	drawBox(2, 5, 50, 20);
	gotoxy(10, 6);
	cout << "------ List of Vehicles ------" << endl;

	readMilageFile("vehicle.bin");

	return 0;
}
