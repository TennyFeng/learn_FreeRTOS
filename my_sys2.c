#include <stdio.h>
#include <stdlib.h>  
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

typedef struct {
    float dist;        
    bool person_detected;
} DetectResult_t;

static QueueHandle_t xDetectQueue = NULL;

static void vTask_DetectPeople(void *pvParameters)
{
    DetectResult_t result;
    
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        // 模拟检测结果
        result.person_detected = (rand() % 10 > 4);   // 50% 有人
        result.dist = result.person_detected ? (0.5f + (rand() % 450) / 100.0f) : 99.0f;

        // 打印当前时间和检测结果
        printf("[%.2fs] DetectPeople: %s，距离 %.1fm\n",
               (float)xTaskGetTickCount() * portTICK_PERIOD_MS / 1000.0f,
               result.person_detected ? "检测到人" : "无人",
               result.dist);
        fflush(stdout);   // 立即刷新输出，避免缓冲导致看不到

        // 把最新结果放进队列（覆盖旧数据，队列长度只有1）
        xQueueOverwrite(xDetectQueue, &result);

        // 每200ms执行一次任务
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(200));
    }
}

static void vTask_CapSpeed(void *pvParameters)
{
    DetectResult_t result;
    float v_max;

    for (;;)
    {
        // 从队列接收数据，最多等 200ms
        if (xQueueReceive(xDetectQueue, &result, pdMS_TO_TICKS(200)) == pdPASS)
        {
            if (result.person_detected)
            {
                // 根据距离计算速度上限
                if (result.dist > 5.0f)      v_max = 3.0f;
                else if (result.dist > 2.0f) v_max = 1.0f;
                else if (result.dist > 0.5f) v_max = 0.5f;
                else                         v_max = 0.0f;

                printf("[%.2fs] CapSpeed: speed_cap(%.1f) = %.1f m/s\n",
                       (float)xTaskGetTickCount() * portTICK_PERIOD_MS / 1000.0f,
                       result.dist, v_max);
            }
            else
            {
                printf("[%.2fs] CapSpeed: 无人，使用正常运行速度 5 m/s\n",
                       (float)xTaskGetTickCount() * portTICK_PERIOD_MS / 1000.0f);
            }
            fflush(stdout);
        }
    }
}

int main(void)
{
    xDetectQueue = xQueueCreate(1, sizeof(DetectResult_t));
    configASSERT(xDetectQueue != NULL);

    xTaskCreate(vTask_DetectPeople,   "Detect",  configMINIMAL_STACK_SIZE * 2, NULL, 3, NULL);
    xTaskCreate(vTask_CapSpeed,       "CapSpd",  configMINIMAL_STACK_SIZE * 2, NULL, 2, NULL);

    vTaskStartScheduler();

    return 0;
}