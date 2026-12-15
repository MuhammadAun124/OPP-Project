#include "PrepaidPass.h"
PrepaidPass::PrepaidPass(int id, bool active, double bal, double cost)
    : RidePass(id, active)
{
    balance = bal;
    rideCost = cost;
}
double PrepaidPass::getBalance() const
{
    return balance;
}
void PrepaidPass::addMoney(double amount)
{
    if (amount > 0)
    {
        balance = balance + amount;
    }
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
    if (balance >= rideCost && isActive)
    {
        balance = balance - rideCost;
    }
}