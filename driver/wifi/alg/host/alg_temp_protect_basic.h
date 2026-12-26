/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2022. All rights reserved.
 * Description: algorithm temperature protection
 */
#ifndef __ALG_TEMP_PROTECT_BASIC_H__
#define __ALG_TEMP_PROTECT_BASIC_H__

#ifndef _PRE_WLAN_FEATURE_TEMP_PROTECT
/******************************************************************************
  1 其他头文件包含
******************************************************************************/
#include "frw_ext_if.h"
#include "hmac_alg_if.h"
#include "alg_transplant.h"
#include "msg_alg_rom.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define ALG_TEMP_PROTECT_PA_OFF_TH (125)         /* 关PA的触发门限  125 */
#define ALG_TEMP_PROTECT_TIMER_CYCLE (1000)       /* 过温状态下查询温度定时器的间隔时间 MS */
#define ALG_TEMP_PROTECT_TIMER_CYCLE_IDLE (10000) /* IDLE状态下定时器间隔周期10s */
#define ALG_TEMP_PROTECT_TIMES_TH_SAFE (10)       /* SAFE状态下状态机需要等待的循环次数 */
#define ALG_TEMP_PROTECT_TIMES_TH_PA_OFF (1)      /* PA-OFF状态下状态机需要等待的循环次数 */
#define ALG_TEMP_PROTECT_CUSTOM_TH_ADJUST (20)    /* 特殊芯片模式下的温度门限调整量 */

/******************************************************************************
  5 函数声明
******************************************************************************/
osal_void alg_temp_protect_init(osal_void);
osal_void alg_temp_protect_exit(osal_void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif /* #ifdef _PRE_WLAN_FEATURE_TEMP_PROTECT */
#endif /* end of alg_temp_protection_basic.h */
