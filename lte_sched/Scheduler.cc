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

#include "Scheduler.h"

Define_Module(Scheduler);



Scheduler::Scheduler()
{
    selfMsg = nullptr;
}

Scheduler::~Scheduler()
{
    cancelAndDelete(selfMsg);
}


void Scheduler::initialize()
{
    NrUsers = par("gateSize").intValue();
    NrOfChannels = par("nrOfChannels").intValue();

    q.assign(NrUsers, 0);
    NrBlocks.assign(NrUsers, 0);
    tLast.assign(NrUsers, 0);

    W.resize(NrUsers);
    for (int i = 0; i < NrUsers; i++)
        W[i] = getParentModule()->getSubmodule("user", i)->par("weight").intValue();

    selfMsg = new cMessage("selfMsg");
    scheduleAt(simTime(), selfMsg);
}

void Scheduler::handleMessage(cMessage *msg)
{
    if (msg->arrivedOn("rxInfo")) {
        int i = msg->getArrivalGate()->getIndex();
        q[i] = (int)msg->par("ql_info").longValue();
        EV << "Update: q[" << i << "]= " << q[i] << endl;
        delete msg;
        return;
    }

    // From here on, msg == selfMsg: one scheduling cycle (one TTI).

    for (int i = 0; i < NrUsers; i++)
        NrBlocks[i] = 0;

    // Each block goes to the user with the highest priority p[i].
    // It stops when all blocks are given or all queues are empty.
    // qRem is a local copy of the queue lengths, so a user never gets more blocks than it has packets.
    std::vector<int> qRem = q;
    for (int b = 0; b < NrOfChannels; b++) {
        int winner = pickUser(qRem, true);
        if (winner < 0) winner = pickUser(qRem, false);  // all users hit their cap: give out the leftover blocks
        if (winner < 0) break;                           // all queues are empty
        NrBlocks[winner]++;
        qRem[winner]--;
    }

    for (int i = 0; i < NrUsers; i++) {
        if (NrBlocks[i] > 0) {
            tLast[i] = simTime();
            cMessage *cmd = new cMessage("cmd");
            cmd->addPar("nrBlocks");
            cmd->par("nrBlocks").setLongValue(NrBlocks[i]);
            send(cmd, "txScheduling", i);
        }
    }

    scheduleAt(simTime() + par("schedulingPeriod").doubleValueInUnit("s"), selfMsg);
}

int Scheduler::pickUser(const std::vector<int>& qRem, bool useCap)
{
    int cap = par("maxBlocksPerUser").intValue();
    bool byWeight = par("limitByWeight").boolValue();
    double now = simTime().dbl();
    int best = -1;
    double bestP = -1;
    for (int i = 0; i < NrUsers; i++) {
        if (qRem[i] <= 0) continue;                              // nothing to send
        int limit = byWeight ? W[i] : cap;                       // optional limit of blocks per user per cycle
        if (useCap && limit > 0 && NrBlocks[i] >= limit) continue;
        double age = now - tLast[i].dbl();                       // time since user i was last served
        double p = W[i] * age;
        if (p > bestP) { bestP = p; best = i; }                  // on a tie, the lower index wins
    }
    return best;
}
