#include "TermPass.h"
TermPass::TermPass(int id, bool active, int sID,
                   const char* name, int expiry)
    : RidePass(id, active, sID, name)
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