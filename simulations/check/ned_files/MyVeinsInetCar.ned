package toyexample.simulations.check.ned_files;

import inet.node.inet.StandardHost;
import org.car2x.veins.modules.nic.Nic80211p;
import org.car2x.veins.modules.mobility.traci.TraCIMobility;
import toyexample.simulations.check.ned_files.OffloadApp;
import inet.node.inet.WirelessHost;

///**
// * Vehicle = mobility + 802.11p NIC + OffloadApp.
// * No routing layer, no AODV.
// */
module MyVeinsInetCar
{
    parameters:
        @networkNode;
        string mobilityType = default("TraCIMobility");
        
//        int    numApps = default(1);          // OffloadApp[0]

    submodules:
//        /** TraCI mobility (Veins) */
        mobility: <mobilityType> like org.car2x.veins.base.modules.IMobility {
            @display("p=100,60");
            @replace(true);
        }

//        /** 802.11p NIC (Veins) */
        nic: Nic80211p {                       // inherits gates automatically
            @display("p=100,200");
            @replace(true);
        }

//        /** Application layer -- neighbour discovery + task offload */
        app[1]: OffloadApp {                   // fixed vector size 1
            @display("p=100,320");
        }
        connections allowunconnected:
    		nic.upperLayerOut --> app[0].lowerLayerIn;
    		app[0].lowerLayerOut --> nic.upperLayerIn;
}
