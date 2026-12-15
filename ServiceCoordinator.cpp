#include "ServiceCoordinator.h"
ServiceCoordinator::ServiceCoordinator()
{
    shuttleCount = 0;
}
bool ServiceCoordinator::addShuttle(Shuttle& shuttle)
{
    if (shuttleCount >= 10)
    {
        return false;
    } 
    if (isInService(shuttle))
    {
        return false;
    }
    shuttles[shuttleCount] = &shuttle;
    shuttleCount++;
    return true;
}
bool ServiceCoordinator::isInService(Shuttle& shuttle) const
{
    int i = 0;
    while (i < shuttleCount)
    {
        if (shuttles[i] == &shuttle)
        {
            return true;
        }
        i++;
    }
    return false;
}
bool ServiceCoordinator::requestBoarding(
    RidePass& pass,
    Shuttle& shuttle,
    int currentDate)
{
    if (!isInService(shuttle))
    {
        return false;
    }
    if (!shuttle.hasOpenSeat())
    {
        return false;
    }
    if (!pass.canBoard(currentDate))
    {
        return false;
    }
    if (shuttle.addPassenger())
    {
        pass.recordRide();
        return true;
    }
    return false;
}