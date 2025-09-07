#ifndef __TRUCK_H__
#define __TRUCK_H__

#include "Vehicle.h"

// This class represents a truck object in parking lot
class Truck : public Vehicle {

public:

	Truck() : Vehicle() {
		type = TypeTruck;
	}

	virtual long long getParkingFee(time_t exitTime);

};

#endif // __TRUCK_H__

