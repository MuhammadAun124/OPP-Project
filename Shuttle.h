#ifndef SHUTTLE_H
#define SHUTTLE_H
class Shuttle
{
private:
    int shuttleID;
    int maxCapacity;
    int currentPassengers;
public:
    Shuttle(int id, int capacity);
    bool hasOpenSeat() const;
    bool addPassenger();
    int getPassengerCount() const;
    int getShuttleID() const;
};
#endif