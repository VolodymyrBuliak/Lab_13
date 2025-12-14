#include "LightSensor.h"
#include "SensorException.h"

LightSensor::LightSensor(string m, string l, int s) 
    : Sensor(m, l), sensitivity(s) {
    if (s < 0) {
        throw SensorException("Error: Sensitivity cannot be negative!");
    }
}

void LightSensor::printInfo() const {
    cout << "[Light Sensor] Model: " << model 
         << ", Loc: " << location 
         << ", Sensitivity: " << sensitivity << " Lux" << endl;
}

void LightSensor::saveToFile(ofstream& out) const {
    out << "LIGHT " << model << " " << location << " " << sensitivity << endl;
}

void LightSensor::readFromFile(ifstream& in) {
    in >> model >> location >> sensitivity;
}