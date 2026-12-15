#ifndef RIDEPASS_H
#define RIDEPASS_H
class RidePass
{
protected:
    int passID;
    bool isActive;
    int studentID;
    char studentName[50];
public: 
    RidePass(int id, bool active, int sID, const char* name);
    int getPassID() const;
    int getStudentID() const;
    const char* getStudentName() const;
    virtual bool canBoard(int currentDate) const = 0;
    virtual void recordRide() = 0;
    virtual ~RidePass();
};
#endif