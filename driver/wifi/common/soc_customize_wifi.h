/*
 * Copyright (c) CompanyNameMagicTag 2021-2021. All rights reserved.
 * Description: Header file for soc_customize_wifi.c.
 * Create: 2021-12-15
 */

#ifndef __SOC_CUSTOMIZE_WIFI_H__
#define __SOC_CUSTOMIZE_WIFI_H__

#if defined(_PRE_PRODUCT_ID_HOST)
#include "soc_customize_wifi_mpxx.h"
#endif

/* hcc每次发包少发送报文的数量, 可减少某些场景下的丢包概率，默认值为2 (0~5) */
#define WIFI_CUSTOMIZE_HCC_REDUCE_PKT_NUM 2

/* device cache_drop丢包阈值， 平衡多用户易休眠设备与丢包之间的值， 当>= (WLAN_LARGE_NETBUF_CNT + 1)时不丢包。 */
#define WIFI_CUSTOMIZE_CACHE_DROP_THRESHOLD  (WLAN_LARGE_NETBUF_CNT >> 1)

#endif // soc_customize_wifi.h

