#!/bin/bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Set default GPU usage
USE_GPU=0

# Help message
usage() {
  echo "Usage: $0 [-u <use_gpu>]"
  echo "Options:"
  echo "  -u <use_gpu>  Set GPU usage (0 - disable, 1 - enable, default: 0)"
  echo "  -h             Display this help message"
  exit 1
}

# Process command-line arguments
while getopts "u:h" opt; do
  case $opt in
    u)
      USE_GPU=$OPTARG
      ;;
    h)
      usage
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      usage
      ;;
  esac
done


# Set runtime and GPU flags based on the USE_GPU variable
if [[ $USE_GPU -eq 0 ]]; then
  RUNTIME_FLAG=""
else
  RUNTIME_FLAG="--runtime=nvidia --gpus all"
fi
#sudo apt-get install -y libpulse-dev
#
#
#

# Container run --network=host u-p 14550:14550/udp ./QGroundControl.AppImage --appimage-extract-and-run
#docker exec -it $CONTAINER_ID /bin/bash 
CONTAINER_ID=$(docker run -it --rm -d --privileged --user=$(id -u $USER):$(id -g $USER) --network=host --name px4_simulation  --user=$(id -u $USER):$(id -g $USER) --env="DISPLAY" --env="LIBGL_ALWAYS_SOFTWARE=0" --volume="/tmp/.X11-unix:/tmp/.X11-unix:rw" --volume="$SCRIPT_DIR/..":/app --volume="/home/nikita/":/userhome $RUNTIME_FLAG px4_sim )
# Run gazebo

docker exec -it $CONTAINER_ID /bin/bash -c "source /opt/ros/noetic/setup.bash && \
                                            sudo apt-get install -y libpulse-dev &&\
                                            source /PX4-Autopilot/Tools/setup_gazebo.bash \
                                            /PX4-Autopilot /PX4-Autopilot/build/px4_sitl_default && \
                                            export ROS_PACKAGE_PATH=/opt/ros/noetic/share:/PX4-Autopilot:/PX4-Autopilot/Tools/sitl_gazebo && \
                                            export GAZEBO_MODEL_PATH=/app/sim/models:/PX4-Autopilot/Tools/sitl_gazebo/models 
                                            /app/scripts/start_sim.sh"

echo "STOP DOCKER CONTAINER!"
docker stop $CONTAINER_ID

