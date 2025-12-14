#include <iostream>
#include <vector>
#include <fstream>
#include "TemperatureSensor.h"
#include "LightSensor.h"
#include "SensorException.h"

using namespace std;

void saveSensors(const vector<Sensor*>& sensors, const string& filename) {
    ofstream outFile(filename); 
    if (!outFile) {
        throw SensorException("File could not be opened for writing!"); 
    }

    for (const auto& sensor : sensors) {
        sensor->saveToFile(outFile); 
    }
    outFile.close();
    cout << "Data saved successfully.\n";
}

void loadSensors(vector<Sensor*>& sensors, const string& filename) {
    ifstream inFile(filename); 
    if (!inFile) {
        throw SensorException("File not found or could not be opened!");
    }

    for (auto s : sensors) delete s;
    sensors.clear();

    string type;
    while (inFile >> type) {
        Sensor* s = nullptr;
        if (type == "TEMP") {
            s = new TemperatureSensor();
        } else if (type == "LIGHT") {
            s = new LightSensor();
        }

        if (s) {
            s->readFromFile(inFile);
            sensors.push_back(s);
        }
    }
    inFile.close();
    cout << "Data loaded successfully.\n";
}

int main() {
    vector<Sensor*> sensors; 
    int choice;

    while (true) {
        cout << "\n--- Sensor Management System ---\n";
        cout << "1. Add Temperature Sensor\n";
        cout << "2. Add Light Sensor\n";
        cout << "3. Save to File\n";
        cout << "4. Load from File\n";
        cout << "5. Show All Sensors\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        try { 
            if (choice == 0) break;

            if (choice == 1) {
                string m, l;
                double min, max;
                cout << "Enter Model, Location, Min Range, Max Range: ";
                cin >> m >> l >> min >> max;

                sensors.push_back(new TemperatureSensor(m, l, min, max)); 
            }
            else if (choice == 2) {
                string m, l;
                int s;
                cout << "Enter Model, Location, Sensitivity: ";
                cin >> m >> l >> s;
                sensors.push_back(new LightSensor(m, l, s));
            }
            else if (choice == 3) {
                saveSensors(sensors, "data.txt");
            }
            else if (choice == 4) {
                loadSensors(sensors, "data.txt");
            }
            else if (choice == 5) {
                for (const auto& sensor : sensors) {
                    sensor->printInfo(); 
                }
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (SensorException& e) { 
            cerr << "[EXCEPTION CAUGHT]: " << e.what() << endl;
        }
        catch (exception& e) { 
            cerr << "[STD ERROR]: " << e.what() << endl;
        }
        catch (...) { 
            cerr << "Unknown error occurred!" << endl;
        }
    }

    for (auto s : sensors) delete s;
    return 0;
}