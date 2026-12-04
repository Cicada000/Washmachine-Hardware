#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include "stm32f10x.h"                  // Device header
#include <stdbool.h>
#include <stdio.h>

#define MAX_QUEUE_SIZE 256

typedef struct {
    uint8_t data[MAX_QUEUE_SIZE];
    uint32_t front;      // 队头索引，指向队列中最旧的元素
    uint32_t rear;       // 队尾索引，指向下一个将要插入的位置
    bool overwrite; // 标志位，是否允许覆盖最旧的元素。当为 true 时，入队时若队列已满则覆盖最旧的元素
} CircularQueue_t;

// 初始化队列，默认不允许覆盖
void initQueue(CircularQueue_t *q);

// 设置覆盖标志位：如果 enable 为 true，则允许覆盖最旧的元素；否则，不允许覆盖
void setOverwrite(CircularQueue_t *q, bool enable);

// 判断队列是否为空
bool isEmpty(CircularQueue_t *q);

// 判断队列是否已满
bool isFull(CircularQueue_t *q);

// 入队操作，成功返回 true，否则返回 false
bool enqueue(CircularQueue_t *q, uint8_t value);

// 出队操作，成功返回 true 并将队头元素赋值给 value，否则返回 false
bool dequeue(CircularQueue_t *q, uint8_t *value);

//// 显示队列中的所有元素
//void displayQueue(CircularQueue_t *q);

#endif

