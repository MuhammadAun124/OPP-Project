#include "PrepaidPass.h"
PrepaidPass::PrepaidPass(int id, bool active, int sID,
                         const char* name, double bal, double cost)
    : RidePass(id, active, sID, name)
{
    balance = bal;
    rideCost = cost;
}
void PrepaidPass::addMoney(double amount)
{
    if (amount > 0)
    {
        balance = balance + amount;
    } 
}
double PrepaidPass::getBalance() const
{
    return balance;
}
bool PrepaidPass::canBoard(int currentDate) const
{
    if (isActive && balance >= rideCost)
    {
        return true;
    }
    return false;
}
void PrepaidPass::recordRide()
{
    if (isActive && balance >= rideCost)
    {
        balance = balance - rideCost;
    }
}