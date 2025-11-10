# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\Game-III_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\Game-III_autogen.dir\\ParseCache.txt"
  "Game-III_autogen"
  )
endif()
