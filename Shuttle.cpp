#include "Shuttle.h"
Shuttle::Shuttle(int id, int capacity)
{
    shuttleID = id;
    maxCapacity = capacity;
    currentPassengers = 0;
}
bool Shuttle::hasOpenSeat() const
{
    if (currentPassengers < maxCapacity)
    {
        return true;
    }
    return false;
}
bool Shuttle::addPassenger()
{
    if (hasOpenSeat())
    {
        currentPassengers++;
        return true;
    }
    return false;
}
int Shuttle::getPassengerCount() const
{
    return currentPassengers;
}
int Shuttle::getShuttleID() const
{
    return shuttleID;
}