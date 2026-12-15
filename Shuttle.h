#ifndef SHUTTLE_H
#define SHUTTLE_H
class Shuttle
{
private:
    int shuttleID;
    char shuttleName[50];
    int maxCapacity;
    int currentPassengers;
public:
    Shuttle(int id, const char* name, int capacity);
    bool hasOpenSeat() const;
    bool addPassenger();
    int getMaxCapacity() const;
    int getPassengerCount() const;
    int getShuttleID() const;
    const char* getShuttleName() const;
};
#endif 