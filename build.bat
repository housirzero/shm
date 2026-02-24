@echo off

:: 创建构建目录
mkdir build 2>nul
cd build

:: 编译项目
cmake ..
cmake --build .

:: 返回到上级目录
cd ..

echo 编译完成，生成了以下可执行文件：
echo - build\Debug\shm_client.exe - 客户端
echo - build\Debug\shm_server.exe - 服务端
echo.
echo 使用方法：
echo 1. 先启动客户端：build\Debug\shm_client.exe
echo 2. 然后启动服务端：build\Debug\shm_server.exe
