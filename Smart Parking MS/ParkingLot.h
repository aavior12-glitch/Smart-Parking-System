#ifndef __PARKINGLOT_H__
#define __PARKINGLOT_H__

#include "Vehicle.h"
#include "Car.h"
#include "Motorcycle.h"
#include "Truck.h"
#include <fstream>

using namespace std;

// מחלקה זו מאחסנת/מנהלת את החניון
class ParkingLot {

public:

	bool ready = false; // האם החניון מאותחל?

	vector<Car> cars;
	vector<Motorcycle> motorcycles;
	vector<Truck> trucks;

	int carSlots = 0;
	int motorcycleSlots = 0;
	int truckSlots = 0;

	ParkingLot() {}
	~ParkingLot();
	void FreeAllData();

	bool operator+(Car const& vehicle);
	bool operator-(Car const& vehicle);
	bool operator+(Motorcycle const& vehicle);
	bool operator-(Motorcycle const& vehicle);
	bool operator+(Truck const& vehicle);
	bool operator-(Truck const& vehicle);

	bool vehicleEntry(string vehicleInfo);
	bool vehicleExit(string vehicleInfo);

	bool save(string fileName);
	bool load(string fileName);

	void showStatus();
	void showStatus(time_t timet);

};

#endif // __PARKINGLOT_H__
