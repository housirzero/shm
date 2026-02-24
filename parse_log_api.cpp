#include "parse_log_api.h"

int parse_log_type(char* log_buf, uint32_t buf_len, uint8_t *type) {
    // 检查参数是否有效
    if (log_buf == NULL || type == NULL) {
        return -1;
    }
    
    // 检查缓冲区长度是否足够（至少需要9个字节）
    if (buf_len < 9) {
        return -2;
    }
    
    // 返回第9个字节的值（索引8）
    *type = (uint8_t)log_buf[8];
    
    return 0;
}
