#!/bin/bash

# Setup environment
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
echo $ROS_MASTER_URI
MODEL="uav_vision"


roslaunch $SCRIPT_DIR/../launch/uav_simulator.launch world:=$SCRIPT_DIR/../sim/worlds/mapping_test.world 