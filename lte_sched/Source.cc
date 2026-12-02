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
// source creeaza pachete , coada
// useri in functie de importanta vor avea delayuri diferite. De asemenea 30% load, vom avea delay mai mic, 90% va fi delay ul mult mai mare
// de asta facem simulari si la final avem nevoie de un graphic (poza)
// HP , medium priority, low priority (nu se suprapun, si conditia sa aiba acelasi load de date)

#include "Source.h"

Define_Module(Source);

Source::Source()
{
    sendMessageEvent = nullptr;
}

Source::~Source()
{
    cancelAndDelete(sendMessageEvent);
}
// initial message, asa incepe simularea
void Source::initialize()
{
    sendMessageEvent = new cMessage("sendMessageEvent");
    scheduleAt(simTime(), sendMessageEvent); //
}
// handle message - salvam informati si le trimitem la txPackets
void Source::handleMessage(cMessage *msg)


{
    ASSERT(msg == sendMessageEvent);

    // CHANGE: the simulation ends after maxSimTime (the MAX_SiM value, set in the ini).
    if (simTime() >= par("maxSimTime").doubleValueInUnit("s"))
        endSimulation();

    // CHANGE: each generation event now creates nrPackets jobs, not just one.
    int nrPackets = par("nrPackets").intValue();
    for (int j = 0; j < nrPackets; j++) {
        cMessage *job = new cMessage("job");
        // CHANGE: each job carries its packet length, always 1 (fixed-length packets).
        job->addPar("PacketLength");
        job->par("PacketLength").setLongValue(1);
        send(job, "txPackets");
    }

    // CHANGE: the time is converted to seconds. Before, "3 ms" was read as 3 and became 3 seconds.
    double sendingTime = par("sendIaTime").doubleValueInUnit("s");

   // if(simTime() >= MAX_SiM) endSimulation();
    //MAX_SiM se pune in ini si citeste de acolo si trebuie sa fie de cel putin 1000 de ori mai mare
    // decat sendingTime pt netwload 80% (ideal de 10 mii de ori mai mare)

    //exponential ca sa nu se intersecteze useri
    //nu vor genera date deodata, dar la final avg e cel dat de mine(poza)
    //scheduleAt(simTime()+ exponential(sendingTime));
//toti param sunt fixi. poate fi calc si in ned
    // sendingTime = function(network load)

    /*netwload = data_generated/ transfer_rate
     *
     * data_generated = nrUsers* nrPackets *PacketLength / sendingTime
     * PacketLength = 1
     *
     * transfer_rate = nr_of_channels/schedulingCycle ;
     * schedulingCycle = 1 ms
     *
     * netwload = (nrUsers*nrPackets*PacketLength*schedulingCycle)/(sendingTime*nr_of_channels)
     *
     *sendingTime =  (nrUsers*nrPackets*PacketLength*schedulingCycle)/(netwload*nr_of_channels)
     *
     * */


    scheduleAt(simTime()+ exponential(sendingTime), sendMessageEvent);

    //scheduleAt(simTime()+par("sendIaTime").doubleValue(), sendMessageEvent);
}


/*
void Source::initialize()
{
    // TODO - Generated method body
}

void Source::handleMessage(cMessage *msg)
{
    // TODO - Generated method body
}
*/
