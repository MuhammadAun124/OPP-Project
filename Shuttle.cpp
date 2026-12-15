#include "Shuttle.h"
Shuttle::Shuttle(int id, const char* name, int capacity)
{
    shuttleID = id;
    maxCapacity = capacity;
    currentPassengers = 0;
    int i = 0;
    while (name[i] != '\0' && i < 49)
    {
        shuttleName[i] = name[i];
        i++;
    }
    shuttleName[i] = '\0';
} 
int Shuttle::getMaxCapacity() const
{
    return maxCapacity;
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
const char* Shuttle::getShuttleName() const
{
    return shuttleName;
}