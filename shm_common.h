#ifndef SHM_COMMON_H
#define SHM_COMMON_H

#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdint.h>

// 共享内存键值
#define SHM_KEY 0x12345678

// 共享内存大小
#define SHM_SIZE 4096

// 命令类型
typedef enum {
    CMD_PARSE_LOG_TYPE = 0,
    CMD_MAX
} ShmCommandType;

// 共享内存结构
typedef struct {
    // 命令类型
    uint32_t command;
    
    // 状态码
    int32_t status;
    
    // 数据长度
    uint32_t data_len;
    
    // 数据缓冲区
    char data[SHM_SIZE - sizeof(uint32_t) * 3];
    
    // 返回值缓冲区
    uint8_t result[16];
} ShmMessage;

#endif // SHM_COMMON_H
