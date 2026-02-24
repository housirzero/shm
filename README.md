# Shared Memory Communication Framework

## Project Structure

- `shm_common.h`: Shared memory communication common header file
- `shm_server.cpp`: Server implementation
- `shm_client.cpp`: Client implementation
- `parse_log_api.h`: Log parsing API header file
- `parse_log_api.cpp`: Log parsing API implementation
- `CMakeLists.txt`: CMake build file

## Features

- Server calls client API through shared memory
- Implements `parse_log_type` API function
- Supports basic shared memory communication mechanism
