#ifndef PARSE_LOG_API_H
#define PARSE_LOG_API_H

#include <stdint.h>

/**
 * 解析日志类型
 * 
 * @param log_buf 要解析的数据buffer
 * @param buf_len log_buf长度
 * @param type 返回值，返回日志类型，即log_buf中第9个字节的值
 * 
 * @return 返回0表示成功，否则表示解析log_buf失败
 */
int parse_log_type(char* log_buf, uint32_t buf_len, uint8_t *type);

#endif // PARSE_LOG_API_H
