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

//
// TODO auto-generated module
//
simple Source
{
     parameters:
         double sendIaTime @unit(ms) = default(10 ms);
         // CHANGE: number of packets created at each generation event.
         int nrPackets = default(1);
         // CHANGE: MAX_SiM, the simulation stops after this time.
         double maxSimTime @unit(s) = default(40s);
        //volatile double generatorPeriod @unit(ms) = default(100ms);
      //  @display("i=block/source");
    gates:
        output txPackets;
}
