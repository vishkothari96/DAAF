#ifndef __MYVEHICLEAODV_H__
#define __MYVEHICLEAODV_H__

#include "inet/routing/aodv/Aodv.h"
#include "veins/modules/mobility/traci/TraCIMobility.h"
#include "veins/modules/messages/BaseFrame1609_4_m.h"

namespace inet {
namespace aodv {

class MyCustomVehicleAodv : public Aodv {
  protected:
    // Veins-specific components
    veins::TraCIMobility* mobility;
    veins::TraCICommandInterface* traci;
    veins::TraCICommandInterface::Vehicle* traciVehicle;

    // AODV parameters
    simtime_t helloInterval;
    int helloSequenceNumber;
    cMessage* helloTimer;

    // Message types
    cMessage* sendHelloEvt;

    // Override methods
    void initialize(int stage) override;
    virtual void handleMessage(cMessage* msg) override;

    // Custom methods

    virtual veins::Coord getCurrentPosition();
    virtual double getCurrentSpeed();  // Corrected from getCurrentVelocity
    virtual float getCpuFrequency();
    virtual std::string getVehicleId();  // Correct return type

    virtual void sendHelloMessage();
    virtual void processHelloMessage(Packet* packet);

    virtual void finish();

  public:
    virtual ~MyCustomVehicleAodv();
};

} // namespace aodv
} // namespace inet

#endif
