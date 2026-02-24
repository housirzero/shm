#include "shm_common.h"
#include "parse_log_api.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int shmid;
    ShmMessage *shm_msg;
    
    // Create shared memory
    shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        return 1;
    }
    
    // Attach shared memory
    shm_msg = (ShmMessage *)shmat(shmid, NULL, 0);
    if (shm_msg == (ShmMessage *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    
    printf("Client started, waiting for server commands...\n");
    
    // Loop to process commands
    while (1) {
        // Check if there is a command
        if (shm_msg->command != 0) {
            switch (shm_msg->command) {
                case CMD_PARSE_LOG_TYPE: {
                    uint8_t type;
                    int ret;
                    
                    printf("Received parse log type command\n");
                    
                    // Call API to parse log type
                    ret = parse_log_type(shm_msg->data, shm_msg->data_len, &type);
                    
                    // Set return value
                    shm_msg->status = ret;
                    shm_msg->result[0] = type;
                    
                    printf("Parse result: status=%d, type=0x%02X\n", ret, type);
                    break;
                }
                default:
                    printf("Unknown command: %d\n", shm_msg->command);
                    shm_msg->status = -1;
                    break;
            }
            
            // Reset command
            shm_msg->command = 0;
        }
        
        // Short sleep to avoid high CPU usage
        usleep(10000); // 10ms
    }
    
    // Detach shared memory
    shmdt(shm_msg);
    
    return 0;
}
