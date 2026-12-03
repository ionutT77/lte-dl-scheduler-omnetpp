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
import User;
import Sink;
import Scheduler;

network RadioSch2
{
parameters:
int usersCount = default(3);
//incepem cu 3 , mai apoi pot pune 10, pentru a putea urmari flow-ul
int nrOfChannels = default(30);                     // B, number of radio channels
double schedulingPeriod @unit(ms) = default(1ms);   // TB, one scheduling cycle
double load = default(0.5);                         // network load, between 0 and 1
int nrPackets = default(1);                         // packets per generation event

submodules:
scheduler: Scheduler {
    gateSize = parent.usersCount;
    nrOfChannels = parent.nrOfChannels;
    schedulingPeriod = parent.schedulingPeriod;
//@display("p=120,40");
}
sink: Sink {
gateSize = parent.usersCount;
//@display("p=120,200");
}
user[usersCount]: User {
    nrPackets = parent.nrPackets;
    sendIaTime = parent.usersCount * parent.nrPackets * parent.schedulingPeriod
                 / (parent.load * parent.nrOfChannels);
//@display("p=40,120");
}
connections: 
for i = 0..usersCount - 1 {
scheduler.txScheduling[i] --> user[i].rxScheduling;
user[i].txPackets --> sink.rxPackets[i];
user[i].txInfo --> scheduler.rxInfo[i];

}
}