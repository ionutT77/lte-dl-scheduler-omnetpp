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
    // CHANGE: the number of radio channels (B) is now read from the NED/ini instead of being fixed in the code (default 30).
    NrOfChannels = par("nrOfChannels").intValue();

    // CHANGE: the arrays are sized to the real number of users, so we are no longer limited to 10 users.
    q.assign(NrUsers, 0);
    NrBlocks.assign(NrUsers, 0);
    tLast.assign(NrUsers, 0);

    // CHANGE: each user's weight W[i] (HP/MP/LP) is read once at start, from the user module.
    W.resize(NrUsers);
    for (int i = 0; i < NrUsers; i++)
        W[i] = getParentModule()->getSubmodule("user", i)->par("weight").intValue();

    selfMsg = new cMessage("selfMsg");
    scheduleAt(simTime(), selfMsg);
}

void Scheduler::handleMessage(cMessage *msg)
{
    // CHANGE: a queue-length report is handled here and the function returns right away.
    // The old loop kept using msg after deleting it, which could crash the simulation.
    // The gate index tells us which user sent the report, so no loop is needed.
    if (msg->arrivedOn("rxInfo")) {
        int i = msg->getArrivalGate()->getIndex();
        q[i] = (int)msg->par("ql_info").longValue();
        EV << "Update: q[" << i << "]= " << q[i] << endl;
        delete msg;
        return;
    }

    // From here on, msg == selfMsg: one scheduling cycle (one TTI).

    // CHANGE: every cycle starts with no blocks given.
    for (int i = 0; i < NrUsers; i++)
        NrBlocks[i] = 0;

    // CHANGE: the scheduling algorithm (Weighted Round Robin, the only one for now).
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
            // CHANGE: remember when user i was last served (used by WRR).
            tLast[i] = simTime();
            cMessage *cmd = new cMessage("cmd");
            cmd->addPar("nrBlocks");
            cmd->par("nrBlocks").setLongValue(NrBlocks[i]);
            send(cmd, "txScheduling", i);
        }
    }

    // CHANGE: the period is converted to seconds. Before, "1 ms" was read as 1 and became 1 second.
    scheduleAt(simTime() + par("schedulingPeriod").doubleValueInUnit("s"), selfMsg);
}

// CHANGE: new function. It returns the user with the highest priority p[i] that still has packets,
// or -1 if nobody has data. WRR priority: p[i] = W[i] * (time since user i was last served).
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
        // CHANGE: only Weighted Round Robin is kept for now; the other algorithms were removed.
        double p = W[i] * age;
        if (p > bestP) { bestP = p; best = i; }                  // on a tie, the lower index wins
    }
    return best;
}
