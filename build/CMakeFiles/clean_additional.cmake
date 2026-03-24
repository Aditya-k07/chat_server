# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles\\chat_client_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\chat_client_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\chat_server_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\chat_server_autogen.dir\\ParseCache.txt"
  "chat_client_autogen"
  "chat_server_autogen"
  )
endif()
