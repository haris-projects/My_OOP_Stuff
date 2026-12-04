#include <iostream>
#include <string>
using namespace std;

// Base Class
class SmartDevice {
protected:
    string deviceName;
    bool isOn;

public:
    SmartDevice(string name, bool status) {
        deviceName = name;
        isOn = status;
    }

    virtual void operate() {
        cout << "General Smart Device Operation" << endl;
    }

    virtual ~SmartDevice() {
    }
};

// Derived Class 1
class SmartLight : public SmartDevice {
public:
    SmartLight(string name, bool status)
        : SmartDevice(name, status) {
    }

    void operate() override {
        cout << "Smart Light is adjusting brightness." << endl;
    }
};

// Derived Class 2
class SmartSpeaker : public SmartDevice {
public:
    SmartSpeaker(string name, bool status)
        : SmartDevice(name, status) {
    }

    void operate() override {
        cout << "Smart Speaker is playing music." << endl;
    }
};

// Derived Class 3
class SmartDoor : public SmartDevice {
public:
    SmartDoor(string name, bool status)
        : SmartDevice(name, status) {
    }

    void operate() override {
        cout << "Smart Door is locking/unlocking." << endl;
    }
};

// Main Function
int main() {

    SmartLight light("Living Room Light", true);
    SmartSpeaker speaker("Bedroom Speaker", true);
    SmartDoor door("Main Door", false);

    // Base Class Pointers
    SmartDevice* devices[3];

    devices[0] = &light;
    devices[1] = &speaker;
    devices[2] = &door;

    cout << "Operating Smart Home Devices:" << endl << endl;

    for (int i = 0; i < 3; i++) {
        devices[i]->operate();
    }

    return 0;
}