#ifndef __MOTOCYCLE_H__
#define __MOTOCYCLE_H__

#include "Vehicle.h"

// This class represents a motorcycle object in parking lot
class Motorcycle : public Vehicle {

public:

	Motorcycle() : Vehicle() {
		type = TypeMotorcycle;
	}

	virtual long long getParkingFee(time_t exitTime);

};

#endif // __MOTOCYCLE_H__

