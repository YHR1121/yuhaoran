#ifndef __DHT11_TASK_H
#define __DHT11_TASK_H

/* DHT11 任务：每 2 秒采样一次温湿度，结果存入 g_dhtData 并串口打印 */
void DHT11_Task(void *argument);

#endif /* __DHT11_TASK_H */
