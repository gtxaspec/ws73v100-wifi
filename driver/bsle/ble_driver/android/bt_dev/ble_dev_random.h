/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: This module defines the security random num get for ble.
 */
 
#ifndef BLE_DEV_RANDOM_H_
#define BLE_DEV_RANDOM_H_
long ble_send_random_msg(uint8_t *random);
 
#define BG_COMMON_IOCTL_READ_RANDOM_CMD 0xFFAA
// random数据长度
#define DEVICE_RANDOM_LENGTH 32
 
 
#endif /* end of BLE_DEV_RANDOM_H_ */