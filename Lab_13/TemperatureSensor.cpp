#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(string m, string l, double min, double max)
    : Sensor(m, l), minRange(min), maxRange(max) {
    if (min > max) {
        throw SensorException("Error: Min range cannot be greater than Max range!"); 
    }
}

void TemperatureSensor::printInfo() const {
    cout << "[Temp Sensor] Model: " << model 
         << ", Loc: " << location 
         << ", Range: " << minRange << " to " << maxRange << " C" << endl;
}

void TemperatureSensor::saveToFile(ofstream& out) const {
    out << "TEMP " << model << " " << location << " " << minRange << " " << maxRange << endl;
}

void TemperatureSensor::readFromFile(ifstream& in) {
    in >> model >> location >> minRange >> maxRange;
}