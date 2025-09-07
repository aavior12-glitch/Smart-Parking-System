#include "ParkingLot.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// משחרר את כל הנתונים של האובייקט
ParkingLot::~ParkingLot() {
	FreeAllData();
}

// מאפס את כל הנתונים של האובייקט
// יש לקרוא לזה לפני טעינת נתונים מקובץ
void ParkingLot::FreeAllData() {
	cars.clear();
	motorcycles.clear();
	trucks.clear();
	ready = false;
	carSlots = 0;
	motorcycleSlots = 0;
	truckSlots = 0;
}


// הוספת רכב מסוג Car לחניון
bool ParkingLot::operator+(Car const& vehicle) {
	if (false == ready) return false;
	if (cars.size() >= carSlots) {
		cout << "No more free slot for car" << endl;
		return false;
	}
	for (vector<Car>::iterator iter = cars.begin(); iter < cars.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			cout << "There is a car with duplicate license plate" << endl;
			return false;
		}
	}
	cars.push_back(vehicle);
	return true;
}


// הסרת רכב מסוג Car מהחניון
bool ParkingLot::operator-(Car const& vehicle) {
	if (false == ready) return false;
	for (vector<Car>::iterator iter = cars.begin(); iter < cars.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			long long fee = iter->getParkingFee(vehicle.exitTime);
			if (fee <= 0) {
				cout << "no fee is charged." << endl;
				cout << "The car has left the parking lot. Fee = 0" << endl;
			}
			else {
				cout << "The car has left the parking lot. Fee = " << fee << " ILS" << endl;
			}
			cars.erase(iter);
			return true;
		}
	}
	cout << " Car not found!" << endl;
	return false;
}


// הוספת רכב מסוג Motorcycle לחניון
bool ParkingLot::operator+(Motorcycle const& vehicle) {
	if (false == ready) return false;
	if (motorcycles.size() >= motorcycleSlots) {
		cout << "No more free slot for motorcycle" << endl;
		return false;
	}
	for (vector<Motorcycle>::iterator iter = motorcycles.begin(); iter < motorcycles.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			cout << "There is a motorcycle with duplicate license plate" << endl;
			return false;
		}
	}
	motorcycles.push_back(vehicle);
	return true;
}


// הסרת רכב מסוג Motorcycle מהחניון
bool ParkingLot::operator-(Motorcycle const& vehicle) {
	if (false == ready) return false;
	for (vector<Motorcycle>::iterator iter = motorcycles.begin(); iter < motorcycles.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			long long fee = iter->getParkingFee(vehicle.exitTime);
			if (fee <= 0) {
				cout << "no fee is charged." << endl;
				cout << "The motorcycle has left the parking lot. Fee = 0" << endl;
			}
			else {
				cout << "The motorcycle has left the parking lot. Fee = " << fee << " ILS" << endl;
			}
			motorcycles.erase(iter);
			return true;
		}
	}
	cout << "Motorcycle not found!" << endl;
	return false;
}


// הוספת רכב מסוג Truck לחניון
bool ParkingLot::operator+(Truck const& vehicle) {
	if (false == ready) return false;
	if (trucks.size() >= truckSlots) {
		cout << "No more free slot for truck!" << endl;
		return false;
	}
	for (vector<Truck>::iterator iter = trucks.begin(); iter < trucks.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			cout << "There is a truck with duplicate license plate" << endl;
			return false;
		}
	}
	trucks.push_back(vehicle);
	return true;
}


// הסרת רכב מסוג Truck מהחניון
bool ParkingLot::operator-(Truck const& vehicle) {
	if (false == ready) return false;
	for (vector<Truck>::iterator iter = trucks.begin(); iter < trucks.end(); iter++) {
		if (vehicle.licensePlate.compare((*(iter)).licensePlate) == 0) {
			long long fee = iter->getParkingFee(vehicle.exitTime);
			if (fee <= 0) {
				cout << " no fee is charged." << endl;
				cout << "The truck has left the parking lot. Fee = 0" << endl;
			}
			else {
				cout << "The truck has left the parking lot. Fee = " << fee << " ILS" << endl;
			}
			trucks.erase(iter);
			return true;
		}
	}
	cout << "Truck not found!" << endl;
	return false;
}

// שמירת נתוני החניון לקובץ
bool ParkingLot::save(string fileName) {
	if (false == ready) return false;
	ofstream filePL(fileName);
	if (filePL.is_open()) {
		filePL << "Cars: " << carSlots << endl;
		filePL << "Motorcycles: " << motorcycleSlots << endl;
		filePL << "Trucks: " << truckSlots << endl;
		for (vector<Car>::iterator iter = cars.begin(); iter < cars.end(); iter++) {
			filePL << "Car " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
		}
		for (vector<Motorcycle>::iterator iter = motorcycles.begin(); iter < motorcycles.end(); iter++) {
			filePL << "Motorcycle " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
		}
		for (vector<Truck>::iterator iter = trucks.begin(); iter < trucks.end(); iter++) {
			filePL << "Truck " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
		}
		cout << "File saved successfully!" << endl;
		filePL.close();
		return true;
	}
	else {
		cout << "Cannot save data to file!" << endl;
		return false;
	}
}

// טעינת נתונים מקובץ
bool ParkingLot::load(string fileName) {
	FreeAllData();
	ifstream filePL(fileName);
	if (filePL.is_open()) {
		string line;

		int carsl = -1, motorcyclesl = -1, trucksl = -1;
		for (int i = 0; i < 3; i++) {
			if (!getline(filePL, line)) break;
			vector<string> res = Utils::splitStringIntoKeyAndValue(line, 1);
			if (res.size() != 2) break;
			int t = stoi(res[1]);
			if (t < 0) break;
			if (res[0].compare("CARS:") == 0)
				carsl = t;
			else if (res[0].compare("MOTORCYCLES:") == 0)
				motorcyclesl = t;
			else if (res[0].compare("TRUCKS:") == 0)
				trucksl = t;
		}
		if ((carsl < 0) || (motorcyclesl < 0) || (trucksl < 0)) {
			filePL.close();
			return false;
		}
		carSlots = carsl;
		motorcycleSlots = motorcyclesl;
		truckSlots = trucksl;
		ready = true;

		while (getline(filePL, line)) {
			vector<string> res = Utils::splitStringIntoKeyAndValue(line, 2);
			if (res.size() != 3) continue;
			time_t timet;
			if (false == Utils::getTimeFromString(res[2], timet)) continue;
			if (res[0].compare("CAR") == 0) {
				Car newCar;
				newCar.licensePlate = res[1];
				newCar.entryTime = timet;
				*this + newCar;
			}
			else if (res[0].compare("MOTORCYCLE") == 0) {
				Motorcycle newMotorcycle;
				newMotorcycle.licensePlate = res[1];
				newMotorcycle.entryTime = timet;
				*this + newMotorcycle;
			}
			else if (res[0].compare("TRUCK") == 0) {
				Truck newTruck;
				newTruck.licensePlate = res[1];
				newTruck.entryTime = timet;
				*this + newTruck;
			}
		}

		cout << "File loaded successfully!" << endl;
		filePL.close();
		return true; //so tthat uis the same lavele of carizma so we can do it all ober agian cuz that whatwe do f o u 
	}
	else {
		cout << "Cannot load data from file!" << endl;
		return false;
	}
}// הצגת מצב החניון
void ParkingLot::showStatus() {
	time_t timenow;
	time(&timenow);
	showStatus(timenow);
}

// הצגת מצב החניון לזמן מסוים
void ParkingLot::showStatus(time_t timet) {
	long long totalTime = 0;
	long long totalFee = 0;
	long long fee;
	cout << "List of vehicles:" << endl;
	for (vector<Car>::iterator iter = cars.begin(); iter < cars.end(); iter++) {
		fee = iter->getParkingFee(timet);
		if (fee > 0) {
			cout << "Car " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
			totalFee += fee;
			totalTime += iter->getParkingHours(timet);
		}
		else cout << "*** Car " << iter->licensePlate << " has not enough parking time, no fee is charged." << endl;
	}
	for (vector<Motorcycle>::iterator iter = motorcycles.begin(); iter < motorcycles.end(); iter++) {
		fee = iter->getParkingFee(timet);
		if (fee > 0) {
			cout << "Motorcycle " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
			totalFee += fee;
			totalTime += iter->getParkingHours(timet);
		}
		else cout << "*** Motorcycle " << iter->licensePlate << " has enough parking time, no fee is charged." << endl;
	}
	for (vector<Truck>::iterator iter = trucks.begin(); iter < trucks.end(); iter++) {
		fee = iter->getParkingFee(timet);
		if (fee > 0) {
			cout << "Truck " << iter->licensePlate << " " << Utils::getStringFromTime(iter->entryTime) << endl;
			totalFee += fee;
			totalTime += iter->getParkingHours(timet);
		}
		else cout << "*** Truck " << iter->licensePlate << " has enough parking time, no fee is charged." << endl;
	}
	cout << endl;
	cout << "Number of parked vehicles: " << cars.size() + motorcycles.size() + trucks.size() << endl;
	cout << "Available spot for cars: " << carSlots - cars.size() << endl;
	cout << "Available spot for motorcycles: " << motorcycleSlots - motorcycles.size() << endl;
	cout << "Available spot for trucks: " << truckSlots - trucks.size() << endl;
	cout << "Accumulated Time: " << totalTime << " hrs" << endl;
	cout << "Total parking fee: " << totalFee << " ILS" << endl;
}

// כניסת רכב לחניון
bool ParkingLot::vehicleEntry(string vehicleInfo) {
	vector<string> res = Utils::splitStringIntoKeyAndValue(vehicleInfo, 2);
	time_t timet;
	if (res.size() == 2) {
		time(&timet);
	}
	else if (res.size() == 3) {
		if (false == Utils::getTimeFromString(res[2], timet)) {
			cout << "Time is not valid!" << endl;
			return false;
		}
	}
	else {
		cout << "Information in wrong format!" << endl;
		return false;
	}
	bool addResult;
	if (res[0].compare("CAR") == 0) {
		Car newCar;
		newCar.licensePlate = res[1];
		newCar.entryTime = timet;
		addResult = *this + newCar;
	}
	else if (res[0].compare("MOTORCYCLE") == 0) {
		Motorcycle newMotorcycle;
		newMotorcycle.licensePlate = res[1];
		newMotorcycle.entryTime = timet;
		addResult = *this + newMotorcycle;
	}
	else if (res[0].compare("TRUCK") == 0) {
		Truck newTruck;
		newTruck.licensePlate = res[1];
		newTruck.entryTime = timet;
		addResult = *this + newTruck;
	}
	else {
		cout << "Unknown vehicle type!" << endl;
		return false;
	}
	if (addResult) {
		cout << "Vehicle successfully added to the parking lot." << endl;
	}
	return true;
}

// יציאת רכב מהחניון
bool ParkingLot::vehicleExit(string vehicleInfo) {
	vector<string> res = Utils::splitStringIntoKeyAndValue(vehicleInfo, 2);
	time_t timet;
	if (res.size() == 2) {
		time(&timet);
	}
	else if (res.size() == 3) {
		if (false == Utils::getTimeFromString(res[2], timet)) {
			cout << "Time is not valid!" << endl;
			return false;
		}
	}
	else {
		cout << "Information in wrong format!" << endl;
		return false;
	}
	if (res[0].compare("CAR") == 0) {
		Car exitCar;
		exitCar.licensePlate = res[1];
		exitCar.exitTime = timet;
		*this - exitCar;
	}
	else if (res[0].compare("MOTORCYCLE") == 0) {
		Motorcycle exitMotorcycle;
		exitMotorcycle.licensePlate = res[1];
		exitMotorcycle.exitTime = timet;
		*this - exitMotorcycle;
	}
	else if (res[0].compare("TRUCK") == 0) {
		Truck exitTruck;
		exitTruck.licensePlate = res[1];
		exitTruck.exitTime = timet;
		*this - exitTruck;
	}
	else {
		cout << "Unknown vehicle type!" << endl;
		return false;
	}
	return true;
}
