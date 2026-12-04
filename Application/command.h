#ifndef __COMMAND_H__
#define __COMMAND_H__

#include "stm32f10x.h"  // 设备头文件
#include <string.h>



#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))



// 定义单个命令分段结构体，增加发送次数信息
typedef struct {
    const uint8_t * part;   // 分段数据缓冲区
    uint8_t length;         // 分段数据长度
    uint8_t send_count;     // 该分段需要发送的次数，例如 X3 表示 3 次
} command_part_t;



// 定义统一的多段命令结构体，支持最多 3 段
typedef struct {
    command_part_t parts[3];
    uint8_t count;          // 实际命令分段数
} multi_command_t;



// 定义单段响应（ack）的结构体
typedef struct {
    const uint8_t* cmd;
    uint8_t len;
} single_ack_t;



// 全局命令集结构体
typedef struct
{
    single_ack_t cloud_ask;
    single_ack_t washer_response;
    multi_command_t washer_wash_0;
    multi_command_t washer_wash_1;
    multi_command_t washer_wash_2;
    multi_command_t washer_wash_3;
    multi_command_t washer_wash_4;
    multi_command_t washer_stop;
} command_t;



extern command_t command;




void Command_Init(void);
// 发送缓冲区数据函数（请根据实际需求实现，例如使用 UART 发送数据）
void send_buffer(const uint8_t *buffer, uint8_t len);
// 发送多段命令函数，按照每个分段的发送次数发送数据
void SendCommand(const multi_command_t *cmd);


#endif /* __COMMAND_H__ */

