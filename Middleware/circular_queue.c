#include "circular_queue.h"


void initQueue(CircularQueue_t *q) {
    q->front = 0;
    q->rear = 0;
    q->overwrite = true; // 默认不允许覆盖
}

void setOverwrite(CircularQueue_t *q, bool enable) {
    q->overwrite = enable;
}

bool isEmpty(CircularQueue_t *q) {
    return (q->front == q->rear);
}

// 满队列的判定条件：队尾向前走一步与队头重合
bool isFull(CircularQueue_t *q) {
    return ((q->rear + 1) % MAX_QUEUE_SIZE == q->front);
}

bool enqueue(CircularQueue_t *q, uint8_t value) {
    if (isFull(q)) {
        if (!q->overwrite) {
            return false; // 队列已满且不允许覆盖，则入队失败
        }
        // 允许覆盖情况下，将新元素写入，并同时移动 front 指针覆盖掉最旧的元素
        q->data[q->rear] = value;
        q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
        return true;
    }
    q->data[q->rear] = value;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    return true;
}

bool dequeue(CircularQueue_t *q, uint8_t *value) {
    if (isEmpty(q)) {
        return false;
    }
    *value = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return true;
}

//void displayQueue(CircularQueue_t *q) {
//    if (isEmpty(q)) {
//        //队列为空
//        return;
//    }
//    uint8_t i = q->front;
//    pruint8_tf("队列中的元素：");
//    while (i != q->rear) {
//        pruint8_tf("%d ", q->data[i]);
//        i = (i + 1) % MAX_QUEUE_SIZE;
//    }
//    pruint8_tf("\n");
//}
