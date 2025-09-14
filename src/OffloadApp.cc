#pragma once

#include "OffloadApp.h"
#include "inet/common/ProtocolTag_m.h"
#include "veins/modules/mobility/traci/TraCIMobility.h"
#include "veins/modules/mobility/traci/TraCICommandInterface.h"

#include "messages/HelloBeacon_m.h"
#include "messages/TaskPackets_m.h"

#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/Chunk.h"

#include "inet/common/TimeTag_m.h"

#include "veins/modules/messages/BaseFrame1609_4_m.h"

#include "inet/networklayer/common/L3AddressResolver.h"
#include <float.h>
#include <random>


using namespace std;

using namespace inet;

using namespace vedge;

Define_Module(vedge::OffloadApp);

void OffloadApp::initialize(int stage)
{
    EV_INFO<<"Inside initialize"<<endl;
    BaseApplLayer::initialize(stage);
//    EV_INFO<<"After Base layer initialize"<<endl;
    EV_INFO<<"value of Stage is "<<stage<<endl;

    offloadingMode = par("offloadingMode");

    packetSize = par("packetSize");

    EV_INFO<<"Packet Size is: "<<packetSize<<endl;

    if (stage == 0) {

        mobility = veins::TraCIMobilityAccess().get(getParentModule());
        std::string externalId = mobility->getExternalId();
        std::string numberPart = externalId.substr(externalId.find('.') + 1);

        myNodeId = std::stoi(numberPart);

        int cpuChoice;

//        int cpuChoice = intuniform(0, 5);
//            switch(cpuChoice) {
//                case 0: myCpuFrequency = 2.4; break;
//                case 1: myCpuFrequency = 3.0; break;
//                case 2: myCpuFrequency = 3.5; break;
//                case 3: myCpuFrequency = 4.0; break;
//                case 4: myCpuFrequency = 4.5; break;
//                case 5: myCpuFrequency = 5.0; break;
//            }

        // Decide role manually
        if (myNodeId == 0 && stage == 0) {
            int min1=0,max1=50;
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> distrib(min1, max1);

            int selected = distrib(gen);

            std::ofstream fout("task_vehicle.txt",std::ios::trunc);
            fout << selected;
            fout.close();
        }

        std::ifstream fin("task_vehicle.txt");
        if (fin >> taskVehicleId) {
            myRole = (myNodeId == taskVehicleId) ? TASK_VEHICLE : RESOURCE_VEHICLE;
        }

        EV_INFO<<"The task vehicle ID is: "<<taskVehicleId;
        if (myNodeId == taskVehicleId) {
            myCpuFrequency = 1.0;
        }
        else {
//            int random = intuniform(0,3);
//            if (random == 0){
//                myRole = TASK_VEHICLE;
//                myCpuFrequency = 1.0;
//            }
            //else{
                myRole = RESOURCE_VEHICLE;
                cpuChoice = intuniform(0, 3);
                            switch(cpuChoice) {
                                case 0: myCpuFrequency = 2.4; break;
                                case 1: myCpuFrequency = 3.0; break;
                                case 2: myCpuFrequency = 3.5; break;
                                case 3: myCpuFrequency = 4.0; break;
                                //case 4: myCpuFrequency = 4.5; break;
                                //case 5: myCpuFrequency = 5.0; break;
                            }
            //}
        }

//        EV_INFO<<"The value of roleStr is"<<roleStr<<endl;

//        if (roleStr == 0)
//            myRole = TASK_VEHICLE;
//        else
//            myRole = RESOURCE_VEHICLE;

        beaconT = new cMessage("beaconT", SEND_BEACON);
        taskTimer = new cMessage("taskTimer", SEND_TASK_REQUEST);
        mobilityUpdateTimer = new cMessage("mobilityUpdateTimer", MF_UPDATE);
        loggingTimer = new cMessage("loggingTimer",LOG_PRINT);
        refreshNeighboursEvent = new cMessage("refreshNeighbours",REFRESH_NEIGHBOUR);

//        mobility = veins::TraCIMobilityAccess().get(getParentModule());
//        std::string externalId = mobility->getExternalId();
//        std::string numberPart = externalId.substr(externalId.find('.') + 1);
//
//        myNodeId = std::stoi(numberPart);
        EV_INFO<<"The value of NodeID is: "<<myNodeId<<endl;

    }
    if (stage == 1) {
          EV_INFO<<"Inside INITSTAGE"<<endl;
          EV_INFO<<"My Role is "<<myRole<<endl;
//        scheduleAt(simTime() + uniform(0, beaconInt), beaconT);
          scheduleAt(simTime() + uniform(0.1, 0.5), beaconT);
          scheduleAt(simTime() + 5, mobilityUpdateTimer);
          scheduleAt(simTime() + 5, loggingTimer); // Start logging after 5s
          scheduleAt(simTime() + 10, refreshNeighboursEvent);  // First refresh after 10s
          if (myRole == TASK_VEHICLE) {
                      EV_INFO<<"This is a Task Vehicle and my ID is: "<<myNodeId<<endl;
                      std::vector<simtime_t> taskTimes = {100, 120, 140, 160, 185, 205, 225, 250, 275, 300}; // 10 tasks
//                       std::vector<simtime_t> taskTimes = {25, 30, 40, 60, 75, 90, 105, 120, 135, 150, 165, 180, 195, 210, 225, 240,255, 270, 295, 305}; // 20 tasks
                      //std::vector<simtime_t> taskTimes = {25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110,115, 120, 125, 130, 135, 140, 145, 150, 155, 160, 165, 170}; // 30 tasks
//                      std::vector<simtime_t> taskTimes = {25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110,115, 120, 125, 130, 135, 140, 145, 150, 155, 160, 165, 170, 175, 180, 185, 190, 195, 200, 205, 210, 215, 220}; // 40 tasks
                      for (int i = 0; i < taskTimes.size(); ++i)  {
                              //cMessage* task = new cMessage("taskTimer", SEND_TASK_REQUEST);
                              //scheduleAt(simTime()+ taskTimes[i], taskTimer);
                          cMessage* taskMsg = new cMessage(("taskTimer_" + std::to_string(i)).c_str(), SEND_TASK_REQUEST);
                          scheduleAt(taskTimes[i], taskMsg);
                          }
                      //scheduleAt(simTime() + uniform(15, 20), taskTimer);
                  }
    }
}

double OffloadApp::deadlineMembership(const char *label,
                                      double x, ScenarioProfile p)
{
    // scaling factor: in a denser scenario we treat deadlines “tighter”
    static const std::array<double,3> scale = {1.0, 0.75, 0.5};
    double s = scale[p];
    double nx = x / s;   // normalised

    if (strcmp(label,"Tight")==0) {
        if (nx <= 0.5)             return 1.0;
        if (nx <= 1.0)             return 1.0 - (nx-0.5)/0.5;
        return 0.0;
    }
    if (strcmp(label,"Moderate")==0) {
        if (nx<=0.5 || nx>=2.5)    return 0.0;
        if (nx<=1.5)               return (nx-0.5)/1.0;
        return (2.5-nx)/1.0;
    }
    // Loose
    if (nx<=2.0)                   return 0.0;
    if (nx<=3.0)                   return (nx-2.0)/1.0;
    return 1.0;
}

std::string OffloadApp::fuzzifyDeadline(double x)
{
    double t = deadlineMembership("Tight",x,currentProfile);
    double m = deadlineMembership("Moderate",x,currentProfile);
    double l = deadlineMembership("Loose",x,currentProfile);

    if (t>=m && t>=l) return "Tight";
    if (m>=l)         return "Moderate";
    return "Loose";
}

int OffloadApp::getAllowedLoss(int totalSizeB) {
    if (totalSizeB <= 256 * 1024)
        return 20; // ~20 fragments loss for 256 KB
    else if (totalSizeB <= 512 * 1024)
        return 50; // ~50 fragments loss for 512 KB
    else if (totalSizeB <= 1024 * 1024)
        return 80; // ~80 fragments loss for 1 MB
    else
        return 100; // default
}

//DISTANCE-AWARE
int OffloadApp::selectNearestNode() {
    double minDist = DBL_MAX;
    int bestNode = myNodeId;

    for (const auto& [id, info] : neighbours) {
        auto pos = mobility->getPositionAt(simTime());
        double dist = info.position.distance(inet::Coord(pos.x, pos.y, pos.z));
            //EV_INFO<<"Distance is: "<<dist<<endl;
        if (dist < minDist){
            minDist = dist, bestNode = std::stoi(id.substr(id.find('.') + 1));
            //EV_INFO<<"Shortest Distance: "<<minDist<<endl;
        }
    }

    return bestNode;
}

//CPU-AWARE
int OffloadApp::selectHighestCPUNode() {
    float maxCPU = 0.0;
    int bestNode = myNodeId;

    for (const auto& [id, info] : neighbours) {
            EV_INFO<<"My CPU: "<<info.cpuGHz<<endl;
        if (info.cpuGHz > maxCPU)
            maxCPU = info.cpuGHz, bestNode = std::stoi(id.substr(id.find('.') + 1));
            EV_INFO<<"Best CPU: "<<maxCPU<<endl;
    }

    return bestNode;
}

//RANDOM
int OffloadApp::selectRandomNode() {
    std::vector<int> candidates;
    for (const auto& [id, info] : neighbours) {
//        std::string numberPart = externalId.substr(externalId.find('.') + 1);
        candidates.push_back(std::stoi(id.substr(id.find('.') + 1)));
    }

    if (candidates.empty()) return myNodeId;

    int idx = intuniform(0, candidates.size() - 1);
    return candidates[idx];
}

void OffloadApp::executeTaskLocally()
{
    uint32_t taskId = taskCounter++;
    double cyclesPerByte = 5000.0;
    double cpuHz = myCpuFrequency * 1e9;
    uint32_t taskSize = packetSize * 1024;  // default or dynamic size
//    uint32_t taskSize = 256 * 1024;
//    uint32_t taskSize = 256 * 1024;

    simtime_t computeTime = SimTime((taskSize * cyclesPerByte) / cpuHz);

//    EV_INFO << "[Node " << myNodeId << "] Executing task locally | TaskID: "
//            << taskId << " | Size: " << taskSize << "B | Delay: "
//            << computeTime.dbl() << "s" << endl;

    // Track for KPI
    taskTimeline[taskId].sendTime = simTime();
    taskTimeline[taskId].receivedAtResourceTime = simTime();
    taskTimeline[taskId].resultSentTime = simTime() + computeTime;
    taskTimeline[taskId].resultReceivedTime = simTime() + computeTime;
    taskTimeline[taskId].completed = true;
    totalTasksAttempted++;
    totalTasksCompleted++;

    // Schedule a dummy self-message if you want delayed action (optional)
    // cMessage* doneMsg = new cMessage("localTaskComplete");
    // doneMsg->setKind(LOCAL_DONE);
    // scheduleAt(simTime() + computeTime, doneMsg);
}


int OffloadApp::selectFuzzyNode(){
    double bestScore = -1.0;
        uint32_t bestNeighborId = myNodeId; // default to myself
        Coord bestNeighborPos;

        double bestNeighborLQF = -1.0;
        double bestNeighborMF = -1.0;

        for (const auto& [nodeId, info] : neighbours) {
            double score = fuzzyDecisionNonAdaptive(
                currentCPF,    // my CPF (constant)
                info.mf,       // neighbor MF
                info.lqf       // neighbor LQF
            );

//            EV_INFO<<"Fuzzy Logic:"<<endl;

//            EV_INFO << "[Node " << myNodeId << "] Neighbor " << nodeId
//                    << " | Score=" << score
//                    << " (MF=" << info.mf << ", LQF=" << info.lqf << ", CPF= " << currentCPF
//                    << endl;

            std::string numberPart = nodeId.substr(nodeId.find('.') + 1);

            if (score > bestScore) {
                bestScore = score;
                bestNeighborId = std::stoi(numberPart);
                bestNeighborPos = info.position;
                bestNeighborLQF = info.lqf;
                bestNeighborMF = info.mf;
            }

            else if (score == bestScore) {
                // Tie breaker 1: Higher LQF
                if (info.lqf > bestNeighborLQF) {
                    bestNeighborId = std::stoi(numberPart);
                    bestNeighborLQF = info.lqf;
                    bestNeighborMF = info.mf;
                }
                // Tie breaker 2: Higher MF if LQF same
                else if (info.lqf == bestNeighborLQF && info.mf > bestNeighborMF) {
                    bestNeighborId = std::stoi(numberPart);
                    bestNeighborMF = info.mf;
                }
            }
        }

        EV_INFO << "[Node " << myNodeId << "] Offloading task to node " << bestNeighborId
                << " with score=" << bestScore << endl;

//        if (bestNeighborId == myNodeId) {
//            EV_INFO << "[Node " << myNodeId << "] Executing task locally!" << endl;
//            executeTaskLocally();
//            // Call your task execution function here
//        }
//        else {
//            EV_INFO << "[Node " << myNodeId << "] Offloading task to node " << bestNeighborId << endl;
//            // Send task packet to bestNeighborId
//            bestTONeighborId = bestNeighborId;
//        }

        return bestNeighborId;
}


void OffloadApp::finish()
{
    if (myNodeId != taskVehicleId) return;

    double totalACT = 0, totalAET = 0, totalACOT = 0;
    int completedTasks = 0;

    for (const auto& [taskId, m] : taskTimeline) {
        if (!m.completed){
            //EV_INFO<<"Not completed"<<endl;
            continue;}
        if (m.receivedAtResourceTime == SIMTIME_ZERO){
            //EV_INFO<<"SimTime recorded is zero"<<endl;
            continue;
        }

        totalACT += SIMTIME_DBL(m.resultReceivedTime - m.sendTime);
        totalAET += SIMTIME_DBL(m.resultSentTime - m.receivedAtResourceTime);
//        totalACOT += SIMTIME_DBL(m.receivedAtResourceTime - m.sendTime);
        totalACOT += SIMTIME_DBL(m.receivedAtResourceTime - m.sendTime);

//        EV_INFO << "[KPI Debug] TaskID: " << taskId
//                << ", send=" << m.sendTime
//                << ", recvAtRes=" << m.receivedAtResourceTime
//                << ", sentBack=" << m.resultSentTime
//                << ", recvResult=" << m.resultReceivedTime << endl;

        completedTasks++;
    }

    double ACT = completedTasks ? totalACT / completedTasks : 0;
    double AET = completedTasks ? totalAET / completedTasks : 0;
    double ACOT = completedTasks ? totalACOT / completedTasks : 0;
    double TCR = totalTasksAttempted ? double(totalTasksCompleted) / totalTasksAttempted : 0;

    recordScalar("ProfileSwitchCount", profileSwitchCount);
    recordScalar("ACT (Avg Completion Time)", ACT);
    recordScalar("AET (Avg Execution Time)", AET);
    recordScalar("ACOT (Avg Communication Time)", ACOT);
    recordScalar("TCR (Task Completion Ratio)", TCR);

//    std::ofstream csv("results_"+to_string(packetSize)+"/250veh_kpis.csv", std::ios::app);  // append mode
    std::ofstream csv("results/normalfuzzy_50veh_kpis.csv", std::ios::app);  // append mode

    // Write header only once (if file is new)
    static bool headerWritten = false;
    if (!headerWritten && csv.tellp() == 0) {
        csv << "Packet Size is: "<< packetSize <<"\n";
        csv << "NodeId,ACT_ms,AET_ms,ACOT_ms,TCR,PSC\n";
        headerWritten = true;
    }

    // Write this node's KPIs
    csv << myNodeId << "," << (ACT * 1000) << "," << (AET * 1000) << "," << (ACOT * 1000) << "," << TCR <<",ProfileSwitches: "<<profileSwitchCount<<"\n";

    csv.close();
}

OffloadApp::FuzzyRank OffloadApp::fuzzyRule_Urban(std::string cpfLevel, std::string mfLevel, std::string lqfLevel, std::string deadlineLevel)
{
    // Rules for Urban scenario with Deadline integration
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Good;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Bad;

    return VeryBad; // default fallback
}

OffloadApp::FuzzyRank OffloadApp::fuzzyRule_Highway(std::string cpfLevel, std::string mfLevel, std::string lqfLevel, std::string deadlineLevel)
{
    // Rules for Highway scenario with Deadline integration
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Perfect;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Good;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Moderate") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong" && deadlineLevel == "Tight") return Acceptable;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium" && deadlineLevel == "Tight") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Loose") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Moderate") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak" && deadlineLevel == "Tight") return Unpreferable;

    return VeryBad; // default fallback
}


OffloadApp::FuzzyRank OffloadApp::fuzzyRule(std::string cpfLevel, std::string mfLevel, std::string lqfLevel)
{
    // Directly encoding Table 1
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Strong") return Perfect;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Medium") return Good;
    if (cpfLevel == "High" && mfLevel == "Stable" && lqfLevel == "Weak") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Strong") return Good;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Medium") return Acceptable;
    if (cpfLevel == "High" && mfLevel == "Medium" && lqfLevel == "Weak") return Bad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Strong") return Unpreferable;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Medium") return Bad;
    if (cpfLevel == "High" && mfLevel == "Unstable" && lqfLevel == "Weak") return VeryBad;

    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Strong") return Good;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Medium") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Stable" && lqfLevel == "Weak") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Strong") return Acceptable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Medium") return Unpreferable;
    if (cpfLevel == "Medium" && mfLevel == "Medium" && lqfLevel == "Weak") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Strong") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Medium") return Bad;
    if (cpfLevel == "Medium" && mfLevel == "Unstable" && lqfLevel == "Weak") return VeryBad;

    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Strong") return Unpreferable;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Medium") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Stable" && lqfLevel == "Weak") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Strong") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Medium") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Medium" && lqfLevel == "Weak") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Strong") return Bad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Medium") return VeryBad;
    if (cpfLevel == "Low" && mfLevel == "Unstable" && lqfLevel == "Weak") return VeryBad;

    return VeryBad; // default fallback
}

// +++ NEW +++
void OffloadApp::updateScenarioProfile()
{
    /* very crude heuristic just for testing:
     *  - if we currently see >=25 neighbours     -> STRESS
     *  - else                                    -> HIGHWAY
     */
//    size_t neigh = neighbours.size();
//        ScenarioProfile old = currentProfile;
//
//        if      (neigh < 10)  currentProfile = LOW_DENSITY;
//        else if (neigh < 30)  currentProfile = MEDIUM_DENSITY;
//        else                  currentProfile = HIGH_DENSITY;
//
//        if (old != currentProfile)
//            EV_INFO << "[Profile] Switched to "
//                    << (currentProfile==LOW_DENSITY? "LOW" :
//                       (currentProfile==MEDIUM_DENSITY? "MEDIUM":"HIGH"))
//                    << " density profile\n";

        ScenarioProfile newProf = (neighbours.size() >= 20) ? URBAN : HIGHWAY;

            if (newProf != currentProfile) {
                currentProfile = newProf;
                EV_INFO << "[AdaptiveFuzzy] switched to "
                        << currentProfile << " at " << simTime() << endl;
                recordScalar("FuzzyProfile", (int)currentProfile);   // 0/1
            }
}


void OffloadApp::updateAllFactors()
{
    pruneOldNeighbours();

    if (neighbours.empty())
        return;

    double alpha = 0.7;  // Smoothing constant

    simtime_t now = simTime();
    simtime_t window = 10;  // 10-second sliding window
    int expectedBeacons = 10;  // because 1 beacon/sec

    // 1. Update Mobility Factor (MF)

    double mySpeed = mobility->getSpeed();
    double sumNeighborSpeed = 0.0;
    double maxNeighborSpeed = -1e9;
    double minNeighborSpeed = 1e9;
    int neighborCount = 0;

    for (const auto& [nodeId, info] : neighbours) {
        sumNeighborSpeed += info.velocity;
        maxNeighborSpeed = std::max(maxNeighborSpeed, info.velocity);
        minNeighborSpeed = std::min(minNeighborSpeed, info.velocity);
        neighborCount++;
    }

    double avgNeighborSpeed = (neighborCount > 0) ? (sumNeighborSpeed / neighborCount) : 0.0;

    for (auto& [nodeId, info] : neighbours) {
        // --- Update Mobility Factor (MF) ---

        double numerator = fabs(info.velocity - avgNeighborSpeed);
        double denominator = fabs(maxNeighborSpeed - minNeighborSpeed);

        info.rawMF = (denominator == 0.0) ? 1.0 : (1.0 - (numerator / denominator));
        info.mf = (1 - alpha) * info.mf + alpha * info.rawMF;

//        EV_INFO << "[MF] Node " << nodeId
//                << " | rawMF=" << info.rawMF
//                << " | smoothedMF=" << info.mf
//                << " at " << simTime() << endl;
    }

    // 2. Update Link Quality Factor (LQF)

    for (auto& [nodeId, info] : neighbours) {
        // Remove timestamps older than 10 seconds
        while (!info.beaconTimestamps.empty() && now - info.beaconTimestamps.front() > window)
            info.beaconTimestamps.pop_front();

        int received = info.beaconTimestamps.size();

        info.rawLQF = (double)received / expectedBeacons;
        if (info.rawLQF > 1.0) info.rawLQF = 1.0;

        info.lqf = (1 - alpha) * info.lqf + alpha * info.rawLQF;

//        EV_INFO << "[LQF] Node " << nodeId
//                << " | rawLQF=" << info.rawLQF
//                << " | smoothedLQF=" << info.lqf
//                << " at " << simTime() << endl;
    }

    // 3. Update CPF

    currentCPF = computeCPF();

//    EV_INFO << "[CPF] Node " << myNodeId
//            << " | currentCPF=" << currentCPF
//            << " at " << simTime() << endl;
}


void OffloadApp::logStatus()
{
    double avgMF = 0.0;
    double avgLQF = 0.0;
    int count = 0;

    for (const auto& [nodeId, info] : neighbours) {
        avgMF += info.mf;
        avgLQF += info.lqf;
        count++;
    }

    if (count > 0) {
        avgMF /= count;
        avgLQF /= count;
    }

//    EV_INFO << "[Node=" << myNodeId
//            << "] Time=" << simTime()
//            << " | CPF=" << currentCPF
//            << " | AvgMF=" << avgMF
//            << " | AvgLQF=" << avgLQF
//            << endl;
}

void OffloadApp::pruneOldNeighbours() {
    simtime_t threshold = simTime() - 15;  // 15-second timeout

    for (auto it = neighbours.begin(); it != neighbours.end(); ) {
        if (it->second.beaconTimestamps.empty() || it->second.beaconTimestamps.back() < threshold)
            it = neighbours.erase(it);
        else
            ++it;
    }
}

void OffloadApp::handleSelfMsg(cMessage* msg)
{

    EV_INFO << "handleSelfMsg triggered, msgKind=" << msg->getKind() << endl;

    if (msg->getKind() == SEND_BEACON) {
        auto bsm = buildHelloBeacon();
        EV_INFO << "Sending HelloBeacon to lower layer" << endl;
        sendDown(bsm);
        scheduleAt(simTime() + beaconInt, beaconT);
        //printNeighbourTable();
        return;
    }
    else if (msg->getKind() == SEND_TASK_REQUEST) {
                ScenarioProfile oldProfile = currentProfile;

                updateScenarioProfile();  // This may change the profile

                if (oldProfile != currentProfile)
                    profileSwitchCount++;

                sendTaskRequest();
                EV_INFO << "Sending task Request to lower layer" << endl;
                //scheduleAt(simTime() + taskInt, taskTimer);
                return;
        }
    else if(msg->getKind() == MF_UPDATE){
        updateAllFactors();
        scheduleAt(simTime() + 1, mobilityUpdateTimer);
        return;
    }
    else if(msg->getKind() == LOG_PRINT){
            logStatus();
            scheduleAt(simTime() + 1, loggingTimer);
            return;
        }
    else if (msg->getKind() == SEND_TASK_RESULT) {
        if (!lastTaskRequest) {
                EV_WARN << "[Node " << myNodeId << "] No TaskRequest stored. Cannot send TaskResult. Ignoring." << endl;
                return;
            }
        EV_INFO << "Sending TaskResult to requester" << endl;

        taskTimeline[lastTaskRequest->getTaskId()].resultSentTime = simTime();

        EV_INFO<<"Result Sending time: "<< taskTimeline[lastTaskRequest->getTaskId()].resultSentTime<<endl;

        auto res = buildTaskResult(lastTaskRequest->getOffloaderId(), lastTaskRequest->getTaskId(),taskTimeline[lastTaskRequest->getTaskId()].receivedAtResourceTime);
        sendDown(res);

        EV_INFO << "[Node " << myNodeId << "] TaskResult sent to node "
                << res->getRecipientId() << ", TaskID: " << res->getTaskId() << endl;

        delete lastTaskRequest;
        lastTaskRequest = nullptr;
        return;
    }
    else if(msg->getKind() == REFRESH_NEIGHBOUR) {
        pruneOldNeighbours();  // Clear old entries based on timestamp
        updateScenarioProfile();  // If you're using scenario switching logic
        scheduleAt(simTime() + 10, refreshNeighboursEvent);  // Schedule next refresh
        return;
    }

    BaseApplLayer::handleSelfMsg(msg);
}

veins::HelloBeaconMessage* OffloadApp::buildHelloBeacon()
{
    //EV_INFO << "Building HelloBeaconMessage, seq=" << seqCounter << endl;

    auto pos = mobility->getPositionAt(simTime());

    auto bsm = new veins::HelloBeaconMessage("HelloBeacon");
    bsm->setRecipientAddress(-1);
    bsm->setChannelNumber(1);

    bsm->setSeqNum(seqCounter++);
    bsm->setNodeId(mobility->getExternalId().c_str());
    bsm->setCpuGHz(myCpuFrequency);
    bsm->setPosition(inet::Coord(pos.x, pos.y, pos.z));
    bsm->setVelocity(mobility->getSpeed());

    bsm->setByteLength(150);

    return bsm;
}

veins::TaskRequestMessage* OffloadApp::buildTaskRequest(int targetNodeId)
{
    //EV_INFO << "Building TaskRequest Message, seq=" << taskCounter << endl;

    uint64_t taskSizeB = packetSize*1024; // 256KB
//    uint32_t taskSizeB = 1024 * 1024; // 512KB
//    uint32_t taskSizeB = 1024 * 1024; // 1MB

    auto pos = mobility->getPositionAt(simTime());

    auto req = new veins::TaskRequestMessage("TaskRequest");
    req->setChannelNumber(1);

    req->setTaskId(taskCounter++);
    req->setDataSizeB(taskSizeB);

    // Set IDs
    req->setOffloaderId(myNodeId);  // assuming myNodeId is int or uint32_t
    req->setRecipientId(targetNodeId);

    // Set motion data
    req->setPosition(inet::Coord(pos.x, pos.y, pos.z));
    req->setVelocity(mobility->getSpeed());

    // Set total byte size to 256KB
    //req->setByteLength(taskSizeB);  // 262144 bytes

    return req;
}

veins::TaskResultMessage* OffloadApp::buildTaskResult(int originalOffloaderId, uint32_t taskId,simtime_t rxTime)
{
    auto pos = mobility->getPositionAt(simTime());

    auto res = new veins::TaskResultMessage("TaskResult");
    res->setTaskId(taskId);
    res->setSenderId(myNodeId);                  // ID of the vehicle processing the task
    res->setRecipientId(originalOffloaderId);    // Who requested the task (offloader)
    res->setOffloaderPosition(inet::Coord(pos.x, pos.y, pos.z));              // Optional: return our current position

    res->setChannelNumber(1);                    // standard 802.11p control channel
    res->setByteLength(256);              // Simulated size of result (256 KB)

    res->setReqRxTime(rxTime);

//    EV_INFO<<"The value of Created Time is"<<lastTaskRequest->getCreatedTime();
//    EV_INFO<<"The value of Computed time is(buildTaskResult): "<<computedTime;

    res->setCreatedTime(rxTime);
    res->setProcessedTime(computedTime - taskTimeline[taskId].receivedAtResourceTime);
    res->setResponseSentTime(simTime());

    return res;
}


void OffloadApp::scheduleTaskResult(veins::TaskRequestMessage* task)
{
    double cyclesPerByte = 1000.0;
    double cpuHz = myCpuFrequency * 1e9;
    double delaySeconds = (task->getDataSizeB() * cyclesPerByte) / cpuHz;

    computedTime = simTime() + delaySeconds;

//    EV_INFO<<"The value of SimTime time is: "<<simTime();
//    EV_INFO<<"The value of Delay is: "<<delaySeconds;
//    EV_INFO<<"The value of Computed time is: "<<computedTime;

//    EV_INFO << "[Node " << myNodeId << "] Processing task... will respond in "
//            << delaySeconds << " seconds" << endl;

    if (!taskResultTimer)
        taskResultTimer = new cMessage("taskResultTimer", SEND_TASK_RESULT);

    scheduleAt(computedTime, taskResultTimer);
}

veins::TaskRequestMessage* OffloadApp::reassembleTask(std::map<int, veins::TaskRequestMessage*>& frags)
{
//    auto first = frags.begin()->second->dup();  // clone first frag
//    for (auto& [id, frag] : frags) delete frag;
//    return first;

        auto first = frags.begin()->second;

        auto task = new veins::TaskRequestMessage("ReassembledTask");
        task->setTaskId(first->getTaskId());
        task->setOffloaderId(first->getOffloaderId());
        task->setRecipientId(myNodeId);
        task->setDataSizeB(first->getDataSizeB());
        task->setVelocity(first->getVelocity());
        task->setPosition(first->getPosition());

        // Set correct ByteLength (total)
        task->setByteLength(first->getDataSizeB());
        task->setCreatedTime(first->getCreatedTime()); // propagate timestamp

        // Clean up old fragments
        for (auto& [id, frag] : frags) delete frag;

        return task;
    }


void OffloadApp::handleLowerMsg(cMessage* msg)
{
    auto hello = dynamic_cast<veins::HelloBeaconMessage*>(msg);
    NeighbourInfo info;
    if (hello) {

        auto it = neighbours.find(hello->getNodeId());
        if (it != neighbours.end()) {
                    it->second.beaconTimestamps.push_back(simTime());
                    it->second.position = hello->getPosition();
                    it->second.velocity = hello->getVelocity();
        }
        else{
//        NeighbourInfo info;

        /*
         *  std::string nodeId;
            simtime_t lastSeen;
            float     cpuGHz;
            inet::Coord     position;
            double    velocity;
         */

        info.nodeId = hello->getNodeId();
        info.cpuGHz   = hello->getCpuGHz();
        info.position      = hello->getPosition();
        info.velocity      = hello->getVelocity();
        info.beaconTimestamps.push_back(simTime());
        neighbours[info.nodeId] = info;
        }

//        EV_INFO << "[RECV] HelloBeacon from " << hello->getNodeId()
//                << ", CPU=" << hello->getCpuGHz()
//                << ", pos=(" << hello->getPosition().x << ", " << hello->getPosition().y << ")"
//                << ", vel=" << hello->getVelocity()<< endl;

        delete msg;
        return;
    }
//    else if (auto req = dynamic_cast<veins::TaskRequestMessage*>(msg)) {
//
//        if (req->getRecipientId() != myNodeId) {
//                EV_INFO << "[Node " << myNodeId << "] TaskRequest not meant for me (dest=" << req->getRecipientId() << "). Discarding." << endl;
//                delete req;
//                return;
//            }
//
//        EV_INFO << "[Node " << myNodeId << "] Received TaskRequest from Node "
//                    << req->getOffloaderId()
//                    << " | TaskID: " << req->getTaskId()
//                    << " | Size: " << req->getDataSizeB() << " bytes"
//                    << endl;
////        // Store info for delayed response
////        lastTaskRequest = req->dup();
////        taskTimeline[req->getTaskId()].receivedAtResourceTime = simTime();
////        scheduleTaskResult(lastTaskRequest);
//
//        int taskId = req->getTaskId();
//        int fragId = req->getFragmentId();
//        int totalFrags = req->getTotalFragments();
//
//        EV_INFO << "[Node " << myNodeId << "] Storing fragment " << fragId
//                << " for TaskID: " << taskId << ". Already have "
//                << taskFragmentsBuffer[taskId].size() << "/" << totalFrags << " fragments." << endl;
//
//        if (taskFragmentsBuffer[taskId].count(fragId)) {
//            EV_WARN << "Duplicate fragment ID " << fragId << " for Task " << taskId << ". Overwriting!" << endl;
//        }
//
//
////        EV_INFO << "[Node " << myNodeId << "] Received fragment " << fragId
////                << " of TaskID: " << taskId << " from Node " << req->getOffloaderId()
////                << " | Size: " << req->getDataSizeB() << " bytes" << endl;
//
//        EV_INFO<<"Total Number of fragments are: "<<totalFrags<<endl;
//
//        taskFragmentsBuffer[taskId][fragId] = req->dup();
//        EV_INFO<<"The size of the buffer is: "<<taskFragmentsBuffer[taskId].size()<<endl;
//
//        if ((int)taskFragmentsBuffer[taskId].size() == totalFrags) {
//            EV_INFO << "[Node " << myNodeId << "] All " << totalFrags << " fragments received for TaskID "
//                    << taskId << ". Proceeding to execution." << endl;
//
//            lastTaskRequest = reassembleTask(taskFragmentsBuffer[taskId]);
//
//            taskTimeline[taskId].receivedAtResourceTime = simTime();
////            EV_INFO<<"The packet has been received at: "<<taskTimeline[taskId].receivedAtResourceTime<<endl;
//
//            taskFragmentsBuffer.erase(taskId);  // free memory
//            scheduleTaskResult(lastTaskRequest);
//        }
//        EV_INFO<<"Fragments are getting lost"<<endl;
//        delete req;
//        return;
//
//    }
    else if (auto req = dynamic_cast<veins::TaskRequestMessage*>(msg)) {

        if (req->getRecipientId() != myNodeId) {
            EV_INFO << "[Node " << myNodeId << "] TaskRequest not meant for me (dest=" << req->getRecipientId() << "). Discarding." << endl;
            delete req;
            return;
        }

        int taskId = req->getTaskId();
        int fragId = req->getFragmentId();
        int totalFrags = req->getTotalFragments();

        EV_INFO << "[Node " << myNodeId << "] Received fragment " << fragId
                << " of TaskID: " << taskId << " from Node " << req->getOffloaderId()
                << " | Size: " << req->getDataSizeB() << " bytes" << endl;

        EV_INFO << "Total Number of fragments are: " << totalFrags << endl;

        if (taskTimeline[taskId].completed) {
                    EV_INFO << "[Node " << myNodeId << "] Discarding fragment for already completed TaskID: " << taskId << endl;
                    delete req;
                    return;
                }

        if (taskFragmentsBuffer[taskId].count(fragId) == 0) {
            taskFragmentsBuffer[taskId][fragId] = req->dup();
        } else {
            EV_WARN << "[Node " << myNodeId << "] Duplicate fragment " << fragId
                    << " for TaskID " << taskId << ". Skipping storage." << endl;
        }

        EV_INFO << "The size of the buffer is: " << taskFragmentsBuffer[taskId].size() << endl;

        //if ((int)taskFragmentsBuffer[taskId].size() == totalFrags) {
        int receivedCount = taskFragmentsBuffer[taskId].size();
        int allowedLoss = getAllowedLoss(req->getDataSizeB());
        int lostFragments = totalFrags - receivedCount;

        if (lostFragments <= allowedLoss) {
            EV_INFO << "[Node " << myNodeId << "] Proceeding with task " << taskId
                        << " despite " << lostFragments << " missing fragments out of " << totalFrags << endl;


            lastTaskRequest = reassembleTask(taskFragmentsBuffer[taskId]);
            taskTimeline[taskId].receivedAtResourceTime = simTime();

            taskFragmentsBuffer.erase(taskId);  // free memory
            scheduleTaskResult(lastTaskRequest);
        }

        delete req;
        return;
    }

    else if (auto res = dynamic_cast<veins::TaskResultMessage*>(msg)) {

        if (res->getRecipientId() != myNodeId) {
                EV_INFO << "[Node " << myNodeId << "] TaskResult not for me (dest=" << res->getRecipientId() << "). Discarding." << endl;
                delete res;
                return;
            }

        if (taskTimeline[res->getTaskId()].sendTime == SIMTIME_ZERO) {
            EV_WARN << "[Node " << myNodeId << "] WARNING: Task " << res->getTaskId()
                    << " had no sendTime logged!" << endl;
        }

//        simtime_t req_start = lastTaskRequest->getCreatedTime();
        simtime_t res_start = res->getCreatedTime();
        simtime_t processed = res->getProcessedTime();
        simtime_t sentBack  = res->getResponseSentTime();
        simtime_t end       = simTime();

//        taskTimeline[res->getTaskId()].resultReceivedTime = simTime();
//        taskTimeline[res->getTaskId()].completed = true;
        //taskTimeline[res->getTaskId()].receivedAtResourceTime = res->getArrivalTime();
        auto& timeline = taskTimeline[res->getTaskId()];
        //timeline.sendTime                = req_start;
        timeline.receivedAtResourceTime = res_start;
        timeline.resultSentTime         = sentBack;
        timeline.resultReceivedTime     = end;
        timeline.completed              = true;

        totalTasksCompleted++;
//
        EV_INFO << "[Node " << myNodeId << "] Received TaskResult from Node "
                    << res->getSenderId()
                    << " | TaskID: " << res->getTaskId()
                    << endl;
//
//        EV_INFO<<"Task Sent from T_V at time: "<<taskTimeline[res->getTaskId()].sendTime;
//        EV_INFO<<"Task Received at R_V at time: "<<res_start;
//        EV_INFO<<"Task Result sent from R_V at time: "<<sentBack;
//        EV_INFO<<"Task Result received at T_V at time: "<<end;

        delete res;
        return;
    }
    delete msg;
}

double OffloadApp::computeCPF()
{
    if (neighbours.empty())
        return 1.0;  // No neighbors -> assume CPF=1.0 (strongest)

    float maxNeighborCPU = -1.0;
    for (const auto& [nodeId, info] : neighbours) {
        if (info.cpuGHz > maxNeighborCPU) {
            maxNeighborCPU = info.cpuGHz;
        }
    }

    if (maxNeighborCPU <= 0)
        return 1.0;

    return myCpuFrequency / maxNeighborCPU;
}

double OffloadApp::computeMF()
{
    if (neighbours.empty())
        return 1.0;  // No neighbors -> stable

    double sumVel = 0.0;
    double maxVel = -1e9;
    double minVel = 1e9;
    int count = 0;

    /*
            *  std::string nodeId;
               simtime_t lastSeen;
               float     cpuGHz;
               inet::Coord     position;
               double    velocity;
            */

    for (const auto& [nodeId, info] : neighbours) {
        double vel = info.velocity;
        sumVel += vel;
        maxVel = std::max(maxVel, vel);
        minVel = std::min(minVel, vel);
        count++;
    }

    if (count == 0)
        return 1.0;

    double avgNeighborVel = sumVel / count;

    double myVel = mobility->getSpeed();

    double numerator = fabs(myVel - avgNeighborVel);
    double denominator = fabs(maxVel - minVel);

    if (denominator == 0)
        return 1.0;

    return 1.0 - (numerator / denominator);
}

//###################
//START OF FUZZY LOGIC
//###################

OffloadApp::FuzzyValue OffloadApp::fuzzifyCPF(double cpf)
{
    FuzzyValue res = {0,0,0};
    if (cpf <= 0.6) {
        res.low = 1.0;
    }
    else if (cpf <= 0.8) {
        res.low = (0.8 - cpf) / 0.2;
        res.medium = (cpf - 0.6) / 0.2;
    }
    else {
        res.high = (cpf - 0.8) / 0.2;
        if (res.high > 1.0) res.high = 1.0;
    }
    return res;
}

OffloadApp::FuzzyValue OffloadApp::fuzzifyMF(double mf)
{
    FuzzyValue res = {0,0,0};
    if (mf <= 0.4) {
        res.low = 1.0;
    }
    else if (mf <= 0.6) {
        res.low = (0.6 - mf) / 0.2;
        res.medium = (mf - 0.4) / 0.2;
    }
    else {
        res.high = (mf - 0.6) / 0.4;
        if (res.high > 1.0) res.high = 1.0;
    }
    return res;
}

OffloadApp::FuzzyValue OffloadApp::fuzzifyLQF(double lqf)
{
    FuzzyValue res = {0,0,0};
    if (lqf <= 0.6) {
        res.low = 1.0;
    }
    else if (lqf <= 0.8) {
        res.low = (0.8 - lqf) / 0.2;
        res.medium = (lqf - 0.6) / 0.2;
    }
    else {
        res.high = (lqf - 0.8) / 0.2;
        if (res.high > 1.0) res.high = 1.0;
    }
    return res;
}

//###################
//END OF FUZZY LOGIC
//###################

double OffloadApp::fuzzyCenter(FuzzyRank rank)
{
    switch(rank) {
        case VeryBad: return 0.0;
        case Bad: return 0.2;
        case Unpreferable: return 0.4;
        case Acceptable: return 0.6;
        case Good: return 0.8;
        case Perfect: return 1.0;
    }
    return 0.0;
}

double OffloadApp::fuzzyDecisionAdaptive(double cpf, double mf, double lqf)
{
    auto cpfFuzzy = fuzzifyCPF(cpf);
    auto mfFuzzy = fuzzifyMF(mf);
    auto lqfFuzzy = fuzzifyLQF(lqf);
    std::string dlFuzzy = fuzzifyDeadline(taskDeadline);

    EV_INFO << "[FuzzyInput] CPF=" << cpf << ", MF=" << mf << ", LQF=" << lqf << ", Deadline=" << dlFuzzy << ", Profile=" << currentProfile << endl;

    double w = 1.0;                 // default for Moderate
        if (dlFuzzy == "Tight")  w = 1.2;
        else if (dlFuzzy=="Loose") w = 0.8;
    FuzzyRank out;

    std::map<FuzzyRank, double> consequentStrength; // max strength for each output

    std::vector<std::tuple<std::string, double>> cpfLevels = {
        {"Low", cpfFuzzy.low}, {"Medium", cpfFuzzy.medium}, {"High", cpfFuzzy.high}
    };
    std::vector<std::tuple<std::string, double>> mfLevels = {
        {"Unstable", mfFuzzy.low}, {"Medium", mfFuzzy.medium}, {"Stable", mfFuzzy.high}
    };
    std::vector<std::tuple<std::string, double>> lqfLevels = {
        {"Weak", lqfFuzzy.low}, {"Medium", lqfFuzzy.medium}, {"Strong", lqfFuzzy.high}
    };

    for (auto& [cpfLabel, cpfDeg] : cpfLevels) {
        if (cpfDeg == 0.0) continue;
        for (auto& [mfLabel, mfDeg] : mfLevels) {
            if (mfDeg == 0.0) continue;
            for (auto& [lqfLabel, lqfDeg] : lqfLevels) {
                if (lqfDeg == 0.0) continue;
                double minDeg = std::min({cpfDeg, mfDeg, lqfDeg, w}); // MIN for rule

                if(currentProfile == HIGHWAY)
                    out = fuzzyRule_Highway(cpfLabel, mfLabel, lqfLabel, dlFuzzy);
                else
                    out = fuzzyRule_Urban(cpfLabel, mfLabel, lqfLabel, dlFuzzy);

                // MAX among same outputs
                if (consequentStrength.find(out) == consequentStrength.end())
                    consequentStrength[out] = minDeg;
                else
                    consequentStrength[out] = std::max(consequentStrength[out], minDeg);
            }
        }
    }

    // Defuzzify based on final strengths
    double numerator = 0.0;
    double denominator = 0.0;

    for (const auto& [out, strength] : consequentStrength) {
        numerator += strength * fuzzyCenter(out);
        denominator += strength;
    }

    if (denominator == 0.0)
        return 0.0;



    double raw = numerator / denominator;

    return raw * w;
}

double OffloadApp::fuzzyDecisionNonAdaptive(double cpf, double mf, double lqf)
{
    auto cpfFuzzy = fuzzifyCPF(cpf);
    auto mfFuzzy = fuzzifyMF(mf);
    auto lqfFuzzy = fuzzifyLQF(lqf);

    std::map<FuzzyRank, double> consequentStrength; // max strength for each output

    std::vector<std::tuple<std::string, double>> cpfLevels = {
        {"Low", cpfFuzzy.low}, {"Medium", cpfFuzzy.medium}, {"High", cpfFuzzy.high}
    };
    std::vector<std::tuple<std::string, double>> mfLevels = {
        {"Unstable", mfFuzzy.low}, {"Medium", mfFuzzy.medium}, {"Stable", mfFuzzy.high}
    };
    std::vector<std::tuple<std::string, double>> lqfLevels = {
        {"Weak", lqfFuzzy.low}, {"Medium", lqfFuzzy.medium}, {"Strong", lqfFuzzy.high}
    };

    for (auto& [cpfLabel, cpfDeg] : cpfLevels) {
        if (cpfDeg == 0.0) continue;
        for (auto& [mfLabel, mfDeg] : mfLevels) {
            if (mfDeg == 0.0) continue;
            for (auto& [lqfLabel, lqfDeg] : lqfLevels) {
                if (lqfDeg == 0.0) continue;
                double minDeg = std::min({cpfDeg, mfDeg, lqfDeg}); // MIN for rule

                FuzzyRank out = fuzzyRule(cpfLabel, mfLabel, lqfLabel);

                // MAX among same outputs
                if (consequentStrength.find(out) == consequentStrength.end())
                    consequentStrength[out] = minDeg;
                else
                    consequentStrength[out] = std::max(consequentStrength[out], minDeg);
            }
        }
    }

    // Defuzzify based on final strengths
    double numerator = 0.0;
    double denominator = 0.0;

    for (const auto& [out, strength] : consequentStrength) {
        numerator += strength * fuzzyCenter(out);
        denominator += strength;
    }

    if (denominator == 0.0)
        return 0.0;

    return numerator / denominator;
}

std::vector<veins::TaskRequestMessage*> OffloadApp::buildTaskFragments(int targetNodeId) {
    int taskId = taskCounter++;
    uint64_t totalSize = packetSize * 1024;  // or 512*1024, 1*1024*1024
    int fragmentSize = 1000;
    int totalFragments = std::ceil((double)totalSize / fragmentSize);

    auto pos = mobility->getPositionAt(simTime());

    std::vector<veins::TaskRequestMessage*> fragments;

    for (int i = 0; i < totalFragments; ++i) {
        int thisSize = (i == totalFragments - 1) ? (totalSize - i * fragmentSize) : fragmentSize;

        auto frag = new veins::TaskRequestMessage("TaskFragment");
        frag->setChannelNumber(1);
        frag->setTaskId(taskId);
        frag->setFragmentId(i);
        frag->setTotalFragments(totalFragments);
        frag->setFragmentSizeB(thisSize);
        frag->setByteLength(thisSize);
        frag->setDataSizeB(totalSize);  // optional

        frag->setOffloaderId(myNodeId);
        frag->setRecipientId(targetNodeId);
        frag->setPosition(inet::Coord(pos.x, pos.y, pos.z));
        frag->setVelocity(mobility->getSpeed());

        frag->setCreatedTime(simTime());

        fragments.push_back(frag);
    }

    // Log and track KPI
    taskTimeline[taskId].sendTime = simTime();
    //EV_INFO<<"Sending time: "<<taskTimeline[taskId].sendTime<<endl;
    totalTasksAttempted++;

    return fragments;
}

void OffloadApp::sendTaskRequest()
{

    switch (offloadingMode) {
        case FUZZY:{
            EV_INFO<<"FUZZY ALGO EXECUTING"<<endl;
            bestTONeighborId = selectFuzzyNode(); break;
        }
        case DISTANCE_AWARE:{
            EV_INFO<<"DISTANCE-AWARE ALGO EXECUTING"<<endl;
            bestTONeighborId = selectNearestNode(); break;
        }
        case CPU_AWARE:{
            EV_INFO<<"CPU-AWARE ALGO EXECUTING"<<endl;
            bestTONeighborId = selectHighestCPUNode(); break;
        }
        case RANDOM:{
            EV_INFO<<"RANDOM ALGO EXECUTING"<<endl;
            bestTONeighborId = selectRandomNode(); break;
        }
        case LOCAL:{
            EV_INFO<<"EXECUTING LOCALLY"<<endl;
            executeTaskLocally(); return;
        }
        default:{
            EV_WARN << "Invalid offloading mode! Defaulting to local execution." << endl;
            bestTONeighborId = myNodeId;
        }
    }

    if (bestTONeighborId == myNodeId)   // local execution selected by any algo
        { executeTaskLocally(); return; }

//    auto pkt = buildTaskRequest(bestTONeighborId);
    std::vector<veins::TaskRequestMessage*> fragments = buildTaskFragments(bestTONeighborId);
    //taskTimeline[pkt->getTaskId()].sendTime = simTime();
    //totalTasksAttempted++;
    //sendDown(pkt);

    for (auto* frag : fragments) {
            sendDown(frag);
        }
}

void OffloadApp::printNeighbourTable() const
{
    EV_INFO << "--- Neighbour Table @ " << simTime() << " ---" << endl;
    for (const auto& [nodeId, info] : neighbours) {
        EV_INFO << "Node " << nodeId
                << " | CPU=" << info.cpuGHz
                << " | Pos=" << info.position
                << " | Vel=" << info.velocity <<endl;
    }
}



