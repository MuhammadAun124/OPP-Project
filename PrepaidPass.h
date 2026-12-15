#ifndef PREPAIDPASS_H
#define PREPAIDPASS_H
#include "RidePass.h"
class PrepaidPass : public RidePass
{
private:
    double balance;
    double rideCost;
public:
    double getBalance() const;
    PrepaidPass(int id, bool active, double bal, double cost);
    void addMoney(double amount);
    bool canBoard(int currentDate) const;
    void recordRide();
};
#endif