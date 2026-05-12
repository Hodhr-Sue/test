/**
 * @file    includes.h
 * @author  Deadline039
 * @brief   Include files
 * @version 1.0
 * @date    2024-04-03
 */

#ifndef __INCLUDES_H
#define __INCLUDES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <bsp.h>

#include "FreeRTOS.h"
#include "task.h"
#include "Damiao-Motor/damiao.h"

#include "color.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

void freertos_start(void);

extern dm_handle_t DM_J4310_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __INCLUDES_H */
