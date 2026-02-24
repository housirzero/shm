#include "shm_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int shmid;
    ShmMessage *shm_msg;
    
    // 获取共享内存
    shmid = shmget(SHM_KEY, SHM_SIZE, 0666);
    if (shmid < 0) {
        perror("shmget");
        printf("请先启动客户端\n");
        return 1;
    }
    
    // 附加共享内存
    shm_msg = (ShmMessage *)shmat(shmid, NULL, 0);
    if (shm_msg == (ShmMessage *)-1) {
        perror("shmat");
        return 1;
    }
    
    printf("服务端启动\n");
    
    // 测试数据1：正常情况
    char test_data1[] = "0123456789ABCDEF";
    uint32_t data_len1 = sizeof(test_data1) - 1;
    
    // 发送解析日志类型命令
    shm_msg->command = CMD_PARSE_LOG_TYPE;
    shm_msg->data_len = data_len1;
    memcpy(shm_msg->data, test_data1, data_len1);
    
    printf("发送解析日志类型命令，数据: %s\n", test_data1);
    
    // 等待客户端处理
    while (shm_msg->command != 0) {
        usleep(1000); // 1ms
    }
    
    // 显示结果
    printf("解析结果: status=%d, type=0x%02X\n", shm_msg->status, shm_msg->result[0]);
    
    // 测试数据2：缓冲区长度不足
    char test_data2[] = "01234567";
    uint32_t data_len2 = sizeof(test_data2) - 1;
    
    // 发送解析日志类型命令
    shm_msg->command = CMD_PARSE_LOG_TYPE;
    shm_msg->data_len = data_len2;
    memcpy(shm_msg->data, test_data2, data_len2);
    
    printf("\n发送解析日志类型命令（长度不足），数据: %s\n", test_data2);
    
    // 等待客户端处理
    while (shm_msg->command != 0) {
        usleep(1000); // 1ms
    }
    
    // 显示结果
    printf("解析结果: status=%d\n", shm_msg->status);
    
    // 分离共享内存
    shmdt(shm_msg);
    
    printf("服务端结束\n");
    
    return 0;
}
