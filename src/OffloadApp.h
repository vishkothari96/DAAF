//#pragma once
///**************************************************************
// *  OffloadApp
// *  ----------
// *  • broadcasts HelloBeacon every <beaconInterval>
// *  • maintains neighbour table (CPU, pos, speed, lastSeen)
// *  • every <taskInterval> selects best neighbour (highest cpuGHz)
// *    and unicasts a TaskRequest
// *  • receives TaskResult and prints outcome
// **************************************************************/
//#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
//#include "messages/HelloBeacon_m.h"
//#include "messages/TaskPackets_m.h"
//#include "inet/common/geometry/common/Coord.h"
//
//#include "inet/common/TimeTag_m.h"
//
//#include <unordered_map>
//
//namespace vedge {
//
//class OffloadApp : public veins::DemoBaseApplLayer
//{
//    enum SelfKind { SEND_BEACON = 100, SEND_TASK = 200 };
//
//    /* ---------- neighbour cache ----------- */
//    struct NeighInfo {
//        simtime_t lastSeen;
//        float     cpuGHz;
//        inet::Coord     pos;
//        double    vel;
//        veins::LAddress::L2Type macAddr;
//    };
//    std::unordered_map<veins::LAddress::L2Type, NeighInfo> neighbours;
//
//    /* ---------- timers & params ----------- */
//    cMessage* beaconT     = nullptr;
//    cMessage* taskT       = nullptr;
//    simtime_t beaconInt   = SimTime(1, SIMTIME_S);
//    simtime_t taskInt     = SimTime(5, SIMTIME_S);
//    uint32_t  seqCounter  = 0;
//    uint32_t  taskCounter = 0;
//
//    /* framework hooks */
//    int  numInitStages() const override { return DemoBaseApplLayer::numInitStages(); }
//    void initialize(int stage) override;
//    void handleSelfMsg(cMessage* msg) override;
//    void onBSM(veins::DemoSafetyMessage* bsm) override;   // receive HELLO
//    void onWSM(veins::BaseFrame1609_4* wsm) override;     // receive Task pkts
//
//    /* helpers */
//    veins::DemoSafetyMessage* buildBeacon();
//    veins::BaseFrame1609_4*   buildTaskReq(const NeighInfo& n);
//};
//
//} // namespace vedge


#pragma once
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/Chunk.h"
#include "messages/HelloBeacon_m.h"
#include "messages/TaskRequestMessage_m.h"
#include "messages/TaskResultMessage_m.h"
#include "inet/common/ProtocolTag_m.h"
#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
#include "veins/modules/mobility/traci/TraCIMobility.h"
#include "veins/modules/mobility/traci/TraCICommandInterface.h"
#include "veins/modules/messages/BaseFrame1609_4_m.h"
#include "inet/common/INETDefs.h"

namespace vedge {

class OffloadApp : public veins::BaseApplLayer
{
    enum SelfKind { SEND_BEACON = 100 , SEND_TASK_REQUEST = 200 , MF_UPDATE = 300, LOG_PRINT = 400 , SEND_TASK_RESULT = 500, REFRESH_NEIGHBOUR = 600};

    enum vehicleRole { TASK_VEHICLE, RESOURCE_VEHICLE };
    vehicleRole myRole;

    struct NeighbourInfo {
        std::string nodeId;
        float     cpuGHz;
        inet::Coord     position;
        double    velocity;

        std::deque<simtime_t> beaconTimestamps;

        double lqf = 0.0;       // Smoothed Link Quality
        double rawLQF = 0.0;    // Instantaneous LQF before smoothing
        double mf = 0.0;        // Smoothed Mobility Factor
        double rawMF = 0.0;     // Instantaneous MF before smoothing
    };

    struct FuzzyValue {
            double low;
            double medium;
            double high;
        };

    int offloadingMode = 0;

    enum OffloadingStrategy {
        FUZZY = 0,
        DISTANCE_AWARE = 1,
        CPU_AWARE = 2,
        RANDOM = 3,
        LOCAL = 4
    };


    std::map<int, int> maxAllowedMissingFrags = {
        {256 * 1024, 20},  // 256KB → allow up to 20 missing
        {512 * 1024, 30},  // 512KB → allow up to 50 missing
        {1024 * 1024, 50}  // 1MB → allow up to 80 missing
    };

    enum FuzzyRank {
        VeryBad,
        Bad,
        Unpreferable,
        Acceptable,
        Good,
        Perfect
    };

    double taskDeadline = 0.5;
//    enum ScenarioProfile { LOW_DENSITY, MEDIUM_DENSITY, HIGH_DENSITY };
    enum ScenarioProfile { URBAN, HIGHWAY };
    //char *profileName[] = {"HIGHWAY", "URBAN"};
    int profileSwitchCount = 0;
    ScenarioProfile currentProfile = HIGHWAY;
    void updateScenarioProfile();
    double deadlineMembership(const char *,double, ScenarioProfile);
    std::string fuzzifyDeadline(double);

    struct TaskMetrics {
        simtime_t sendTime;
        simtime_t receivedAtResourceTime;
        simtime_t resultSentTime;
        simtime_t resultReceivedTime;
        bool completed = false;
    };

    std::map<uint32_t, TaskMetrics> taskTimeline;
    std::map<int, std::set<int>> receivedFragments;
    std::map<int, int> expectedFragments;

    std::map<int, std::map<int, veins::TaskRequestMessage*>> taskFragmentsBuffer;


    uint32_t totalTasksAttempted = 0;
    uint32_t totalTasksCompleted = 0;
    simtime_t computedTime;
    int taskVehicleId;
    int packetSize;


    FuzzyRank finalRank;

    std::unordered_map<std::string, NeighbourInfo> neighbours;

    cMessage* beaconT     = nullptr;
    cMessage* taskTimer = nullptr;
    cMessage* mobilityUpdateTimer = nullptr;
    cMessage* loggingTimer = nullptr;
    cMessage* refreshNeighboursEvent = nullptr;

    veins::TaskRequestMessage* lastTaskRequest = nullptr;
    cMessage* taskResultTimer = nullptr;

    simtime_t beaconInt   = SimTime(1, SIMTIME_S);
    simtime_t taskInt = SimTime(5, SIMTIME_S);
    uint32_t  seqCounter  = 0;
    uint32_t taskCounter = 0;
    float myCpuFrequency;
    double currentCPF;
    int bestTONeighborId=-1;

    int myNodeId = -1;

    veins::TraCIMobility* mobility = nullptr;

    int numInitStages() const override { return veins::BaseApplLayer::numInitStages(); }
    void initialize(int stage) override;
    void finish();
    void handleSelfMsg(cMessage* msg) override;
    void handleLowerMsg(cMessage* msg) override;

    veins::HelloBeaconMessage* buildHelloBeacon();
    veins::TaskRequestMessage* buildTaskRequest(int);
    veins::TaskResultMessage* buildTaskResult(int,uint32_t,simtime_t);
    veins::TaskRequestMessage* reassembleTask(std::map<int, veins::TaskRequestMessage*>&);
    std::vector<veins::TaskRequestMessage*> buildTaskFragments(int);
    void printNeighbourTable() const;
    void pruneOldNeighbours();

    double computeMF();
    double computeCPF();
    void updateAllFactors();
    void logStatus();
    double fuzzyDecisionAdaptive(double,double,double);
    double fuzzyDecisionNonAdaptive(double,double,double);
    double fuzzyCenter(FuzzyRank);
    void sendTaskRequest();
    void executeTaskLocally();
    void scheduleTaskResult(veins::TaskRequestMessage*);
    FuzzyRank fuzzyRule(std::string, std::string, std::string);
    FuzzyRank fuzzyRule_Urban(std::string, std::string, std::string, std::string);
    FuzzyRank fuzzyRule_Highway(std::string, std::string, std::string, std::string);


    int selectNearestNode();
    int selectHighestCPUNode();
    int selectRandomNode();
    int selectFuzzyNode();

    FuzzyValue fuzzifyLQF(double);
    FuzzyValue fuzzifyMF(double);
    FuzzyValue fuzzifyCPF(double);

    int getAllowedLoss(int);
};

} // namespace vedge

