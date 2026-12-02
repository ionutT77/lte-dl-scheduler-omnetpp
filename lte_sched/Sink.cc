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

#include "Sink.h"

Define_Module(Sink);

void Sink::initialize()
{
   // lifetimeSignal = registerSignal("lifetime");
    // CHANGE: one delay statistic per user, plus one for the whole system.
    int n = par("gateSize").intValue();
    delayStats.resize(n);
    for (int i = 0; i < n; i++)
        delayStats[i].setName(("delay user " + std::to_string(i)).c_str());
    totalStats.setName("delay all users");
}

void Sink::handleMessage(cMessage *msg)
{
    simtime_t lifetime = simTime() - msg->getCreationTime();
    // CHANGE: the arrival gate index tells us which user sent the packet.
    int i = msg->getArrivalGate()->getIndex();
    // CHANGE: the delay is saved only after the warm-up period, when the queues are no longer empty.
    if (simTime() >= getSimulation()->getWarmupPeriod()) {
        delayStats[i].collect(lifetime.dbl());
        totalStats.collect(lifetime.dbl());
    }
      EV << "Received " << msg->getName() << " from user " << i << ", lifetime: " << lifetime << "s" << endl;
    //  emit(lifetimeSignal, lifetime);
      delete msg;
}

// CHANGE: new function. At the end of the run it writes count, mean, min and max delay
// for each user and for the whole system into the results.
void Sink::finish()
{
    for (auto& s : delayStats) s.record();
    totalStats.record();
}
