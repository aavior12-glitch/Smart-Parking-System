#ifndef __CAR_H__
#define __CAR_H__

#include "Vehicle.h"

// This class represents a car object in parking lot
class Car : public Vehicle {

public:

	Car() : Vehicle() {
		type = TypeCar;
	}

	virtual long long getParkingFee(time_t exitTime);

};

#endif // __CAR_H__

