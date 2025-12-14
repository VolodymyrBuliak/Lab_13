#ifndef TEMPERATURESENSOR_H
#define TEMPERATURESENSOR_H

#include "Sensor.h"
#include "SensorException.h"

class TemperatureSensor : public Sensor {
private:
    double minRange;
    double maxRange;

public:
    TemperatureSensor(string m = "", string l = "", double min = 0, double max = 0);

    void printInfo() const override;
    void saveToFile(ofstream& out) const override;
    void readFromFile(ifstream& in) override;
};

#endif