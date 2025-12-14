#ifndef LIGHTSENSOR_H
#define LIGHTSENSOR_H

#include "Sensor.h"

class LightSensor : public Sensor {
private:
    int sensitivity; 

public:
    LightSensor(string m = "", string l = "", int s = 0);

    void printInfo() const override;
    void saveToFile(ofstream& out) const override;
    void readFromFile(ifstream& in) override;

    string operator+(const string& prefix) {
        return prefix + " " + model;
    }
};

#endif