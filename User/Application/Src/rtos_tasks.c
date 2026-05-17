/**
 * @file    rtos_tasks.c
 * @author  Deadline039
 * @brief   RTOS tasks.
 * @version 1.0
 * @date    2024-01-31
 */

#include "includes.h"

static TaskHandle_t start_task_handle;
void start_task(void *pvParameters);

static TaskHandle_t LED_handle;
void LED(void *pvParameters);

static TaskHandle_t UART_handle;
void UART(void *pvParameters);

static TaskHandle_t KEY_handle;
void KEY(void *pvParameters);

#if USE_GM6020
static TaskHandle_t GM6020_handle;
void GM6020_Task(void *pvParameters);
#endif

/*****************************************************************************/

/**
 * @brief FreeRTOS start up.
 *
 */
void freertos_start(void) {
    xTaskCreate(start_task, "start_task", 128, NULL, 2, &start_task_handle);
    vTaskStartScheduler();
}

/**
 * @brief Start up task.
 *
 * @param pvParameters Start parameters.
 */
void start_task(void *pvParameters) {
    UNUSED(pvParameters);
    taskENTER_CRITICAL();

    xTaskCreate(LED, "LED", 128, NULL, 2, &LED_handle);
    xTaskCreate(UART, "UART", 128, NULL, 2, &UART_handle);
    xTaskCreate(KEY, "KEY", 128, NULL, 2, &KEY_handle);

#if USE_GM6020
    xTaskCreate(GM6020_Task, "GM6020", 256, NULL, 2, &GM6020_handle);
#endif

    vTaskDelete(start_task_handle);
    taskEXIT_CRITICAL();
}

/**
 * @brief LED: Blink.
 *
 * @param pvParameters Start parameters.
 */
void LED(void *pvParameters) {
    UNUSED(pvParameters);

    LED0_OFF();
    LED1_ON();

    while (1) {
        LED0_TOGGLE();
        LED1_TOGGLE();
        vTaskDelay(1000);
    }
}

_Bool mode = 0;
/**
 * @brief UART: 串口调试任务  被改为接收遥控器信号并发送
 *
 * @param pvParameters Start parameters.
 */
void UART(void *pvParameters) {
    UNUSED(pvParameters);

    dm_motor_enable(&DM_J4310_t);
    while (1) {
        char cmd[40];
        float value = 0;
#if USE_DAMIAO
    if (uart_scanf(&usart1_handle, "%s", cmd)) {
        char *p_beginning = strchr(cmd, '[');
        char is_long_enough[40] = "0";
        strcpy(is_long_enough, p_beginning);
        if (strlen(is_long_enough) > 4) {
            char *p_LX = strchr(cmd, ',');
            p_LX -= 2;
            int8_t LX_val = (*p_LX - '0') * 10 + (*(p_LX + 1) - '0');
            float target_rpm = (float) LX_val * MAX_RPM / 100;
            //dm_speed_ctrl(&DM_J4310_t, target_rpm);
            dm_mit_ctrl(&DM_J4310_t, 0, target_rpm, 0, 0, 0);
        }
    }        
#endif

        /*if (uart_scanf(&usart1_handle, "%s %f", cmd, &value)) {

            //---------------------speed--------------------
            if (!strcmp(cmd, "speed")) {
                target_speed = (uint16_t)value;
                printf("speed -> " GREEN "%d\r\n" RESET, target_speed);

                //---------------------angle--------------------
            } else if (!strcmp(cmd, "angle")) {
                if ((uint16_t)value > 360 || (int16_t)value < 0) {
                    printf(RED "Error: " RESET "bad parameters\r\n");
                }
                target_angle = ((uint16_t)value)*8191/360;
                // target_angle = value;
                printf("angle -> " GREEN "%d\r\n" RESET, target_angle);

                //---------------------- P ---------------------
            } else if (!strcmp(cmd, "P")) {
                if (mode == 0) {
                    speed_pid.kp = value;
                    printf("speed: ");
                    printf(RED BOLD "\r\n P" RESET "->%f", value);
                } else {
                    angle_pid.kp = value;
                    printf("angle: ");
                    printf(BLUE BOLD "\r\n P" RESET "->%f", value);
                }

                //---------------------- I ---------------------
            } else if (!strcmp(cmd, "I")) {
                if (mode == 0) {
                    speed_pid.ki = value;
                    printf("speed: ");
                    printf(RED BOLD "\r\n I" RESET "->%f", value);
                } else {
                    angle_pid.ki = value;
                    printf("angle: ");
                    printf(BLUE BOLD "\r\n I" RESET "->%f", value);
                }

                //---------------------- D ---------------------
            } else if (!strcmp(cmd, "D")) {
                if (mode == 0) {
                    speed_pid.kd = value;
                    printf("speed: ");
                    printf(RED BOLD "\r\n D" RESET "->%f", value);
                } else {
                    angle_pid.kd = value;
                    printf("angle: ");
                    printf(BLUE BOLD "\r\n D" RESET "->%f", value);
                }
            } else {
                printf(RED "error input" RESET);
            }
        }*/
        vTaskDelay(1);
    }
}

/**
 * @brief KEY: Scan the key and print which key pressed.
 *
 * @param pvParameters Start parameters.
 */
void KEY(void *pvParameters) {
    UNUSED(pvParameters);

    key_press_t key = KEY_NO_PRESS;

    while (1) {
        key = key_scan(0);
        switch (key) {
            case WKUP_PRESS: {
                printf("Wake Up Pressed. \n");
            } break;

            case KEY0_PRESS: {
                if (mode == 0) {
                    printf("mode --> " RED "angle\r\n" RESET);
                    mode = 1;
                } else if (mode == 1) {
                    printf("mode --> " GREEN "speed\r\n" RESET);
                    mode = 0;
                }
            } break;

            case KEY1_PRESS: {
                printf("KEY1 Pressed. \n");
            } break;

            case KEY2_PRESS: {
                printf("KEY2 Pressed. \n");
            } break;

            default: {
            } break;
        }

        vTaskDelay(10);
    }
}

#if USE_GM6020 //--------------------------------------------GM6020------------------------------------------------
/**
 * @brief GM6020电机驱动
 * 
 * @param pvParameters 
 */
void GM6020_Task(void *pvParameters) {
    UNUSED(pvParameters);
    //pid_reset(&GM6020_speed_pid, 0, 0, 0);
    pid_reset(&GM6020_angle_pid, 0, 0, 0);
    while (1) {
        static uint8_t speed_pid_reset = 0;
        if (mode == 0) {
            if (target_speed > 300) {
                target_speed = 300;
            }
            if (target_speed < -300) {
                target_speed = -300;
            } //限速

            int16_t res =
                lroundf(pid_calc(&speed_pid, target_speed, GM6020.speed_rpm));
            dji_gm6020_voltage_control(can1_selected, DJI_GM6020_VOLTAGE_GROUP1,
                                       res, 0, 0, 0);
        }
        if (mode == 1) {
            if (speed_pid_reset == 1) {
                speed_pid_reset = 0;
                speed_pid.err[0] = 0;
                speed_pid.err[1] = 0;
                speed_pid.err[2] = 0;
                //复用速度环pid,复位中间参数

                angle_pid.err[0] = 0;
                angle_pid.err[1] = 0;
                angle_pid.err[2] = 0;
                angle_pid.iout = 0;

                target_angle = GM6020.angle; // 设置为当前位置，避免突变
            }
            float speed_res =
                pid_calc(&angle_pid, target_angle, GM6020.total_angle);
            float angle_res = pid_calc(&speed_pid, speed_res, GM6020.total_angle);
            dji_gm6020_voltage_control(can1_selected, DJI_GM6020_VOLTAGE_GROUP1,
                                       (uint16_t)angle_res, 0, 0, 0);
        }
        vTaskDelay(1);
    }
}
/// @details long lroundf(float /*x*/)
///          浮点数转整形函数，防止编译器：
///          warning: cast from function call of type 'float' to non-matching type 'int16_t' (aka 'short') [-Wbad-function-cast]
#endif //----------------------------------------------------------------------------------------------------------

#ifdef configASSERT
/**
 * @brief FreeRTOS assert failed function. 
 * 
 * @param pcFile File name
 * @param ulLine File line
 */
void vAssertCalled(const char *pcFile, unsigned int ulLine) {
    fprintf(stderr, "FreeRTOS assert failed. File: %s, line: %u. \n", pcFile,
            ulLine);
}
#endif /* configASSERT */

#if configCHECK_FOR_STACK_OVERFLOW
/**
 * @brief The application stack overflow hook is called when a stack overflow is detected for a task.
 *
 * @param xTask the task that just exceeded its stack boundaries.
 * @param pcTaskName A character string containing the name of the offending task.
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    UNUSED(xTask);
    fprintf(stderr, "Stack overflow! Taskname: %s. \n", pcTaskName);
}
#endif /* configCHECK_FOR_STACK_OVERFLOW */

#if configUSE_MALLOC_FAILED_HOOK
/**
 * @brief This hook function is called when allocation failed.
 * 
 */
void vApplicationMallocFailedHook(void) {
    fprintf(stderr, "FreeRTOS malloc failed! \n");
}
#endif /* configUSE_MALLOC_FAILED_HOOK */