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
import inet.node.inet.AdhocHost;
import toyexample.simulations.MyVehicleAodv;
import org.car2x.veins.modules.mobility.traci.TraCIMobility;
import org.car2x.veins.modules.nic.Nic80211p;

//
// TODO auto-generated type
//
network VehicleNode extends AdhocHost
{
    parameters:
        @display("i=block/wrxtx;is=vs");
        
        // Override routing with our custom AODV
        routing.typename = "MyVehicleAodv";
        
        // Set mobility type to TraCI
        mobility.typename = "TraCIMobility";
        
        // NIC parameters
        numWlanInterfaces = 1;
        wlan[0].typename = "Nic80211p";
        
        // Application parameters
        numApps = 1;
        app[0].typename = "TraCIDemo11p";
        
    connections allowunconnected:
}
