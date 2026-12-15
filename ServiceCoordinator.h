#ifndef SERVICECOORDINATOR_H
#define SERVICECOORDINATOR_H
#include "Shuttle.h"
#include "RidePass.h"
class ServiceCoordinator
{
private:
    Shuttle* shuttles[10];
    int shuttleCount;
    bool isInService(Shuttle& shuttle) const;
    
public:
    ServiceCoordinator();
    bool addShuttle(Shuttle& shuttle);
    bool requestBoarding(
        RidePass& pass,
        Shuttle& shuttle,
        int currentDate
    );
};
#endif