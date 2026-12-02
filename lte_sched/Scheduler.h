//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

#ifndef __SCHED_TST_SCHEDULER_H_
#define __SCHED_TST_SCHEDULER_H_

#include <omnetpp.h>
// CHANGE: needed for the per-user lists.
#include <vector>

using namespace omnetpp;

/**
 * TODO - Generated class
 */
class Scheduler : public cSimpleModule
{
public:
    Scheduler();
    ~Scheduler();
private:
    cMessage *selfMsg;
    int NrUsers;
    int NrOfChannels;
    // CHANGE: fixed arrays of 10 replaced with lists sized to the number of users.
    std::vector<int> q;            // queue lengths reported by the users
    std::vector<int> NrBlocks;     // blocks given to each user in this cycle
    // CHANGE: new inputs for the WRR algorithm.
    std::vector<int> W;            // weight W[i] of each user (HP/MP/LP)
    std::vector<simtime_t> tLast;  // last time user i was served
    // CHANGE: picks the user that wins the next block.
    int pickUser(const std::vector<int>& qRem, bool useCap);
  protected:
    virtual void initialize();
    virtual void handleMessage(cMessage *msg);
};

#endif
