cmake_minimum_required(VERSION 3.0.2)
project(building_map)
set(CMAKE_CXX_STANDARD 17)

set (path_qwt /usr/local/qwt-6.2.0/lib)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD_REQUIRED ON)



# находим необходимые пакеты для сборки
# компоненты ROS
find_package(catkin REQUIRED COMPONENTS
  visualization_msgs
  sensor_msgs
  cv_bridge
  rospy
  roscpp
  std_msgs
  image_transport
  pcl_ros
  geometry_msgs)
find_package(
  Qt5 COMPONENTS Widgets Gui PrintSupport REQUIRED 
)

MESSAGE("Searching for QWT")
FIND_PATH(QWT_INCLUDE_DIR NAMES qwt.h PATHS
  /usr/include
  /usr/local/include
  "$ENV{LIB_DIR}/include" 
  "$ENV{INCLUDE}" 
  PATH_SUFFIXES qwt-qt5 qwt
  )

FIND_LIBRARY(QWT_LIBRARY NAMES qwt qwt6 qwt-qt5 qwt6-qt5 PATHS 
  /usr/lib
  /usr/local/lib
  "$ENV{LIB_DIR}/lib" 
  "$ENV{LIB}/lib" 
  )

IF (QWT_INCLUDE_DIR AND QWT_LIBRARY)
  SET(QWT_FOUND TRUE)
ENDIF (QWT_INCLUDE_DIR AND QWT_LIBRARY)

IF (QWT_FOUND)
  IF (NOT QWT_FIND_QUIETLY)
    MESSAGE(STATUS "Found QWT: ${QWT_LIBRARY}")
  ENDIF (NOT QWT_FIND_QUIETLY)
ELSE (QWT_FOUND)
  IF (QWT_FIND_REQUIRED)
    MESSAGE(FATAL_ERROR "Could not find QWT")
  ENDIF (QWT_FIND_REQUIRED)
ENDIF (QWT_FOUND)
MESSAGE(STATUS "Close search QWT")


include_directories(
  header
  Qt/header
  Qt/lib
  ${QWT_INCLUDE_DIR}
  ${catkin_INCLUDE_DIRS}
)

# добавляем библиотеки для сборки
# библиотека постройки карты
add_library(VFH_algorithm_lib STATIC src/VFH_algorithm.cpp)

# добавляем исполняемые файлы
# нода для запуска построение карты
add_executable(VFH_algorithm_node src/VFH_algorithm_node.cpp)
add_executable(grapics
  Qt/src/main.cpp
  Qt/src/mainwindow.cpp
  Qt/header/mainwindow.h
  Qt/header/worker.h
  Qt/window/mainwindow.ui
  Qt/lib/qcustomplot.cpp
  Qt/lib/qcustomplot.h
)
# libraris link for building a map system
target_link_libraries(VFH_algorithm_node  VFH_algorithm_lib ${catkin_LIBRARIES})
target_link_libraries(grapics Qt5::Widgets Qt5::PrintSupport  ${QWT_LIBRARY} ${catkin_LIBRARIES} )