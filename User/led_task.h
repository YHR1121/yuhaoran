#ifndef __LED_TASK_H
#define __LED_TASK_H

/* 七色灯任务：红→绿→蓝→红绿→红蓝→绿蓝→全亮，每步 500ms 循环 */
void LED_Task(void *argument);

#endif /* __LED_TASK_H */
