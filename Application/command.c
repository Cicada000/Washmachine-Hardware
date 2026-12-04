#include "command.h"



// 云端询问报文
static const uint8_t Cloud_Ask[] = {0xA2, 0x01, 0xA3};

// 洗衣机无工作正常报文
static const uint8_t Washer_Response[] = {0xA3, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0xA7};

// 0元洗衣报文（仅一段，发送一次）
static const uint8_t Washer_Wash_0[] = {
    0xA0, 0x01, 0x02, 0x05, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xAA, 0xFF
};

// 1元洗衣报文（仅一段，发送一次）
static const uint8_t Washer_Wash_1[] = {
    0xA0, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA6, 0xFF
};

// 2元洗衣报文：分为两段
// 第一段数据：名称末尾 X3，表示发送 3 次
static const uint8_t Washer_Wash_2_Part1_X3[] = {
    0xBA, 0x05, 0x17, 0x21, 0x2B, 0x00, 0x03, 0x05, 0x08, 0x00, 0x32,
};
// 第二段数据：名称末尾 X1，表示发送 1 次
static const uint8_t Washer_Wash_2_Part2_X1[] = {
    0xA0, 0x01, 0x02, 0x02, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA7, 0xFF
};

// 3元洗衣报文：分三段
// 第一段数据：名称末尾 X1（发送一次）
static const uint8_t Washer_Wash_3_Part1_X1[] = {
    0xB4, 0x01, 0x01, 0xB6,
};
// 第二段数据：名称末尾 X3（发送 3 次）
static const uint8_t Washer_Wash_3_Part2_X3[] = {
    0xBA, 0x05, 0x17, 0x21, 0x2B, 0x00, 0x05, 0x05, 0x08, 0x00, 0x34,
};
// 第三段数据：名称末尾 X1（发送一次）
static const uint8_t Washer_Wash_3_Part3_X1[] = {
    0xA0, 0x01, 0x02, 0x03, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA8, 0xFF
};

// 4元洗衣报文：分三段
// 第一段数据：名称末尾 X1（发送一次）
static const uint8_t Washer_Wash_4_Part1_X1[] = {
    0xB4, 0x01, 0x01, 0xB6,
};
// 第二段数据：名称末尾 X3（发送 3 次）
static const uint8_t Washer_Wash_4_Part2_X3[] = {
    0xBA, 0x05, 0x17, 0x21, 0x2B, 0x00, 0x05, 0x08, 0x07, 0x00, 0x36,
};
// 第三段数据：名称末尾 X1（发送一次）
// 注意：这里没有结尾的 0xFF，请确认是否符合协议要求
static const uint8_t Washer_Wash_4_Part3_X1[] = {
    0xA0, 0x01, 0x02, 0x04, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA9
};

// 停止命令：分两段
// 第一段数据：名称末尾 X3（发送 3 次）
static const uint8_t Washer_Stop_Part1_X3[] = {
    0xB4, 0x01, 0x01, 0xB6,
};
// 第二段数据：名称末尾 X3（发送 3 次）
static const uint8_t Washer_Stop_Part2_X3[] = {
    0xA0, 0x01, 0x02, 0x03, 0x03, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xAB
};

// 全局命令变量
command_t command;

void Command_Init(void)
{
    // 清空命令结构体
    memset(&command, 0, sizeof(command));

    // 单段命令赋值
    command.cloud_ask.cmd = Cloud_Ask;
    command.cloud_ask.len = ARRAY_SIZE(Cloud_Ask);

    command.washer_response.cmd = Washer_Response;
    command.washer_response.len = ARRAY_SIZE(Washer_Response);

    // 0元洗衣：单段（发送1次）
    command.washer_wash_0.parts[0].part = Washer_Wash_0;
    command.washer_wash_0.parts[0].length = ARRAY_SIZE(Washer_Wash_0);
    command.washer_wash_0.parts[0].send_count = 1;
    command.washer_wash_0.count = 1;

    // 1元洗衣：单段（发送1次）
    command.washer_wash_1.parts[0].part = Washer_Wash_1;
    command.washer_wash_1.parts[0].length = ARRAY_SIZE(Washer_Wash_1);
    command.washer_wash_1.parts[0].send_count = 1;
    command.washer_wash_1.count = 1;

    // 2元洗衣：两段
    // 第一段（X3：发送3次）
    command.washer_wash_2.parts[0].part = Washer_Wash_2_Part1_X3;
    command.washer_wash_2.parts[0].length = ARRAY_SIZE(Washer_Wash_2_Part1_X3);
    command.washer_wash_2.parts[0].send_count = 3;
    // 第二段（X1：发送1次）
    command.washer_wash_2.parts[1].part = Washer_Wash_2_Part2_X1;
    command.washer_wash_2.parts[1].length = ARRAY_SIZE(Washer_Wash_2_Part2_X1);
    command.washer_wash_2.parts[1].send_count = 1;
    command.washer_wash_2.count = 2;

    // 3元洗衣：三段
    // 第一段（X1：发送1次）
    command.washer_wash_3.parts[0].part = Washer_Wash_3_Part1_X1;
    command.washer_wash_3.parts[0].length = ARRAY_SIZE(Washer_Wash_3_Part1_X1);
    command.washer_wash_3.parts[0].send_count = 1;
    // 第二段（X3：发送3次）
    command.washer_wash_3.parts[1].part = Washer_Wash_3_Part2_X3;
    command.washer_wash_3.parts[1].length = ARRAY_SIZE(Washer_Wash_3_Part2_X3);
    command.washer_wash_3.parts[1].send_count = 3;
    // 第三段（X1：发送1次）
    command.washer_wash_3.parts[2].part = Washer_Wash_3_Part3_X1;
    command.washer_wash_3.parts[2].length = ARRAY_SIZE(Washer_Wash_3_Part3_X1);
    command.washer_wash_3.parts[2].send_count = 1;
    command.washer_wash_3.count = 3;

    // 4元洗衣：三段
    // 第一段（X1：发送1次）
    command.washer_wash_4.parts[0].part = Washer_Wash_4_Part1_X1;
    command.washer_wash_4.parts[0].length = ARRAY_SIZE(Washer_Wash_4_Part1_X1);
    command.washer_wash_4.parts[0].send_count = 1;
    // 第二段（X3：发送3次）
    command.washer_wash_4.parts[1].part = Washer_Wash_4_Part2_X3;
    command.washer_wash_4.parts[1].length = ARRAY_SIZE(Washer_Wash_4_Part2_X3);
    command.washer_wash_4.parts[1].send_count = 3;
    // 第三段（X1：发送1次）
    command.washer_wash_4.parts[2].part = Washer_Wash_4_Part3_X1;
    command.washer_wash_4.parts[2].length = ARRAY_SIZE(Washer_Wash_4_Part3_X1);
    command.washer_wash_4.parts[2].send_count = 1;
    command.washer_wash_4.count = 3;

    // 停止命令：两段
    // 第一段（X3：发送3次）
    command.washer_stop.parts[0].part = Washer_Stop_Part1_X3;
    command.washer_stop.parts[0].length = ARRAY_SIZE(Washer_Stop_Part1_X3);
    command.washer_stop.parts[0].send_count = 3;
    // 第二段（X3：发送3次）
    command.washer_stop.parts[1].part = Washer_Stop_Part2_X3;
    command.washer_stop.parts[1].length = ARRAY_SIZE(Washer_Stop_Part2_X3);
    command.washer_stop.parts[1].send_count = 3;
    command.washer_stop.count = 2;
}