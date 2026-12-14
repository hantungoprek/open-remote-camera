# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles/open-remote-camera_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/open-remote-camera_autogen.dir/ParseCache.txt"
  "CMakeFiles/orc_core_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/orc_core_autogen.dir/ParseCache.txt"
  "CMakeFiles/orc_phase2_tests_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/orc_phase2_tests_autogen.dir/ParseCache.txt"
  "CMakeFiles/orc_phase3_tests_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/orc_phase3_tests_autogen.dir/ParseCache.txt"
  "CMakeFiles/orc_phase4_tests_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/orc_phase4_tests_autogen.dir/ParseCache.txt"
  "CMakeFiles/orc_unit_tests_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/orc_unit_tests_autogen.dir/ParseCache.txt"
  "open-remote-camera_autogen"
  "orc_core_autogen"
  "orc_phase2_tests_autogen"
  "orc_phase3_tests_autogen"
  "orc_phase4_tests_autogen"
  "orc_unit_tests_autogen"
  )
endif()
