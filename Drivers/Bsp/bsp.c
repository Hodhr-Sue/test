/**
 * @file    bsp.c
 * @author  Deadline039
 * @brief   Bsp layer initialize.
 * @version 1.0
 * @date    2024-09-18
 */

#include <stdio.h>

#include <bsp.h>

#if USE_GM6020
dji_motor_handle_t GM6020;
pid_t GM6020_speed_pid;
pid_t GM6020_angle_pid;
uint16_t GM6020_target_angle;
int16_t GM6020_target_speed;
#endif

#if USE_DAMIAO
dm_handle_t DM_J4310_t;
#endif

/**
 * @brief Bsp layer initiallize.
 *
 */
void bsp_init(void) {
    HAL_Init();
    system_clock_config();
    delay_init(180);
    usart1_init(115200);
    usart3_init(115200);
    led_init();
    key_init();

#if USE_DAMIAO
    int state = 0;
    state = can_list_add_can(can1_selected, 4, 0);
    state = can1_init(1000, 350);
    state = dm_motor_init(&DM_J4310_t, 0x01, 0x01, DM_MODE_SPEED, DM_J4310,
                          360.0f, 100.0f, 100.0f, can1_selected);
    dm_motor_enable(&DM_J4310_t);
#endif

#if USE_GM6020

    uint16_t GM6020_target_angle;
    int16_t GM6020_target_speed;

    int state = 0;
    state = can_list_add_can(can1_selected, 4, 0);
    printf("\r\ncan_list_add_can: %d\r\n", state);
    state = can1_init(1000, 350);
    printf("can1_init: %d\r\n", state);
    state = dji_motor_init(&GM6020, DJI_GM6020, CAN_GM6020_ID1, can1_selected);
    printf("dji_motor_init: %d\r\n", state);

    pid_init(&GM6020_speed_pid, 25000, 20000, 0, 20000, DELTA_PID, 5.0, 0.1,
             0.4);
    pid_init(&GM6020_angle_pid, 1000, 400, 1, 1000, POSITION_PID, 3.0, 0.0,
             0.1);
#endif

#if USE_DAMIAO

#endif
}

#ifdef USE_FULL_ASSERT

#include <stdio.h>

/**
 * @brief HAL assert failed.
 *
 * @param file File name.
 * @param line Line.
 */
void assert_failed(uint8_t *file, uint32_t line) {
    fprintf(stderr, "HAL assert failed. In file: %s, line: %u. \n", file, line);
}

#endif /* USE_FULL_ASSERT */