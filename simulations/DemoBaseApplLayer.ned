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

import org.car2x.veins.base.modules.IBaseApplLayer;

//
// Application layer for vehicle nodes with AODV
//
module DemoBaseApplLayer like IBaseApplLayer
{
    parameters:
        @display("i=block/app");
        int headerLength @unit("bit");
        
    gates:
        // Gates for connection with lower layer (NIC)
        input lowerLayerIn;
        output lowerLayerOut;
        input lowerControlIn;
        output lowerControlOut;
        
        // Gates for connection with upper layer (AODV)
        input upperLayerIn;
        output upperLayerOut;
}
