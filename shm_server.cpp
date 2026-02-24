#include "shm_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int shmid;
    ShmMessage *shm_msg;
    
    // Get shared memory
    shmid = shmget(SHM_KEY, SHM_SIZE, 0666);
    if (shmid < 0) {
        perror("shmget");
        printf("Please start the client first\n");
        return 1;
    }
    
    // Attach shared memory
    shm_msg = (ShmMessage *)shmat(shmid, NULL, 0);
    if (shm_msg == (ShmMessage *)-1) {
        perror("shmat");
        return 1;
    }
    
    printf("Server started\n");
    
    // Test data 1: Normal case
    char test_data1[] = "0123456789ABCDEF";
    uint32_t data_len1 = sizeof(test_data1) - 1;
    
    // Send parse log type command
    shm_msg->command = CMD_PARSE_LOG_TYPE;
    shm_msg->data_len = data_len1;
    memcpy(shm_msg->data, test_data1, data_len1);
    
    printf("Sending parse log type command, data: %s\n", test_data1);
    
    // Wait for client to process
    while (shm_msg->command != 0) {
        usleep(1000); // 1ms
    }
    
    // Show result
    printf("Parse result: status=%d, type=0x%02X\n", shm_msg->status, shm_msg->result[0]);
    
    // Test data 2: Buffer length insufficient
    char test_data2[] = "01234567";
    uint32_t data_len2 = sizeof(test_data2) - 1;
    
    // Send parse log type command
    shm_msg->command = CMD_PARSE_LOG_TYPE;
    shm_msg->data_len = data_len2;
    memcpy(shm_msg->data, test_data2, data_len2);
    
    printf("\nSending parse log type command (insufficient length), data: %s\n", test_data2);
    
    // Wait for client to process
    while (shm_msg->command != 0) {
        usleep(1000); // 1ms
    }
    
    // Show result
    printf("Parse result: status=%d\n", shm_msg->status);
    
    // Detach shared memory
    shmdt(shm_msg);
    
    printf("Server ended\n");
    
    return 0;
}
