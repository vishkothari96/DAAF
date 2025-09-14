package toyexample.simulations.check.ned_files;

import toyexample.simulations.check.ned_files.MyVeinsInetCar;
import org.car2x.veins.modules.mobility.traci.TraCIScenarioManagerLaunchd;
import org.car2x.veins.base.connectionManager.ConnectionManager;
import org.car2x.veins.base.modules.BaseWorldUtility;

import org.car2x.veins.modules.obstacle.ObstacleControl;

///**
// * Scenario with world utility, TraCIScenarioManager, and vehicles.
// */
network MyVehicleScenario
{
    parameters:
        int numNodes = default(20);
        @display("bgb=1500,1000");

    submodules:
        obstacles: ObstacleControl {
            @display("p=240,50");
        }
        world: BaseWorldUtility {
            @display("p=100,50");
        }
        manager: TraCIScenarioManagerLaunchd {
            @display("p=100,150");
        }
        connectionManager: ConnectionManager {
            @display("p=100,250");
        }
        node[0]: MyVeinsInetCar {
            @display("p=500,300");
        }
}
