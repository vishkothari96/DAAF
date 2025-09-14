#!/bin/bash

# Define constants
CONFIG_FILE="simulations/check/ned_files/omnetpp.ini"
NED_PATH="src:simulations:../../inet4.5/examples:../../inet4.5/showcases:../../inet4.5/src:../../inet4.5/tests/validation:../../inet4.5/tests/networks:../../inet4.5/tutorials:../../veins-veins-5.3.1/src/veins:../../veins-veins-5.3.1/subprojects/veins_inet/src/veins_inet"
LIBS="-l out/clang-release/src/libtoyexample.so -l ../../veins-veins-5.3.1/subprojects/veins_inet/src/veins_inet -l ../../veins-veins-5.3.1/src/veins"

#PACKET_SIZES=(64 128 256 512 1024)
PACKET_SIZES=(512)

# Create results directory with timestamp
TIMESTAMP=$(date +%Y%m%d_%H%M%S)
mkdir -p run_logs_$TIMESTAMP


for algo in {0..0}; do
  for size in "${PACKET_SIZES[@]}"; do
    echo "Running algorithm $algo with packet size $size KB"
    for run in {1..75}; do
      LOG_FILE="run_logs_$TIMESTAMP/algo${algo}_size${size}_run${run}.log"
      echo "  ➤ Run $run → $LOG_FILE"
      opp_run -f "$CONFIG_FILE" -u Cmdenv -n "$NED_PATH" $LIBS \
        --*.node[*].app[*].offloadingMode=$algo \
        --*.node[*].app[*].packetSize=$size \
        > "$LOG_FILE"
    done
  done
done
