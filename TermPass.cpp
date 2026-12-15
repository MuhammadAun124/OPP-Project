#include "TermPass.h"
TermPass::TermPass(int id, bool active, int expiry)
    : RidePass(id, active)
{
    expirationDate = expiry;
}
bool TermPass::canBoard(int currentDate) const
{
    if (isActive && currentDate <= expirationDate)
    {
        return true;
    }
    return false;
}
void TermPass::recordRide()
{
}