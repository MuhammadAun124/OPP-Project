#ifndef TERMPASS_H
#define TERMPASS_H
#include "RidePass.h"
class TermPass : public RidePass
{
private:
    int expirationDate;
public:
    TermPass(int id, bool active, int sID,
             const char* name, int expiry);
    bool canBoard(int currentDate) const override;
    void recordRide() override;
}; 
#endif