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

//package toyexample.simulations;
//
//import inet.node.inet.StandardHost; // Using StandardHost as a base for INET components
//import org.car2x.veins.modules.nic.Nic80211p; // Veins 802.11p NIC
//import org.car2x.veins.modules.mobility.traci.TraCIMobility; // Veins TraCI mobility
//import toyexample.simulations.MyVehicleAodv;
//import toyexample.simulations.CustomVehicleApp; // Your custom app
//
////
//// Represents a vehicle node integrating Veins mobility and INET networking
//// with the custom MyVehicleAodv routing protocol.
////
//module MyVeinsInetCar extends StandardHost // Inherit standard INET structure
//{
//    parameters:
//        @display("i=veins/car");
//        string mobilityType = default("TraCIMobility"); // Specify mobility type
//        string routingProtocol = default("aodv"); // Indicate custom AODV usage
//
//        // Define number of applications if StandardHost expects it
//        int numApps = default(1);
//
//        // Parameters for submodules can be set here or in omnetpp.ini
//
//    submodules:
//        // --- Custom/Specific Modules ---
//        aodv: MyVehicleAodv { // Instantiate your custom AODV module
//            parameters:
//                @display("p=150,200");
//        }
//        appl[numApps]: <default("CustomVehicleApp")> like inet.applications.contract.IApp { // Your application layer
//            parameters:
//                @display("p=150,100");
//        }
//        // --- Veins Modules ---
//        mobility: <mobilityType> like org.car2x.veins.base.modules.IMobility { // Veins mobility module
//            parameters:
//                @display("p=50,50");
//        }
//        nic: Nic80211p { // Veins 802.11p NIC module
//            parameters:
//                @display("p=50,200");
//        }
//
//        // --- StandardHost provides other modules like IP, UDP, TCP, networkLayer, etc. ---
//        // We override the routing protocol selection within networkLayer
//        networkLayer.configurator.networkConfiguratorModule = ""; // Disable automatic config if AODV manages interfaces
//        networkLayer.routingTable.routingTableModule = ""; // AODV manages its own routing
//        networkLayer.ipv4.routingTableModule = "";     // AODV manages its own routing
//        networkLayer.routingProtocol = "aodv";         // Explicitly use our AODV module
//
//    connections allowunconnected:
//        // Connect application to network layer (via UDP/TCP provided by StandardHost)
//        // This depends on how CustomVehicleApp interacts (e.g., sockets)
//        // Example for UDP:
//        appl[0].socketOut --> networkLayer.udp.appIn++;
//        appl[0].socketIn <-- networkLayer.udp.appOut++;
//
//        // Connect AODV's app gates (if used by app directly - less common)
//        // appl[0].upperLayerOut --> aodv.fromApp; // If app talks directly to AODV
//        // appl[0].upperLayerIn <-- aodv.toApp;   // If app talks directly to AODV
//
//        // Connect AODV to the IP protocol within the networkLayer module
//        aodv.ipOut --> networkLayer.ipv4.transportIn[4]; // Connect AODV output to IP's input for routing protocols (index 4 often used)
//        aodv.ipIn <-- networkLayer.ipv4.transportOut[4]; // Connect IP's output for routing protocols to AODV's input
//
//        // Connect IP layer to the NIC
//        networkLayer.ipv4.ipOut++ --> nic.upperLayerIn;
//        networkLayer.ipv4.ipIn++ <-- nic.upperLayerOut;
//
//        // Connect NIC to Mobility for position updates
//        nic.mobilityStateSignal --> mobility.mobilityStateSignalIn;
//}


//package toyexample.simulations;
//
//import toyexample.simulations.MyVehicleAodv;
//import toyexample.simulations.CustomVehicleApp;
//import org.car2x.veins.modules.nic.Nic80211p;
//import org.car2x.veins.modules.mobility.traci.TraCIMobility;
//
//module MyVeinsInetCar
//{
//    parameters:
//        int numApps = default(1);
//    submodules:
//        appl[0]: CustomVehicleApp {
//            @display("p=60,100");
//        }
//        aodv: MyVehicleAodv {
//            @display("p=300,200");
//            mobilityModule = "^.mobility";
//        }
//        mobility: TraCIMobility {
//            @display("p=200,50");
//        }
//        nic: Nic80211p {
//            @display("p=200,300");
//        }
//    connections allowunconnected:
//        appl[0].upperLayerOut --> aodv.fromApp;
//        appl[0].upperLayerIn <-- aodv.toApp;
//        aodv.ipOut --> nic.upperLayerIn;
//        aodv.ipIn <-- nic.upperLayerOut;
//}



package toyexample.simulations;

import org.car2x.veins.modules.mobility.traci.TraCIMobility;
import org.car2x.veins.modules.nic.Nic80211p;
import toyexample.simulations.HelloBeaconRouter;
import inet.node.inet.StandardHost;

module MyVeinsInetCar extends StandardHost
{
    parameters:
        @display("i=veins/car");
        @networkNode;
        string mobilityType = default("TraCIMobility");
        numApps = default(0);

    submodules:
//        mobility: <mobilityType> like org.car2x.veins.base.modules.IMobility {
//            @display("p=100,60");
//            @replace(true);
//        }

        nic: Nic80211p {
            @display("p=100,200");
        }

        router: HelloBeaconRouter {                 // <‑‑ your HELLO logic
            parameters:
                mobilityModule = "^.mobility";
                interfaceTableModule = "^.interfaceTable";      // inherited
                routingTableModule   = "^.ipv4.routingTable";   // now exists
                @display("p=300,150");
        }

    connections allowunconnected:
        router.ipOut --> nic.upperLayerIn;
        router.ipIn  <-- nic.upperLayerOut;
}

