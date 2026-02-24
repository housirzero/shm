#!/bin/bash

# 创建构建目录
mkdir -p build
cd build

# 编译项目
cmake ..
make

# 返回到上级目录
cd ..

echo "编译完成，生成了以下可执行文件："
echo "- build/shm_client - 客户端"
echo "- build/shm_server - 服务端"
echo ""
echo "使用方法："
echo "1. 先启动客户端：./build/shm_client"
echo "2. 然后启动服务端：./build/shm_server"
