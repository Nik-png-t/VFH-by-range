# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/VFH_algorithm_lib_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/VFH_algorithm_lib_autogen.dir/ParseCache.txt"
  "CMakeFiles/VFH_algorithm_node_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/VFH_algorithm_node_autogen.dir/ParseCache.txt"
  "CMakeFiles/grapics_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/grapics_autogen.dir/ParseCache.txt"
  "VFH_algorithm_lib_autogen"
  "VFH_algorithm_node_autogen"
  "grapics_autogen"
  )
endif()
