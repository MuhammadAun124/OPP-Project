#include "RidePass.h"
RidePass::RidePass(int id, bool active, int sID, const char* name)
{
    passID = id;
    isActive = active;
    studentID = sID;
    int i = 0;
    while (name[i] != '\0' && i < 49)
    {
        studentName[i] = name[i];
        i++;
    }
    studentName[i] = '\0';
} 
int RidePass::getPassID() const
{
    return passID;
}
int RidePass::getStudentID() const
{
    return studentID;
}
const char* RidePass::getStudentName() const
{
    return studentName;
}
RidePass::~RidePass()
{
}