#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Ride {
private:
    string rideID;
    string pickupLocation;
    string dropoffLocation;
    double distance;

public:
    Ride(string id, string pickup, string dropoff, double dist)
        : rideID(move(id)), pickupLocation(move(pickup)), dropoffLocation(move(dropoff)), distance(dist) {}

    virtual ~Ride() = default;

    string getRideID() const { return rideID; }
    string getPickupLocation() const { return pickupLocation; }
    string getDropoffLocation() const { return dropoffLocation; }
    double getDistance() const { return distance; }

    virtual double fare() const = 0;
    virtual string rideType() const = 0;

    virtual void rideDetails() const {
        cout << left << setw(10) << rideID
             << setw(14) << rideType()
             << setw(18) << pickupLocation
             << setw(18) << dropoffLocation
             << setw(10) << fixed << setprecision(1) << distance
             << "$" << fixed << setprecision(2) << fare() << '\n';
    }
};

class StandardRide : public Ride {
public:
    StandardRide(string id, string pickup, string dropoff, double dist)
        : Ride(move(id), move(pickup), move(dropoff), dist) {}

    double fare() const override {
        return 2.50 + (getDistance() * 1.20);
    }

    string rideType() const override {
        return "Standard";
    }
};

class PremiumRide : public Ride {
public:
    PremiumRide(string id, string pickup, string dropoff, double dist)
        : Ride(move(id), move(pickup), move(dropoff), dist) {}

    double fare() const override {
        return 5.00 + (getDistance() * 2.40);
    }

    string rideType() const override {
        return "Premium";
    }
};

class Driver {
private:
    string driverID;
    string name;
    double rating;
    vector<shared_ptr<Ride>> assignedRides;

public:
    Driver(string id, string driverName, double driverRating)
        : driverID(move(id)), name(move(driverName)), rating(driverRating) {}

    void addRide(const shared_ptr<Ride>& ride) {
        assignedRides.push_back(ride);
    }

    void getDriverInfo() const {
        cout << "Driver ID: " << driverID << "\n";
        cout << "Name: " << name << "\n";
        cout << "Rating: " << fixed << setprecision(1) << rating << "\n";
        cout << "Completed/Assigned Rides: " << assignedRides.size() << "\n";
        for (const auto& ride : assignedRides) {
            cout << "  - " << ride->getRideID() << " (" << ride->rideType() << ")\n";
        }
    }
};

class Rider {
private:
    string riderID;
    string name;
    vector<shared_ptr<Ride>> requestedRides;

public:
    Rider(string id, string riderName)
        : riderID(move(id)), name(move(riderName)) {}

    void requestRide(const shared_ptr<Ride>& ride) {
        requestedRides.push_back(ride);
    }

    void viewRides() const {
        cout << "Rider ID: " << riderID << "\n";
        cout << "Name: " << name << "\n";
        cout << "Ride History: " << requestedRides.size() << " ride(s)\n";
        for (const auto& ride : requestedRides) {
            cout << "  - " << ride->getRideID() << " from "
                 << ride->getPickupLocation() << " to "
                 << ride->getDropoffLocation() << "\n";
        }
    }
};

int main() {
    vector<shared_ptr<Ride>> rides;
    rides.push_back(make_shared<StandardRide>("R101", "Campus", "Airport", 8.5));
    rides.push_back(make_shared<PremiumRide>("R102", "Downtown", "Hotel", 5.0));
    rides.push_back(make_shared<StandardRide>("R103", "Library", "Mall", 3.2));

    Driver driver("D201", "Alex Johnson", 4.9);
    Rider rider("U301", "Maya Patel");

    for (const auto& ride : rides) {
        driver.addRide(ride);
        rider.requestRide(ride);
    }

    cout << "===== Ride Sharing System: Polymorphism Demo =====\n\n";
    cout << left << setw(10) << "Ride ID"
         << setw(14) << "Type"
         << setw(18) << "Pickup"
         << setw(18) << "Dropoff"
         << setw(10) << "Distance"
         << "Fare\n";
    cout << string(76, '-') << "\n";

    double totalFare = 0.0;
    for (const auto& ride : rides) {
        ride->rideDetails();
        totalFare += ride->fare();
    }

    cout << "\nTotal Fare for All Rides: $" << fixed << setprecision(2) << totalFare << "\n\n";

    cout << "===== Driver Information =====\n";
    driver.getDriverInfo();

    cout << "\n===== Rider Information =====\n";
    rider.viewRides();

    return 0;
}
