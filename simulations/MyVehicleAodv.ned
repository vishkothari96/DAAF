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

package toyexample.simulations;
import inet.routing.aodv.Aodv;

//
// Vehicle-aware AODV routing protocol
//
simple MyVehicleAodv extends Aodv
{
    parameters:
        @class(inet::aodv::MyCustomVehicleAodv);
        string mobilityModule = default("^.mobility"); // Path to mobility module
        
    gates:
        input fromApp; // Gate for receiving messages from application layer
        output toApp;  // Gate for sending messages to application layer
        input ipIn @labels(IPv4ControlInfo/down);     // From network interface
        output ipOut @labels(IPv4ControlInfo/up);    // To network interface
        

}

