/**
 * @file    bsp.h
 * @author  Deadline039
 * @brief   Bsp layer export interface.
 * @version 1.0
 * @date    2024-09-18
 */

#ifndef __BSP_H
#define __BSP_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <CSP_Config.h>

#include "./core/bsp_core.h"
#include "./core/core_delay.h"
#include "./key/key.h"
#include "./led/led.h"
#include "can_list/can_list.h"
#include "pid/pid.h"

#define USE_GM6020 1
#define USE_DAMIAO 0

#if USE_GM6020
#include "dji_bldc_motor/dji_bldc_motor.h"
extern dji_motor_handle_t GM6020;
extern pid_t GM6020_speed_pid;
extern pid_t GM6020_angle_pid;
extern uint16_t GM6020_target_angle;
extern int16_t  GM6020_target_speed;

#define speed_pid GM6020_speed_pid
#define angle_pid GM6020_angle_pid
#define target_speed GM6020_target_speed
#define target_angle GM6020_target_angle
#endif

#if USE_DAMIAO
#include "Damiao-Motor/damiao.h"
extern dm_handle_t DM_J4310_t;
#endif

void bsp_init(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __BSP_H */