//
// Periodic neighbour-discovery beacon
//

import inet.common.geometry.Geometry;
import veins.modules.messages.BaseFrame1609_4;
import veins.base.utils.SimpleAddress;

namespace veins;

class HelloBeaconMessage extends BaseFrame1609_4
{
    uint32_t    seqNum;
    string      nodeId;
    float       cpuGHz;
    inet::Coord position;
    double      velocity;
}
