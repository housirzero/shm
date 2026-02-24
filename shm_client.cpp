#include "shm_common.h"
#include "parse_log_api.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int shmid;
    ShmMessage *shm_msg;
    
    // 创建共享内存
    shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        return 1;
    }
    
    // 附加共享内存
    shm_msg = (ShmMessage *)shmat(shmid, NULL, 0);
    if (shm_msg == (ShmMessage *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    
    printf("客户端启动，等待服务端命令...\n");
    
    // 循环处理命令
    while (1) {
        // 检查是否有命令
        if (shm_msg->command != 0) {
            switch (shm_msg->command) {
                case CMD_PARSE_LOG_TYPE: {
                    uint8_t type;
                    int ret;
                    
                    printf("收到解析日志类型命令\n");
                    
                    // 调用API解析日志类型
                    ret = parse_log_type(shm_msg->data, shm_msg->data_len, &type);
                    
                    // 设置返回值
                    shm_msg->status = ret;
                    shm_msg->result[0] = type;
                    
                    printf("解析结果: status=%d, type=0x%02X\n", ret, type);
                    break;
                }
                default:
                    printf("未知命令: %d\n", shm_msg->command);
                    shm_msg->status = -1;
                    break;
            }
            
            // 重置命令
            shm_msg->command = 0;
        }
        
        // 短暂休眠，避免CPU占用过高
        usleep(10000); // 10ms
    }
    
    // 分离共享内存
    shmdt(shm_msg);
    
    return 0;
}
