# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\ble_model_HC05_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ble_model_HC05_autogen.dir\\ParseCache.txt"
  "ble_model_HC05_autogen"
  )
endif()
