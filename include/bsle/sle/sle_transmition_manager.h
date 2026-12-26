/**
 * Copyright (c) @CompanyNameMagicTag 2022. All rights reserved.
 *
 * Description: SLE Trans Manager module.
 */

/**
 * @defgroup sle_trans_manager trans manager API
 * @ingroup  SLE
 * @{
 */

#ifndef SLE_TM_SIGNAL_H
#define SLE_TM_SIGNAL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  连接管理查询能力比特位参数
 */
typedef struct {
    uint32_t relay_capability : 1;         /*!< @if Eng relay capability
                                                @else   中继能力 @endif */
    uint32_t trans_mode : 1;               /*!< @if Eng trans mode
                                                @else   传输模式 @endif */
    uint32_t measurement_capability : 1;   /*!< @if Eng measurement capability
                                                @else   测量能力 @endif */
    uint32_t access_slb : 1;               /*!< @if Eng access slb
                                                @else   slb接入 @endif */
    uint32_t access_sle : 1;               /*!< @if Eng access sle
                                                @else   sle接入 @endif */
    uint32_t mtu : 1;                      /*!< @if Eng max mtu
                                                @else   最大支持mtu @endif */
    uint32_t mps : 1;                      /*!< @if Eng max mps
                                                @else   最大支持mps @endif */
    uint32_t reverse : 25;                 /*!< @if Eng reverse
                                                @else   保留比特位 @endif */
} sle_transmission_signal_capability_bit_t;

/**
 * @if Eng
 * @brief  Callback invoked when trans data idle.
 * @par Callback invoked when trans data idle.
 * @par Depends:
 * @see  sle_transmission_callbacks_t
 * @else
 * @brief  空口传输空闲回调函数。
 * @par Description: 空口传输空闲回调函数。
 * @par 依赖：
 * @see  sle_transmission_callbacks_t
 * @endif
 */
typedef void (*sle_trans_data_idle_callback)(void);

/**
 * @if Eng
 * @brief Struct of SLE transmission manager callback function.
 * @else
 * @brief SLE传输管理回调函数接口定义。
 * @endif
 */
typedef struct {
    sle_trans_data_idle_callback send_data_idle_cb;          /*!< @if Eng Trans data busy callback.
                                                                @else   空口传输空闲回调函数。 @endif */
} sle_transmission_callbacks_t;

/**
 * @if Eng
 * @brief  Send signal capability request.
 * @par Description: Send signal capability request.
 * @param [in] conn_id   Connection id.
 * @param [in] param     Capability info.
 * @retval error code
 * @par Depends:
 * @li  sle_common.h
 * @else
 * @brief  发送连接管理能力查询请求。
 * @par Description: 发送连接管理能力查询请求。
 * @param [in] conn_id   连接 ID。
 * @param [in] param     查询的能力信息。
 * @retval 执行结果错误码。
 * @par 依赖：
 * @li  sle_common.h
 * @endif
 */
errcode_t sle_transmission_signal_capability_req(uint16_t conn_id, sle_transmission_signal_capability_bit_t *param);

/**
 * @if Eng
 * @brief Register SLE ssap transmission callbacks.
 * @par Description: Register SLE ssap transmission callbacks.
 * @param  [in]  func Callback function.
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  注册SLE SSAP 传输回调函数。
 * @par Description: 注册SLE SSAP 传输回调函数。
 * @param  [in]  func 回调函数。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败。参考 @ref errcode_t
 * @endif
 */
errcode_t sle_transmission_register_callbacks(sle_transmission_callbacks_t *func);

/**
 * @if Eng
 * @brief SSAP flow control wait time setting function.
 * @par Description: Set 0xFFFF to not wait, if the link is busy, return send failed
 * @param [in] milliseconds time.
 * @retval void.
 * @else
 * @brief  ssap 流控等待时间设置函数。
 * @par Description: 设置0xFFFF不等待,如果链路繁忙返回发送失败。
 * @param [in] milliseconds 时间毫秒
 * @retval 无返回值。
 * @endif
 */
void sle_set_ssap_waitfor_time(uint16_t milliseconds);

/**
 * @if Eng
 * @brief SSAP Qos max buffer size setting function.
 * @par Description: SSAP Qos max buffer size setting function，the value is 0~100.
 * @param [in] buff_size max buffer size.
 * @retval void.
 * @else
 * @brief ssap Qos缓冲区最大数量设置。
 * @par Description: ssap Qos缓冲区最大数量设置，取值0~100.
 * @param [in] buff_size 最大缓冲区大小
 * @retval 无返回值。
 * @endif
 */
void sle_set_ssap_max_buff_size(uint8_t buff_size);

#ifdef __cplusplus
}
#endif
#endif /* SLE_TM_SIGNAL */
/**
 * @}
 */