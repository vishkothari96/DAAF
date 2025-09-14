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
//import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
//import org.car2x.veins.modules.mobility.traci.TraCIScenarioManagerLaunchd; // For SUMO control
//import org.car2x.veins.base.connectionManager.ConnectionManager; // Standard Veins
//import org.car2x.veins.modules.world.annotations.AnnotationManager; // Standard Veins
//import org.car2x.veins.modules.obstacle.ObstacleControl; // Standard Veins
//import org.car2x.veins.visualizer.roads.RoadsCanvasVisualizer; // Standard Veins
//
//// Import your custom node types
//import toyexample.simulations.MyVeinsInetCar;
//import org.car2x.veins.nodes.RSU; // If using RSUs
//
//network MyVehicleScenario
//{
//    parameters:
//        int numVehicles; // Number of vehicles, set in omnetpp.ini
//        int numRSUs = default(0); // Number of RSUs, set in omnetpp.ini
//        double playgroundSizeX @unit(m) = default(2500m);
//        double playgroundSizeY @unit(m) = default(2500m);
//        double playgroundSizeZ @unit(m) = default(50m); // Typically flat for road traffic
//        @display("bgb=$playgroundSizeX,$playgroundSizeY");
//
//    submodules:
//        // --- Veins Standard Modules ---
//        manager: TraCIScenarioManagerLaunchd { // Manages SUMO connection and vehicle creation
//            parameters:
//                moduleType = "toyexample.simulations.MyVeinsInetCar"; // Type for vehicles created by SUMO
//                moduleName = "node"; // Base name for created vehicles
//                @display("p=50,10");
//        }
//        connectionManager: ConnectionManager {
//            parameters:
//                @display("p=150,10");
//        }
//        annotations: AnnotationManager {
//            @display("p=200,10");
//        }
//        obstacles: ObstacleControl {
//            @display("p=250,10");
//        }
//         roadsCanvasVisualizer: RoadsCanvasVisualizer {
//            @display("p=300,10");
//        }
//
//        // --- INET Standard Modules ---
//        configurator: Ipv4NetworkConfigurator { // Assigns IP addresses etc.
//            parameters:
//                @display("p=400,10");
//                // Configuration via omnetpp.ini is usually preferred
//        }
//        // physicalEnvironment, radioMedium, etc. are often defined globally in omnetpp.ini
//
//        // --- Nodes ---
//        // Vehicles are typically added dynamically by the TraCIScenarioManager
//        // node[numVehicles]: MyVeinsInetCar { } // Only use if NOT using TraCI dynamic creation
//
//        // RSUs (if any) are added statically
//        rsu[numRSUs]: RSU {
//             parameters:
//                @display("p=100,150");
//                // Position RSUs via omnetpp.ini using *.rsu[i].initialX/Y/Z
//        }
//
//    connections allowunconnected:
//        // Connections are typically defined within the compound modules (Car/RSU)
//}
//


//package toyexample.simulations;
//
//import org.car2x.veins.nodes.Scenario;
//import toyexample.simulations.MyVeinsInetCar;
//
//network MyVehicleScenario extends Scenario
//{
//    parameters:
//        manager.moduleType = "toyexample.simulations.MyVeinsInetCar"; // Vehicle node type
//        manager.moduleName = "node"; // Name pattern for vehicle nodes
//}

package toyexample.simulations;

import org.car2x.veins.base.modules.BaseWorldUtility;
import org.car2x.veins.modules.mobility.traci.TraCIScenarioManagerLaunchd;
import org.car2x.veins.base.connectionManager.ConnectionManager;
import toyexample.simulations.MyVeinsInetCar;
import org.car2x.veins.modules.obstacle.ObstacleControl;


network MyVehicleScenario
{
    parameters:
        int numNodes = default(20);
        @display("bgb=1000,700");

    submodules:
        obstacles: ObstacleControl {
            @display("p=240,50");
        }
        world: BaseWorldUtility {          // <‑‑ NEW
            @display("p=80,50");
        }
        manager: TraCIScenarioManagerLaunchd { @display("p=100,80"); }
        connectionManager: ConnectionManager   { @display("p=100,200"); }
        node[numNodes]: MyVeinsInetCar         { @display("i=block/routing"); }
}

