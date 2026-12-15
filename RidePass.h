#ifndef RIDEPASS_H
#define RIDEPASS_H
class RidePass
{
protected:
    int passID;
    bool isActive;
public:
    RidePass(int id, bool active);
    virtual bool canBoard(int currentDate) const = 0;
    virtual void recordRide() = 0;

    virtual ~RidePass();
};
#endif