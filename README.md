# 共享内存通信框架

## 项目结构

- `shm_common.h`: 共享内存通信的公共头文件
- `shm_server.cpp`: 服务端实现
- `shm_client.cpp`: 客户端实现
- `parse_log_api.h`: 日志解析API头文件
- `parse_log_api.cpp`: 日志解析API实现
- `main_server.cpp`: 服务端主程序
- `main_client.cpp`: 客户端主程序
- `CMakeLists.txt`: CMake构建文件

## 功能描述

- 服务端通过共享内存调用客户端的API
- 实现 `parse_log_type` API 函数
- 支持基本的共享内存通信机制
