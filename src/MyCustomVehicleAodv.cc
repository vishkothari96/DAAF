#include "../src/MyCustomVehicleAodv.h"

#include "inet/common/ModuleAccess.h"
#include "veins/modules/mobility/traci/TraCIMobility.h"
#include "inet/networklayer/common/IpProtocolId_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/geometry/common/Coord.h"

#include "inet/common/LayeredProtocolBase.h"

//Register_Class(MyCustomVehicleAodv);

namespace inet {
namespace aodv {

Define_Module(MyCustomVehicleAodv);

void MyCustomVehicleAodv::initialize(int stage){
//    Aodv::initialize(stage);
//
//    if (stage == INITSTAGE_LOCAL) {
//        // Initialize Veins components
//        mobility = veins::TraCIMobilityAccess().get(getParentModule());
//        traciVehicle = mobility->getVehicleCommandInterface();
//
//        //AODV parameters
//        helloInterval = par("helloInterval");
//        helloSequenceNumber = 0;
//        helloTimer = new cMessage("HelloTimer");
//
//        // Use single timer for hello messages
//        scheduleAt(simTime() + uniform(0, helloInterval), helloTimer);
//    }

    //inet::LayeredProtocolBase::initialize(stage);

    EV_INFO << "MyCustomVehicleAodv initialize, stage=" << stage << endl;

    if (stage == INITSTAGE_LOCAL) {
        mobility = veins::TraCIMobilityAccess().get(getParentModule());
        if (!mobility)
            throw cRuntimeError("TraCIMobility sub-module not found.");

        helloInterval = par("helloInterval");
        helloSequenceNumber = 0;
        helloTimer = nullptr;
    }
}

//void MyCustomVehicleAodv::initialize(int stage)
//{
//    //let INET's Aodv do its own initialisation first
//    Aodv::initialize(stage);
//
//    /*-------------------------------------------------------------
//     *  Stage 0  – locate sub‑modules, read parameters
//     *------------------------------------------------------------*/
//    std::cout<<"####################"<<"\n";
//    std::cout<<"Inside initialize"<<"\n";
//    std::cout<<"####################"<<"\n";
//
//    if (stage == INITSTAGE_LOCAL) {
//
//        // 1. Locate the TraCIMobility sub‑module
//        mobility = veins::TraCIMobilityAccess().get(getParentModule());
//        EV_INFO << "DEBUG  mobility=" << mobility << endl;
//        if (!mobility)
//            throw cRuntimeError("TraCIMobility sub‑module not found. "
//                                "Check 'mobilityType' and sub‑module name.");
//
//        // 2. Read parameters that do not depend on other modules
//        helloInterval       = par("helloInterval");
//        helloSequenceNumber = 0;
//
//        // 3. Create (but DO NOT schedule) the timer
//        helloTimer = new cMessage("HelloTimer");
//    }
//
//    /*-------------------------------------------------------------
//     *  Later stage – mobility is fully initialised, TraCI ready
//     *------------------------------------------------------------*/
//    if (stage == INITSTAGE_PHYSICAL_ENVIRONMENT) {   // Veins 5.3 default
//        // Now it is safe to access the command interface
//        traciVehicle = mobility->getVehicleCommandInterface();
//        if (!traciVehicle)
//            throw cRuntimeError("TraCI command interface not ready (stage=%d).", stage);
//
//        // Schedule the first HELLO beacon
//        scheduleAt(simTime() + uniform(0, helloInterval), helloTimer);
//    }


//    auto state = getInitialOperationalState();
//    EV_INFO<<"The value of state is"<<state<<"\n";
//
//    Aodv::initialize(stage);
//
//        if (stage == INITSTAGE_LOCAL) {
//            mobility = veins::TraCIMobilityAccess().get(getParentModule());
//            if (!mobility)
//                throw cRuntimeError("TraCIMobility sub-module not found."
//                                    " Check 'mobilityType' and sub-module name.");
//            helloInterval       = par("helloInterval");
//            helloSequenceNumber = 0;
//            helloTimer = nullptr;               // allocate later
//        }
//
//        if (stage == INITSTAGE_PHYSICAL_ENVIRONMENT) {
//            traciVehicle = mobility->getVehicleCommandInterface();
//            if (!traciVehicle)
//                throw cRuntimeError("TraCI command interface not ready.");
//            // allocate & schedule now (safe)
//            helloTimer = new cMessage("HelloTimer");
//            scheduleAt(simTime() + uniform(0, helloInterval), helloTimer);
//        }
//}

void MyCustomVehicleAodv::handleMessage(cMessage* msg) {
    if (msg->isSelfMessage()) {
        if (msg == helloTimer) {
            sendHelloMessage();
            scheduleAt(simTime() + helloInterval, helloTimer);
        }
    }
    else if (msg->arrivedOn("aodvIn")) {
        Packet* packet = check_and_cast<Packet*>(msg);
        processHelloMessage(packet);
    }
    else {
        Aodv::handleMessage(msg);
    }
}

void MyCustomVehicleAodv::sendHelloMessage() {
    // Create custom hello message
    auto helloPacket = makeShared<Hello>();

    // Set AODV headers
//    helloPacket->setChunkLength(B(24));
    helloPacket->setPacketType(HELLO);
    helloPacket->setOriginatorAddr(getSelfIPAddress());
    helloPacket->setDestAddr(Ipv4Address::ALLONES_ADDRESS);  // Broadcast
    helloPacket->setDestSeqNum(sequenceNum);

    // Add vehicle information
    helloPacket->setHello_seq_num(helloSequenceNumber++);
    helloPacket->setNode_id(mobility->getExternalId().c_str());
    helloPacket->setCPU_frequency(getCpuFrequency());

//    helloPacket->setCurrent_position(mobility->getPositionAt(simTime()));

    veins::Coord veinsPos = mobility->getPositionAt(simTime());
    inet::Coord inetPos(veinsPos.x, veinsPos.y, veinsPos.z);
    helloPacket->setCurrent_position(inetPos);

    helloPacket->setCurrent_velocity(mobility->getSpeed());

    // Create and send packet
//    auto packet = new Packet("AodvHello");
//    packet->insertAtBack(helloPacket);
//    send(packet, "aodvOut");

//    auto packet = createPacket("AodvHello", IP_PROT_MANET);
//    packet->insertAtBack(helloPacket);
//    sendPacket(packet, addressType->getBroadcastAddress());


    auto packet = new Packet("AodvHello");
    packet->insertAtBack(helloPacket);

    // Add protocol identification (modern INET approach)
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
    packet->addTagIfAbsent<DispatchProtocolReq>()->setProtocol(&Protocol::ipv4);

    // For broadcast, set broadcast address
    auto addressReq = packet->addTagIfAbsent<L3AddressReq>();
    addressReq->setDestAddress(addressType->getBroadcastAddress());

    // Send the packet
    send(packet, "ipOut");
}

void MyCustomVehicleAodv::processHelloMessage(Packet* packet) {
    auto hello = packet->peekAtFront<Hello>();

    // Extract vehicle information
    L3Address sourceAddr = hello->getOriginatorAddr();
    int helloSeqNum = hello->getHello_seq_num();
    std::string nodeId = hello->getNode_id();
    inet::Coord position = hello->getCurrent_position();
    double velocity = hello->getCurrent_velocity();


    EV_INFO << "Received AODV Hello from " << hello->getNode_id()
            << " at " << hello->getCurrent_position()
            << " speed: " << hello->getCurrent_velocity() << endl;

    // Add custom routing logic here

    delete packet;
}

veins::Coord MyCustomVehicleAodv::getCurrentPosition() {
    veins::Coord pos;
    auto mobility = getModuleFromPar<veins::TraCIMobility>(par("mobilityModule"), this);
    if (mobility) {
        veins::Coord position = mobility->getPositionAt(simTime());
        pos.x = position.x;
        pos.y = position.y;
        pos.z = position.z;
    }
    return pos;
}

double MyCustomVehicleAodv::getCurrentSpeed() {
    auto mobility = getModuleFromPar<veins::TraCIMobility>(par("mobilityModule"), this);
    return mobility ? mobility->getSpeed() : 0.0;
}

float MyCustomVehicleAodv::getCpuFrequency() {
    // Example static value - could be parameterized
    return 2.4; // GHz
}

std::string MyCustomVehicleAodv::getVehicleId() {
    auto mobility = getModuleFromPar<veins::TraCIMobility>(par("mobilityModule"), this);
    return mobility ? mobility->getExternalId() : "unknown";
}

void MyCustomVehicleAodv::finish() {
    //Aodv::finish(); // Call base class finish

    // It's generally safer to cancel timers here or in the destructor
    // finish() might not always be the very last thing called before deletion in all scenarios.
//     if (helloTimer && helloTimer->isScheduled()) {
//         cancelEvent(helloTimer);
//     }

//    if (helloTimer)
//        cancelAndDelete(helloTimer);   // safe even if not scheduled
//    helloTimer = nullptr;
//    inet::aodv::Aodv::finish();


    // cancel and delete timer safely (works even if it was never scheduled)
        cancelAndDelete(helloTimer);
        helloTimer = nullptr;

        // standard INET statistics
        cSimpleModule::finish();
}

MyCustomVehicleAodv::~MyCustomVehicleAodv() {
    // Cleanup handled by finish()
//    if (helloTimer && helloTimer->isScheduled()) {
//             cancelEvent(helloTimer);
//        }
//         delete helloTimer; // Delete if created

    if (helloTimer)
        cancelAndDelete(helloTimer);
}


} // namespace aodv
} // namespace inet

