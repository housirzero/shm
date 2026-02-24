#!/bin/bash

# Create build directory
mkdir -p build
cd build

# Build project
cmake ..
make

# Return to parent directory
cd ..

echo "Build completed. Generated executable files:"
echo "- build/shm_client - Client"
echo "- build/shm_server - Server"
echo ""
echo "Usage:"
echo "1. First start the client: ./build/shm_client"
echo "2. Then start the server: ./build/shm_server"
