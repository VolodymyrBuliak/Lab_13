#ifndef SENSOR_H
#define SENSOR_H

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Sensor {
protected:
    string model;
    string location;

public:
    Sensor(string m, string l) : model(m), location(l) {}
    virtual ~Sensor() {}

    virtual void printInfo() const = 0;

    virtual void saveToFile(ofstream& out) const = 0;
    virtual void readFromFile(ifstream& in) = 0;

    bool operator==(const Sensor& other) const {
        return this->model == other.model;
    }

    string getModel() const { return model; }
};

#endif