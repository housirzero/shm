cmake_minimum_required(VERSION 3.10)
project(shm_log_parse)

set(CMAKE_CXX_STANDARD 11)

# 编译客户端
add_executable(shm_client shm_client.cpp parse_log_api.cpp)

# 编译服务端
add_executable(shm_server shm_server.cpp)

# 链接必要的库
target_link_libraries(shm_client pthread)
target_link_libraries(shm_server pthread)
