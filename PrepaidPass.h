#ifndef PREPAIDPASS_H
#define PREPAIDPASS_H
#include "RidePass.h"
class PrepaidPass : public RidePass
{
private:
    double balance;
    double rideCost;
public:
    PrepaidPass(int id, bool active, int sID,
                const char* name, double bal, double cost);
    void addMoney(double amount);
    double getBalance() const;
    bool canBoard(int currentDate) const override;
    void recordRide() override;
}; 
#endif