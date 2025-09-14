#!/bin/bash

for i in {0..49}
do
    opp_run -u Cmdenv -n . -f omnetpp.ini -r $i > logs/run_$i.log
done
