/*
 * Copyright (c) CompanyNameMagicTag 2022-2023. All rights reserved.
 * Description: host sdio driver os adapt.
 * Author: Huanghe
 * Create: 2022-12-20
 */

#ifndef __OAL_SDIO_LINUX_ADAPT_H__
#define __OAL_SDIO_LINUX_ADAPT_H__

#ifdef CONFIG_HCC_SUPPORT_SDIO
#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/err.h>
#include <linux/workqueue.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/mmc/card.h>
#include <linux/mmc/sdio_func.h>
#include <linux/mmc/sdio_ids.h>
#include <linux/mmc/sdio_func.h>
#include <linux/mmc/host.h>
#include <linux/pm_runtime.h>
#include <linux/mmc/sdio.h>
#include <linux/etherdevice.h>
#include <linux/scatterlist.h>
#if defined(LINUX_VERSION_CODE) && (LINUX_VERSION_CODE < KERNEL_VERSION(4,2,0))
#include <asm-generic/scatterlist.h>
#endif
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

static inline td_void sdio_set_en_timeout(struct sdio_func *func, td_u32 timeout)
{
    func->enable_timeout = timeout;
}

static inline td_u32 sdio_func_num(struct sdio_func *func)
{
    return func->num;
}

static inline td_u32 sdio_func_host_max_blk_size(struct sdio_func *func)
{
    return func->card->host->max_blk_size;
}

static inline td_u32 sdio_func_host_max_blk_num(struct sdio_func *func)
{
    return func->card->host->max_blk_count;
}

static inline td_u32 sdio_func_host_max_req_size(struct sdio_func *func)
{
    return func->card->host->max_req_size;
}

/**
 *  oal_sdio_adapt_writesb - write to a FIFO of a SDIO function
 */
static inline td_s32 oal_sdio_adapt_writesb(struct sdio_func *func, td_u32 addr, td_void *src, td_u32 count)
{
    return sdio_writesb(func, addr, src, count);
}

/**
 *  oal_sdio_adapt_readsb - read from a FIFO on a SDIO function
 */
static inline td_s32 oal_sdio_adapt_readsb(struct sdio_func *func, td_void *dst, td_u32 addr, td_s32 count)
{
    return sdio_readsb(func, dst, addr, count);
}

/**
 *  oal_sdio_readb - read a single byte from a SDIO function
 */
static inline td_u8 oal_sdio_readb(struct sdio_func *func, td_u32 addr, td_s32 *err_ret)
{
    return sdio_readb(func, addr, err_ret);
}

/**
 *  oal_sdio_writeb - write a single byte to a SDIO function
 */
static inline void oal_sdio_writeb(struct sdio_func *func, td_u8 b, td_u32 addr, td_s32 *err_ret)
{
    sdio_writeb(func, b, addr, err_ret);
}

/**
 *  oal_sdio_writel - write a 32 bit integer to a SDIO function
 */
static inline td_void oal_sdio_writel(struct sdio_func *func, td_u32 b, td_u32 addr, td_s32 *err_ret)
{
    sdio_writel(func, b, addr, err_ret);
}

/**
 *  oal_sdio_adapt_memcpy_fromio - read a chunk of memory from a SDIO function
 */
static inline td_s32 oal_sdio_adapt_memcpy_fromio(struct sdio_func *func, td_void *dst,
    td_u32 addr, td_s32 count)
{
    return sdio_memcpy_fromio(func, dst, addr, count);
}

static inline td_u8 oal_sdio_func0_read_byte(struct sdio_func *func, td_u32 addr, td_s32 *err_ret)
{
    return sdio_f0_readb(func, addr, err_ret);
}

static inline td_void oal_sdio_func0_write_byte(struct sdio_func *func, td_u8 byte, td_u32 addr, td_s32 *err_ret)
{
    return sdio_f0_writeb(func, byte, addr, err_ret);
}
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
#endif
