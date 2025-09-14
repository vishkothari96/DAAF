package toyexample.simulations.check.ned_files;

import org.car2x.veins.modules.application.ieee80211p.DemoBaseApplLayer;

///**
// * Broadcasts HelloBeacon and unicasts TaskRequest every N seconds.
// */
simple OffloadApp extends DemoBaseApplLayer
{
    parameters:
        @class(vedge::OffloadApp);
        double taskInterval   @unit(s) = default(5s);
        int offloadingMode = default(0); // 0=fuzzy, 1=distance, 2=cpu, 3=random, 4=local
        int packetSize; //128=128KB, 256=256KB, 512=512KB
}
