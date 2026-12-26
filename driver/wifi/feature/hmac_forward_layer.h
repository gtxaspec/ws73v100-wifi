/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Header file for hmac_forward_layer.c.
 * Create: 2025-1-17
 */

#ifndef HMAC_FORWARD_LAYER_H
#define HMAC_FORWARD_LAYER_H

/*****************************************************************************
  1头文件包含
*****************************************************************************/
#include "oal_types.h"
#include "oal_skbuff.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/*****************************************************************************
  2宏定义
*****************************************************************************/
#define PORT_STATE_ENABLED 1
#define PORT_STATE_DISABLED 0

/*****************************************************************************
  3结构体
*****************************************************************************/
typedef struct {
    osal_s32 port_num; // 硬转发端口号
    osal_u8 state;    // 硬转发端口状态
    osal_u8 rsv[3];
} hmac_forward_info;

/*****************************************************************************
  3 函数实现
*****************************************************************************/
static osal_u32 hmac_forward_layer_init_weakref(osal_void)
    __attribute__ ((weakref("hmac_forward_layer_init"), used));
static osal_void hmac_forward_layer_deinit_weakref(osal_void)
    __attribute__ ((weakref("hmac_forward_layer_deinit"), used));
osal_u32 hmac_forward_layer_init(osal_void);
osal_void hmac_forward_layer_deinit(osal_void);
osal_s32 hmac_hard_forward_layer_recv(oal_netbuf_stru *netbuf);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif  /* end of __HMAC_FORWARD_LAYER_H__ */
