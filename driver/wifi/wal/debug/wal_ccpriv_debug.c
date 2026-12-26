/*
 * Copyright (c) CompanyNameMagicTag 2022-2022. All rights reserved.
 * Description: wal ccpriv debug api.
 */
#include "efuse_opt.h"
#include "oal_ext_if.h"
#include "wlan_types_common.h"
#include "wlan_spec.h"
#include "wal_utils.h"
#include "wlan_msg.h"
#include "oam_ext_if.h"
#include "mac_vap_ext.h"
#include "wal_common.h"
#include "wal_config.h"
#include "wal_ccpriv_debug_cali_debug.h"
#include "hal_common_ops_device_rom.h"
#include "gpio_ext.h"
#include "hmac_sdp.h"
#include "hmac_scan.h"
#include "wal_linux_ccpriv.h"

#undef THIS_FILE_ID
#define THIS_FILE_ID DIAG_FILE_ID_WIFI_HOST_WAL_CCPRIV_DEBUG_C

#undef THIS_MOD_ID
#define THIS_MOD_ID DIAG_MOD_ID_WIFI_HOST

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define WAL_CCPRIV_CMD_NAME_MAX_LEN 80
#define WAL_HIPRIV_CMD_NAME_MAX_LEN     80                          /* 字符串中每个单词的最大长度(原20) */
#define WAL_HIPRIV_CMD_VALUE_MAX_LEN    10                          /* 字符串中某个对应变量取值的最大位数 */
#define SET_APP_IE_CMD_PAYLOAD_LEN (MAC_IE_HDR_LEN + MAC_OUI_LEN + MAC_OUITYPE_LEN)
#define bw_enum_to_number(bw)  ((bw) == 0 ? 20 : (bw) == 1 ? 40 : 80)

#ifdef _PRE_WLAN_RF_CALI_DEBUG
// 单音测试参数
#define SINGLE_TONE_TEST_8BITS           8
#define SINGLE_TONE_TEST_16BITS          16
#define SINGLE_TONE_TEST_24BITS          24
#define SINGLE_TONE_TEST_ACCUM_TYPE      4
#define SINGLE_TONE_TEST_TYPE_BUTT       6
#define SINGLE_TONE_TEST_FLAG_BUTT       4
#define SINGLE_TONE_TEST_CHAN_BUTT       3
#define SINGLE_TONE_TEST_TIMES_BUTT      7
#define SINGLE_TONE_TEST_PARAM3_BUTT     15
#define SINGLE_TONE_TEST_PARAM4_BUTT     0xc8
#endif
typedef enum {
    WAL_CALI_INFO_DUMP_PARAM_CUR_BW,
    WAL_CALI_INFO_DUMP_PARAM_CUR_RXDC,
    WAL_CALI_INFO_DUMP_PARAM_CUR_TXDC,
    WAL_CALI_INFO_DUMP_PARAM_CUR_TXIQ,
    WAL_CALI_INFO_DUMP_PARAM_CUR_RXIQ,
    WAL_CALI_INFO_DUMP_PARAM_CUR_TXPWR,
    WAL_CALI_INFO_DUMP_PARAM_CUR_DPD,
    WAL_CALI_INFO_DUMP_PARAM_BW,
    WAL_CALI_INFO_DUMP_PARAM_RXDC,
    WAL_CALI_INFO_DUMP_PARAM_TXDC,
    WAL_CALI_INFO_DUMP_PARAM_TXIQ,
    WAL_CALI_INFO_DUMP_PARAM_RXIQ,
    WAL_CALI_INFO_DUMP_PARAM_TXPWR,
    WAL_CALI_INFO_DUMP_PARAM_DPD,

    WAL_CALI_INFO_DUMP_PARAM_BUTT
} wal_cali_info_dump_param_enum;

typedef enum {
    DIAG_SET_MEM_LIMIT = 0,
    DIAG_SET_RATE_LIMIT = 1,
    DIAG_GET_DEBUG_INFO = 2,
    DIAG_CMD_BUF,
} diag_limit_cmd_enum;

typedef struct {
    const osal_char *cmd_name;
    osal_s32 min;
    osal_s32 max;
    osal_u16 msg_id;
} wal_debug_cmd_one_int_args;

typedef struct {
    td_u32 cmd;
    td_u32 value;
} diag_limit_cmd_stu;

osal_u32 uapi_ccpriv_send_random_mac_oui(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_kick_user(oal_net_device_stru *netdev, osal_s8 *param);
osal_u32 uapi_ccpriv_get_nvram_power(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_set_scan_param(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_dhcp_debug(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_set_ampdu_amsdu(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_set_keepalive_mode(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_common_debug(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_set_ap_user_aging_time(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_SMOOTH_PHASE
osal_u32 uapi_ccpriv_set_smooth_phase_en(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
osal_u32 uapi_ccpriv_addba_req(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_delba_req(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_beacon_chain_switch(oal_net_device_stru *net_dev, osal_s8 *pc_param);
osal_u32 uapi_ccpriv_ampdu_tx_on(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_packet_xmit(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_wmm_switch(oal_net_device_stru *net_dev, osal_s8 *pc_param);
osal_u32 uapi_ccpriv_set_sleep(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_FEATURE_M2S
osal_u32 uapi_ccpriv_set_m2s_switch(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
#ifdef _PRE_WLAN_FEATURE_WOW_OFFLOAD
osal_u32 uapi_ccpriv_show_dhcpoffload_info(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_clear_wow_offload_info(oal_net_device_stru *net_dev, osal_s8 *pc_param);
#endif
#ifdef _PRE_WLAN_FEATURE_OPMODE_NOTIFY
osal_u32 uapi_ccpriv_set_opmode_notify(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
#ifdef _PRE_WLAN_FEATURE_FTM
osal_u32 uapi_ccpriv_ftm(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
osal_u32 uapi_ccpriv_multi_bssid_enable(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_FEATURE_WUR_TX
osal_u32 uapi_ccpriv_wur_send_setup(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_wur_send_teardown(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_wur_enable_option(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
#ifdef _PRE_WLAN_FEATURE_SINGLE_PROXYSTA
osal_u32 uapi_ccpriv_single_proxysta_debug(oal_net_device_stru *net_dev, osal_s8 *pc_param);
#endif
osal_u32 uapi_ccpriv_set_ru_allocation(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_FEATURE_11AX
osal_u32 uapi_ccpriv_set_11ax_softap_para(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_set_sts_sung_mung(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
#ifdef _PRE_WLAN_FEATURE_WFA_SUPPORT
osal_u32 uapi_ccpriv_sigma_add_stream(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_sigma_traffic(oal_net_device_stru *net_dev, osal_s8 *param);
#endif
osal_u32 uapi_ccpriv_set_2040_coext_support(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_FEATURE_SMPS
osal_u32 uapi_ccpriv_set_smps_mode(oal_net_device_stru *net_dev, osal_s8 *pc_param);
#endif
#if defined(_PRE_MULTI_CORE_MODE_OFFLOAD_DMAC) && defined(_PRE_MULTI_CORE_MODE) \
        && (_PRE_MULTI_CORE_MODE_OFFLOAD_DMAC == _PRE_MULTI_CORE_MODE)
osal_u32 uapi_ccpriv_aifsn_cfg(oal_net_device_stru *net_dev, osal_s8 *pc_param);
osal_u32 uapi_ccpriv_cw_cfg(oal_net_device_stru *net_dev, osal_s8 *pc_param);
#endif
osal_u32 uapi_ccpriv_rssi_limit(oal_net_device_stru *net_dev, osal_s8 *param);
#ifdef _PRE_WLAN_DFT_STAT
osal_u32 uapi_ccpriv_get_vap_stat(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_get_vap_aggre_info(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_get_hw_stat(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_hw_stat_enable(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_get_vap_stat_new(oal_net_device_stru *net_dev, osal_s8 *param);
osal_u32 uapi_ccpriv_vap_stat_enable(oal_net_device_stru *net_dev, osal_s8 *param);
#endif

#ifdef _PRE_WLAN_FEATURE_ALWAYS_TX
osal_u32 uapi_ccpriv_get_fast_result(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 ret;
    osal_u8  result;

    ret = wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_C_CFG_GET_FAST_RESULT,
        (osal_u8 *)&result, OAL_SIZEOF(result));
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_PWR, "{uapi_ccpriv_get_fast_result::send msg failed[%d]!}", ret);
        return (osal_u32)ret;
    }
    return OAL_SUCC;
}

osal_u32 uapi_ccpriv_reset_fast_result(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 ret;
    osal_u8  result;

    ret = wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_C_CFG_RESET_FAST_RESULT,
        (osal_u8 *)&result, OAL_SIZEOF(result));
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_PWR, "{uapi_ccpriv_reset_fast_result::send msg failed[%d]!}", ret);
        return (osal_u32)ret;
    }
    return OAL_SUCC;
}
#endif

#ifdef _PRE_WLAN_FEATURE_PK_MODE
/*****************************************************************************
 功能描述  : ccpriv命令 设置pk模式开关阈值
****************************************************************************/
static uint32_t  uapi_ccpriv_pk_mode_th_reset(oal_net_device_stru *net_dev, int8_t *param)
{
    mac_cfg_pk_mode_th_reset_stru    pk_mode_param;
    uint32_t                   ret;
    osal_u32                   val;
    int32_t                    rst;

    /* 获取低门限pk阈值存入args */
    ret = wal_cmd_get_digit_with_check_max(&param, 255, &val);  // 最大值255
    if (ret != OAL_SUCC) {
            oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_pk_mode_th_reset::return err_code[%u]!}", ret);
            return ret;
        }
    pk_mode_param.low_th = val;
    /* 获取高门限pk阈值存入args */
    ret = wal_cmd_get_digit_with_check_max(&param, 255, &val);  // 最大值255
    if (ret != OAL_SUCC) {
            oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_pk_mode_th_reset::return err_code[%u]!}", ret);
            return ret;
        }
    pk_mode_param.high_th = val;

    rst = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_PK_MODE_TH,
        (uint8_t *)&pk_mode_param, OAL_SIZEOF(mac_cfg_pk_mode_th_reset_stru));
    if (rst != OAL_SUCC) {
        wifi_printf("func[%s] line[%d] rst[%d]\r\n", __func__, __LINE__, rst);
        oam_error_log1(0, OAM_SF_ANY, "{uapi_ccpriv_pk_mode_th_reset:: return err code %d!}", rst);
        return rst;
    }
    return OAL_SUCC;
}
#endif

osal_u32 uapi_ccpriv_fe_cali_debug(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 ret;
    osal_u8 cmd_data[WAL_CCPRIV_CMD_NAME_MAX_LEN] = {0};
    osal_u16 cmd_data_len = 0;
/*
    echo "wlan0 cali_debug cali_type function value0 value1 … valuen" > /sys/ccsys/ccpriv
    cali_debug 命令头
    cali_type 校准类型，按需添加类型字符串
        tx_dc  rx_dc  tx_pwr  tx_iq  rx_iq  rc
    function 执行功能，校准内部自行定义枚举，如配置通路，执行校准，修改补偿值等
    value 命令可用的参数，按需添加，解析命令时获取参数数值和参数个数
*/
    if (net_dev == OSAL_NULL || param == OSAL_NULL) {
        oam_error_log0(0, OAM_SF_ANY, "uapi_ccpriv_fe_cali_debug input net_dev or param is NULL.");
        return OAL_FAIL;
    }

    ret = uapi_ccpriv_fe_cali_debug_param(param, cmd_data, WAL_CCPRIV_CMD_NAME_MAX_LEN, &cmd_data_len);
    if (ret != OAL_SUCC || cmd_data_len == 0) {
        oam_error_log0(0, OAM_SF_ANY, "uapi_ccpriv_fe_cali_debug get param error!");
        return ret;
    }
    /* 抛事件到wal层处理 */
    ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_CALI_DEBUG, cmd_data, cmd_data_len);
    if (osal_unlikely(ret != OAL_SUCC)) {
        oam_error_log1(0, OAM_SF_ANY, "uapi_ccpriv_fe_cali_debug failed ret[%d].", ret);
    }
    return ret;
}

OAL_CONST osal_s8 *cali_info_dump_param_name[WAL_CALI_INFO_DUMP_PARAM_BUTT] = {
    "cur_bw",
    "cur_rxdc",
    "cur_txdc",
    "cur_txiq",
    "cur_rxiq",
    "cur_txpwr",
    "cur_dpd",
    "bw",
    "rxdc",
    "txdc",
    "txiq",
    "rxiq",
    "txpwr",
    "dpd"
};
OAL_STATIC osal_u32 wal_ccpriv_cali_get_params(osal_s8 *param, hal_cali_info_dump_stru *cali_info_param)
{
    osal_s8 args[WAL_CCPRIV_CMD_NAME_MAX_LEN];
    osal_u8 param_index;
    osal_u32 off_set, ret;
    /* 获取第一个参数cali_mode */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        return ret;
    }
    for (param_index = 0; param_index < WAL_CALI_INFO_DUMP_PARAM_BUTT; param_index++) {
        if (!osal_strcmp(cali_info_dump_param_name[param_index], (const osal_s8 *)args)) {
            break;
        }
    }
    if (WAL_CALI_INFO_DUMP_PARAM_BUTT == param_index) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_get_cali_info_dump::no such param for cali info dump!}");
        return OAL_FAIL;
    }
    cali_info_param->cali_mode = param_index;
    param = param + off_set;

    /* cali_mode<=6 则为获取当前校准环境下的补偿值 忽略后续参数 */
    if (cali_info_param->cali_mode <= 6) {
        return OAL_SUCC;
    }
    /* 获取第二个参数chnl */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        return ret;
    }
    cali_info_param->chnl = (osal_u8)oal_atoi((const osal_s8 *)args);
    param = param + off_set;
    /* 获取第三个参数band */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        return ret;
    }
    cali_info_param->band = (osal_u8)oal_atoi((const osal_s8 *)args);
    param = param + off_set;
    /* 获取第四个参数bw */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        return ret;
    }
    cali_info_param->bw = (osal_u8)oal_atoi((const osal_s8 *)args);
    param = param + off_set;

    /* 获取第五个参数信道freq */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        return ret;
    }
    cali_info_param->freq = (osal_u16)oal_atoi((const osal_s8 *)args);

    return OAL_SUCC;
}

OAL_STATIC osal_u32 uapi_ccpriv_get_cali_info_dump(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 rst;
    hal_cali_info_dump_stru cali_info = { 0 };

    if (wal_ccpriv_cali_get_params(param, &cali_info) != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_get_cali_info_dump::params are wrong!}");
        return OAL_FAIL;
    }
    rst = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_CALI_INFO_DUMP,
        (osal_u8 *)&cali_info, OAL_SIZEOF(cali_info));
    if (OAL_UNLIKELY(rst != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_get_cali_info_dump::return err code [%d]!}", rst);
        return (osal_u32)rst;
    }
    return OAL_SUCC;
}
#ifdef _PRE_WLAN_RF_CALI_DEBUG
osal_u32 uapi_ccpriv_signle_tone_type_other(oal_net_device_stru *net_dev, osal_s8 *param, osal_u32 *data)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_u8 flag = 0;
    osal_u32 para3 = 0;
    osal_u32 para4 = 0;
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN];

    /* 参数2:使能 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_signle_tone::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    flag = (osal_u8)oal_atoi((const osal_s8 *)name);
    *data |= (flag << SINGLE_TONE_TEST_8BITS);
    /* 参数3:值1 */
    param = param + off_set;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_signle_tone::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    para3 = (osal_u32)oal_atoi((const osal_s8 *)name);
    *data |= (para3 << SINGLE_TONE_TEST_16BITS);

    /* 参数4:值2 */
    param = param + off_set;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_signle_tone::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    para4 = (osal_u32)oal_atoi((const osal_s8 *)name);
    *data |= (para4 << SINGLE_TONE_TEST_24BITS);
    wifi_printf("\tType other, enable[%d]para3[%d]para4[%d]\n", flag, para3, para4);
    return EXT_SUCCESS;
}

/* ****************************************************************************
 函 数 名  : uapi_ccpriv_signle_tone
 功能描述  : 单音测试
 输入参数  : 参数类型 使能 值1 值2
**************************************************************************** */
osal_u32 uapi_ccpriv_signle_tone(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_u32 data;
    osal_u32 type;
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN];

    /* 参数1:参数类型 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_signle_tone::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    type = (osal_u32)oal_atoi((const osal_s8 *)name);
    data = type;
    param = param + off_set;

    ret = uapi_ccpriv_signle_tone_type_other(net_dev, param, &data);
    ret |= (osal_s32)wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2D_C_CFG_SINGLE_TONE_TEST,
        (osal_u8 *)&data, sizeof(data));
    if (ret != OAL_SUCC) {
        wifi_printf("{uapi_ccpriv_signle_tone::return err code [%d]!}", ret);
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_signle_tone::return err code [%d]!}", ret);
        return ret;
    }

    return EXT_SUCCESS;
}

osal_u32 uapi_ccpriv_txdc_step_type(oal_net_device_stru *net_dev, osal_s8 *param, osal_u32 *data)
{
    osal_u32 para3 = 0;
    osal_u32 para4 = 0;
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN];

    /* 参数3:使能 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_txdc_step_type::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    para3 = (osal_u8)oal_atoi((const osal_s8 *)name);
    *data |= (para3 << SINGLE_TONE_TEST_16BITS);
    param = param + off_set;

    /* 参数4:使能 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_txdc_step_type::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    para4 = (osal_u8)oal_atoi((const osal_s8 *)name);
    *data |= (para4 << SINGLE_TONE_TEST_24BITS);
    param = param + off_set;
    return EXT_SUCCESS;
}

/* ****************************************************************************
 函 数 名  : uapi_ccpriv_txdc_step
 功能描述  : txdc
 输入参数  : 参数类型 值1 值2 值3
**************************************************************************** */
osal_u32 uapi_ccpriv_txdc_step(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_u32 data;
    osal_u32 type;
    osal_u32 para2 = 0;
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN];

    /* 参数1:参数类型 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_txdc_step::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    type = (osal_u32)oal_atoi((const osal_s8 *)name);
    data = type;
    param = param + off_set;

    /* 参数2:使能 */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_txdc_step::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    para2 = (osal_u8)oal_atoi((const osal_s8 *)name);
    data |= (para2 << SINGLE_TONE_TEST_8BITS);
    param = param + off_set;

    ret = uapi_ccpriv_txdc_step_type(net_dev, param, &data);
    if (ret != EXT_SUCCESS) {
        return ret;
    }

    ret = (osal_s32)wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2D_C_CFG_TXDC_STEP_TEST,
        (osal_u8 *)&data, sizeof(data));
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_txdc_step::return err code [%d]!}", ret);
        return ret;
    }

    return EXT_SUCCESS;
}
#endif

static osal_u32 uapi_ccpriv_get_channel_list(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 ret;
    ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_GET_CHANNEL_LIST, OSAL_NULL, 0);
    if (OAL_UNLIKELY(ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_get_channel_list::return err code %d!}", ret);
        return (osal_u32)ret;
    }
    return OAL_SUCC;
}

static osal_u32 uapi_ccpriv_pkt_debug(oal_net_device_stru *cfg_net_dev, osal_s8 *param)
{
    osal_u32 off_set;
    osal_s32 err;
    osal_s8 ac_name[WAL_CCPRIV_CMD_NAME_MAX_LEN];
    mac_pkt_debug_ctl_stru debug_ctl = {0};

    if (wal_get_cmd_one_arg(param, ac_name, OAL_SIZEOF(ac_name), &off_set) != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_CFG,
            "{uapi_ccpriv_pkt_debug::'wlan0 pkt_debug [on|off|clear|dump|trace|stats|delay]'!}");
        return OAL_FAIL;
    }

    if (osal_strcmp("dump", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.dump = 1;
    } else if (osal_strcmp("off", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.off = 1;
    } else if (osal_strcmp("trace", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.trace = 1;
    } else if (osal_strcmp("icmp", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.icmp = 1;
    } else if (osal_strcmp("auth", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.auth = 1;
    } else if (osal_strcmp("arp", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.arp = 1;
    } else if (osal_strcmp("eapol", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.eapol = 1;
    } else if (osal_strcmp("assoc", (const osal_char *)ac_name) == 0) {
        debug_ctl.bits.assoc = 1;
    } else {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_pkt_debug:: please check second arg!}");
        return OAL_FAIL;
    }

    err = wal_sync_send2device_no_rsp(wal_util_get_vap_id(cfg_net_dev), WLAN_MSG_W2D_C_CFG_DEVICE_PKT_DBG,
        (osal_u8 *)&debug_ctl, OAL_SIZEOF(mac_pkt_debug_ctl_stru));
    if (err != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_pkt_debug::return err code [%d]!}", err);
    }

    return (osal_u32)err;
}

/*****************************************************************************
 功能描述  : 设置性能峰值测试类型开关
*****************************************************************************/
static osal_u32 uapi_ccpriv_set_thruput_test(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 ret;
    osal_s32 cfg_rst;
    osal_u32 off_set = 0;
    osal_u8 thruput_type;
    osal_u8 value;
    osal_s8 *param_tmp = param;
    mac_cfg_thruput_test_stru thruput_info;
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN];
    (osal_void)memset_s(&thruput_info, OAL_SIZEOF(thruput_info), 0, OAL_SIZEOF(thruput_info));

    /* 获取性能测试类型 */
    ret = wal_get_cmd_one_arg(param_tmp, name, WAL_CCPRIV_CMD_NAME_MAX_LEN, &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_thruput_test::get type failed [%d]!}", ret);
        return ret;
    }
    param_tmp += off_set;
    thruput_type = (osal_u8)oal_atoi((const osal_s8 *)name);

    /* 获取设定置 */
    ret = wal_get_cmd_one_arg(param_tmp, name, WAL_CCPRIV_CMD_NAME_MAX_LEN, &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_thruput_test::get value failed [%d]!}", ret);
        return ret;
    }
    param_tmp += off_set;
    value = (osal_u8)oal_atoi((const osal_s8 *)name);

    thruput_info.thruput_type   = thruput_type;
    thruput_info.value = value;

    cfg_rst = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_THRUPUT_TEST,
        (osal_u8 *)&thruput_info, OAL_SIZEOF(thruput_info));
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_thruput_test::send event failed [%d]!}", cfg_rst);
        return (osal_u32)cfg_rst;
    }

    return OAL_SUCC;
}

td_u32 uapi_ccpriv_log_debug(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32            ret, off_set;
    osal_s8             name[WAL_CCPRIV_CMD_NAME_MAX_LEN] = {0};
    osal_u32            cnt, time, i;

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_log_debug:: get arg 1 return err_code [%d]!}", ret);
        return ret;
    }
    param += off_set;
    cnt = (osal_u32)oal_atoi((const osal_s8 *)name);

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_log_debug:: get arg 2 return err_code [%d]!}", ret);
        return ret;
    }
    time = (osal_u32)oal_atoi((const osal_s8 *)name);

    /* hso log压测 */
    for (i = 0; i < cnt; i++) {
        oam_error_log4(0, OAM_SF_ANY, "uapi_ccpriv_log_debug:: %d %d %d %d", i, i, i, i);
        osal_udelay(time);
    }
    osal_printk("uapi_ccpriv_log_debug, cnt:%d, time:%dus, i:%d.\r\n", cnt, time, i);
    return OAL_SUCC;
}

osal_u32 uapi_ccpriv_log_limit(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 off_set = 0;
    osal_s32 ret;
    diag_limit_cmd_stu diag_cmd = { 0 };
    osal_s8 name[WAL_CCPRIV_CMD_NAME_MAX_LEN] = { 0 };

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_log_limit::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    param += off_set;
    diag_cmd.cmd = (osal_u32)oal_atoi((const osal_s8 *)name);
    if (diag_cmd.cmd >= DIAG_CMD_BUF) {
        osal_printk("uapi_ccpriv_log_limit, set cmd[%u] over range[0-%u] err.\r\n", diag_cmd.cmd, DIAG_CMD_BUF - 1);
        return EXT_FAILURE;
    } else if (diag_cmd.cmd == DIAG_GET_DEBUG_INFO) {
        osal_printk("debug_info: $value1: 0:set_mem_limit, 1:set_rate_limit, 2:show_debug_info.\r\n");
    }

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_log_limit::wal_get_cmd_one_arg err_code [%d]!}", ret);
        return ret;
    }
    diag_cmd.value = (osal_u32)oal_atoi((const osal_s8 *)name);

    ret = wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2D_C_CFG_DIAG_LOG_LIMIT,
        (osal_u8 *)&diag_cmd, sizeof(diag_cmd));
    if (ret != EXT_SUCCESS) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_log_limit::return err code [%d]!}", ret);
        return ret;
    }

    osal_printk("uapi_ccpriv_log_limit, cmd:%u, value:%u\r\n", diag_cmd.cmd, diag_cmd.value);
    return EXT_SUCCESS;
}

#define EFUSE_MAX_BYTE 128
#define DECIMAL_NUM 10
#define BYTE_BIT_SIZE 8
OAL_STATIC osal_u32  uapi_ccpriv_efuse_read(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 ret = OAL_FAIL;
    osal_u32 arg_ret;
    osal_u32 off_set;
    osal_u8 arg1[WAL_CCPRIV_CMD_NAME_MAX_LEN];
    osal_u8 arg2[WAL_CCPRIV_CMD_NAME_MAX_LEN];
    osal_u16 efuse_id;
    osal_u16 bit_len;
    osal_u8 data[EFUSE_MAX_BYTE] = {0};
    osal_u8 read_byte;
    osal_u8 index;

    arg_ret = wal_get_cmd_one_arg(param, arg1, OAL_SIZEOF(arg1), &off_set);
    if (arg_ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_setcountry::wal_get_cmd_one_arg return err_code [%d]!}",
                         arg_ret);
        return arg_ret;
    }
    efuse_id = (osal_u32)oal_strtol(arg1, OAL_PTR_NULL, DECIMAL_NUM);

    param = param + off_set;
    arg_ret = wal_get_cmd_one_arg(param, arg2, OAL_SIZEOF(arg2), &off_set);
    if (arg_ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_setcountry::wal_get_cmd_one_arg return err_code [%d]!}", arg_ret);
        return arg_ret;
    }
    bit_len = (osal_u32)oal_strtol(arg2, OAL_PTR_NULL, DECIMAL_NUM);
    read_byte = ((bit_len % BYTE_BIT_SIZE != 0) ? (bit_len / BYTE_BIT_SIZE + 1) : (bit_len / BYTE_BIT_SIZE));
    ret = uapi_efuse_read(efuse_id, (osal_u8 *)data, read_byte);
    if (ret != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_PWR, "{uapi_ccpriv_setmac failed!}");
    }
    printk("\n");
    for (index = 0; index < read_byte; index++) {
        printk("data[%d]=0x%x ", index, data[index]);
    }
    printk("\n");
    return ret;
}

OAL_STATIC osal_u32 uapi_ccpriv_set_log_level(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_s32 msg_ret;
    osal_s32 level;
    osal_u32 off_set;
    osal_s8 val[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    osal_u32 ret;

    ret = wal_get_cmd_one_arg_digit(param, val, sizeof(val), &off_set, &level);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_log_level::wal_get_cmd_one_arg_digit return err_code [%d]!}",
            ret);
        return ret;
    }

    if (level < 0) { /* 参数异常: log level > 0 */
        wifi_printf("log_level err %d\r\n", level);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }
    msg_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_LOG_LEVEL,
        (osal_u8 *)&level, OAL_SIZEOF(level));
    if (OAL_UNLIKELY(msg_ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_log_level::return err code %d!}", msg_ret);
        return (osal_u32)msg_ret;
    }

    return OAL_SUCC;
}

#ifdef _PRE_WLAN_CFGID_DEBUG
#ifdef _PRE_WLAN_FEATURE_11K
/*****************************************************************************
 功能描述  : 发送radio measurement report帧
*****************************************************************************/
OAL_STATIC osal_u32  uapi_ccpriv_send_radio_meas_rpt(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32                       off_set = 0;
    osal_u32                       ret;
    osal_s8                        name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    osal_u8                        mac_addr[WLAN_MAC_ADDR_LEN] = {0};    /* MAC地址 */
    mac_cfg_radio_meas_info_stru  cfg_radio_meas_cfg;

    (osal_void)memset_s(&cfg_radio_meas_cfg, OAL_SIZEOF(cfg_radio_meas_cfg), 0, OAL_SIZEOF(cfg_radio_meas_cfg));

    /* wlan0 send_radio_meas_rpt [act_type] [对端地址] [meas type] [meas duration][chn_num] [BCN type] [BCN mac addr] */
    /* echo "wlan0 send_radio_meas_rpt 0 AA:BB:CC:11:22:26 5 100 149 1 ff:ff:ff:ff:ff:ff" */
    /* action type */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_rpt::action_type err_code [%d]!}", ret);
        return ret;
    }
    cfg_radio_meas_cfg.action_type = (osal_u8)oal_atoi((const osal_s8 *)name);

    /* 获取mac地址 */
    param = param + off_set;
    ret = wal_ccpriv_get_mac_addr(param, (osal_u8 *)mac_addr, &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_rpt::wal_ccpriv_get_mac_addr failed!}");
        return ret;
    }
    oal_set_mac_addr((osal_u8 *)(cfg_radio_meas_cfg.auc_mac_addr), (const osal_u8 *)mac_addr);

    oam_warning_log4(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_rpt::mac_addr=%x:%x:%x:%x:xx:xx}",
                     cfg_radio_meas_cfg.auc_mac_addr[0], cfg_radio_meas_cfg.auc_mac_addr[1],
                     cfg_radio_meas_cfg.auc_mac_addr[2], cfg_radio_meas_cfg.auc_mac_addr[3]); /* index: 2, 3 */

    param = param + off_set;
    ret = wal_handel_radio_meas_rpt_cmd(&cfg_radio_meas_cfg, param);
    if (ret != OAL_SUCC) {
        return (osal_u32)ret;
    }

    ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SEND_RADIO_MEAS_RPT,
        (osal_u8 *)&cfg_radio_meas_cfg, OAL_SIZEOF(cfg_radio_meas_cfg));
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_rpt::return err code [%d]!}", ret);
        return (osal_u32)ret;
    }
    return OAL_SUCC;
}

STATIC osal_u32 ccpriv_meas_req_parse(osal_s8 *param, mac_cfg_radio_meas_info_stru *meas_cfg)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN];

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{ccpriv_meas_req_parse::means_type err_code [%d]!}", ret);
        return ret;
    }
    meas_cfg->means_type = (osal_u8)oal_atoi((const osal_s8 *)name);

    /* meas duration */
    param = param + off_set;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{ccpriv_meas_req_parse:: meas_duration err_code [%d]!}", ret);
        return ret;
    }
    meas_cfg->duration = (osal_u16)oal_atoi((const osal_s8 *)name);

    /* channum */
    param = param + off_set;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{ccpriv_meas_req_parse::channum err_code [%d]!}", ret);
        return ret;
    }
    meas_cfg->channum = (osal_u8)oal_atoi((const osal_s8 *)name);

    oam_warning_log3(0, OAM_SF_ANY, "{ccpriv_meas_req_parse::duration=%d, means_type=%d, channum=%d}",
        meas_cfg->duration, meas_cfg->means_type, meas_cfg->channum);

    if (meas_cfg->means_type == RM_RADIO_MEAS_BCN) {
        /* means_mode for bcn */
        param = param + off_set;
        ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
        if (ret != OAL_SUCC) {
            oam_warning_log1(0, OAM_SF_ANY, "{ccpriv_meas_req_parse::bcn_mode err_code [%d]!}", ret);
            return ret;
        }
        meas_cfg->bcn_mode = (osal_u8)oal_atoi((const osal_s8 *)name);

        /* 获取BSSID */
        param = param + off_set;
        ret = wal_ccpriv_get_mac_addr(param, (osal_u8 *)(meas_cfg->bssid), &off_set);
        if (ret != OAL_SUCC) {
            oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_req::bssid failed!}");
            return ret;
        }
        oam_warning_log4(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_req::bcn_mode=%d,bssid=%02x:ff:ff:ff:%02x:%02x}",
            /* 模糊打印，仅打印 3、4、5 位 */
            meas_cfg->bcn_mode, meas_cfg->bssid[3], meas_cfg->bssid[4], meas_cfg->bssid[5]);
    }
    return OAL_CONTINUE;
}

/* 发送radio measurement帧 */
STATIC osal_u32 uapi_ccpriv_send_radio_meas_req(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_s32 send_ret;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    mac_cfg_radio_meas_info_stru meas_cfg_info = {0};

    /* vap0 send_radio_meas_req [action_type] [对端mac地址] [meas type] [meas duration][chn_num]
       [BCN meas_type] [BCN mac addr] */

    /* sh ccpriv.sh "vap0 send_radio_meas_req 0 AA:BB:CC:11:22:26 5 100 149 1 ff:ff:ff:ff:ff:ff" */

    /* **************************************************************************
                                抛事件到wal层处理
    ************************************************************************** */
    /* action type */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_req::action_type err_code [%d]!}", ret);
        return ret;
    }
    meas_cfg_info.action_type = (osal_u8)oal_atoi((const osal_s8 *)name);

    /* 获取mac地址 */
    param = param + off_set;
    ret = wal_ccpriv_get_mac_addr(param, (osal_u8 *)(meas_cfg_info.auc_mac_addr), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_req::wal_ccpriv_get_mac_addr failed!}\r\n");
        return ret;
    }

    oam_warning_log4(0, OAM_SF_ANY,
        "{uapi_ccpriv_send_radio_meas_req::action_type=%d,mac_addr=%02x:ff:ff:ff:%02x:%02x}",
        meas_cfg_info.action_type,
        /* 模糊打印，仅打印 0、4、5 位 */
        meas_cfg_info.auc_mac_addr[0], meas_cfg_info.auc_mac_addr[4], meas_cfg_info.auc_mac_addr[5]);

    if (meas_cfg_info.action_type == MAC_RM_ACTION_RADIO_MEASUREMENT_REQUEST) {
        /* meas type */
        param = param + off_set;
        ret = ccpriv_meas_req_parse(param, &meas_cfg_info);
        if (ret != OAL_CONTINUE) {
            oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_send_radio_meas_req::meas_req_parse err_code [%d]!}", ret);
            return ret;
        }
    }

    send_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SEND_RADIO_MEAS_REQ,
        (osal_u8 *)&meas_cfg_info, OAL_SIZEOF(meas_cfg_info));
    if (OAL_UNLIKELY(send_ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{wal_ccpriv_send_neighbor_req::return err code [%d]!}", send_ret);
        return (osal_u32)send_ret;
    }
    return OAL_SUCC;
}
#endif
#endif /* end of _PRE_WLAN_CFGID_DEBUG */

/* SDP Service CCPRIV start */
OAL_STATIC osal_u32 wal_ccpriv_sdp_parse_time(osal_s8 *src_head, oal_sdp_wakeup_info *time_param)
{
    osal_u32 offset;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    osal_u32 ret;
    osal_s8 *param = src_head;

    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{wal_ccpriv_sdp_parse_time::wal_get_cmd_one_arg return err_code %d!}",
                         ret);
        return ret;
    }
    time_param->total_period = (osal_u32)oal_atoi((const osal_s8 *)name);

    /* 偏移，取下一个参数 */
    param = param + offset;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{wal_ccpriv_sdp_parse_time::wal_get_cmd_one_arg return err_code %d!}",
                         ret);
        return ret;
    }
    time_param->wake_period = (osal_u32)oal_atoi((const osal_s8 *)name);
    if ((time_param->total_period == 0) || (time_param->wake_period == 0)) {
        oam_warning_log2(0, OAM_SF_SDP, "{wal_ccpriv_sdp_parse_time::total[%d], wake[%d]!}",
                         time_param->total_period, time_param->wake_period);
        return OAL_FAIL;
    }

    time_param->attr_len = 0xC; /* 时间属性总长度0xC */
    time_param->total_type = 1;
    time_param->total_len = 4; /* Total Period (T=1,L=4,V=0xxxxxxxxx) */
    time_param->wake_type = 2; /* Wake Period (T=2,L=4,V=0xxxxxxxxx) */
    time_param->wake_len = 4; /* Wake Period (T=2,L=4,V=0xxxxxxxxx) */

    return OAL_SUCC;
}

OAL_STATIC osal_void wal_sdp_srt_to_hex(const osal_s8 *param, osal_u8 len, osal_s8 *value)
{
    osal_u8 index;

    for (index = 0; index < len; index++) {
        /* 每2位字符转为一个十六进制，第一位乘以16 */
        value[index / 2] = (osal_u8)(value[index / 2] * 16 * (index % 2) + oal_strtohex(param));
        param++;
    }
}

OAL_STATIC osal_u32 uapi_ccpriv_sdp_start_subscribe_svr(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 offset;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN] = {0};
    osal_s32 send_ret;
    osal_u32 ret;
    oal_sdp_subscribe_info *subscribe_param = OAL_PTR_NULL;
    oal_sdp_subscribe_info subscribe_info;
    (osal_void)memset_s(&subscribe_info, OAL_SIZEOF(subscribe_info), 0, OAL_SIZEOF(subscribe_info));
    subscribe_param = &subscribe_info;

    if (OAL_UNLIKELY((net_dev == OAL_PTR_NULL) || (param == OAL_PTR_NULL))) {
        oam_error_log2(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_start_subscribe_svr:net_dev or param null %p, %p!}",
            (uintptr_t)net_dev, (uintptr_t)param);
        return OAL_ERR_CODE_PTR_NULL;
    }

    /*
     * sdp订阅服务命令:ccpriv "wlan0 sdp_start_subscribe_svr service_name local_handle"
     */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    /* 传入的是十六进制字符，长度为name真实长度的2倍, 目前手机APP发出的是 1E87E9A99321 */
    if ((ret != OAL_SUCC) || (osal_strlen(name) != SDP_HASH_SERVICE_NAME_LEN * 2)) {
        oam_warning_log2(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_start_subscribe_svr:err_code %d!, osal_strlen(name):%d}", ret,
                         osal_strlen(name));
        return OAL_FAIL;
    }
    wal_sdp_srt_to_hex(name, osal_strlen(name), subscribe_param->name);

    /* 偏移，取下一个参数 */
    param = param + offset;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_start_subscribe_svr:wal_get_cmd_one_arg return err_code %d!}",
                         ret);
        return ret;
    }
    subscribe_param->local_handle = (osal_u8)oal_atoi((const osal_s8 *)name);
    if (subscribe_param->local_handle == 0) {
        oam_error_log0(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_start_subscribe_svr:local_handle is 0!}");
        return OAL_FAIL;
    }
    subscribe_param->type = 3; /* 3 表示 WAL_SDP_TEST_TYPE_SUBSCRIBE_SERVICE */

    send_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SDP_TEST_SYNC_PRIVATE,
        (osal_u8 *)&subscribe_info, OAL_SIZEOF(subscribe_info));
    if (OAL_UNLIKELY(send_ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_start_subscribe_svr::return err code %d!}", send_ret);
        return (osal_u32)send_ret;
    }

    return OAL_SUCC;
}

OAL_STATIC osal_u32 uapi_ccpriv_sdp_cancel_subscribe_svr(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 offset;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    osal_s32 send_ret;
    osal_u32 ret;
    oal_sdp_subscribe_info *subscribe_param = OAL_PTR_NULL;
    oal_sdp_subscribe_info subscribe_info;
    (osal_void)memset_s(&subscribe_info, OAL_SIZEOF(subscribe_info), 0, OAL_SIZEOF(subscribe_info));
    subscribe_param = &subscribe_info;

    if (OAL_UNLIKELY((net_dev == OAL_PTR_NULL) || (param == OAL_PTR_NULL))) {
        oam_error_log2(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_cancel_subscribe_svr:net_dev or param null %p, %p!}",
            (uintptr_t)net_dev, (uintptr_t)param);
        return OAL_ERR_CODE_PTR_NULL;
    }

    /*
     * sdp取消订阅服务命令:ccpriv "wlan0 sdp_cancel_subscribe_svr         local_handle "
     */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_cancel_subscribe_svr:wal_get_cmd_one_arg err %d!}", ret);
        return ret;
    }
    subscribe_param->local_handle = (osal_u8)oal_atoi((const osal_s8 *)name);
    if (subscribe_param->local_handle == 0) {
        oam_error_log0(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_cancel_subscribe_svr:local_handle is 0!}");
        return OAL_FAIL;
    }
    subscribe_param->type = 4; /* 4 表示 WAL_SDP_TEST_TYPE_SUBSCRIBE_CANCEL */

    send_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SDP_TEST_SYNC_PRIVATE,
        (osal_u8 *)&subscribe_info, OAL_SIZEOF(subscribe_info));
    if (OAL_UNLIKELY(send_ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_cancel_subscribe_svr::return err code %d!}", send_ret);
        return (osal_u32)send_ret;
    }

    return OAL_SUCC;
}

OAL_STATIC osal_u32 uapi_ccpriv_sdp_test(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 offset;
    osal_s8 name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    osal_s32 send_ret;
    osal_u32 ret;
    oal_sdp_wakeup_info *time_param = OAL_PTR_NULL;
    osal_s32 type;
    oal_sdp_wakeup_info time_info;
    (osal_void)memset_s(&time_info, OAL_SIZEOF(time_info), 0, OAL_SIZEOF(time_info));
    time_param = &time_info;

    if (OAL_UNLIKELY((net_dev == OAL_PTR_NULL) || (param == OAL_PTR_NULL))) {
        oam_error_log2(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::net_dev or param null ptr %p, %p!}",
            (uintptr_t)net_dev, (uintptr_t)param);
        return OAL_ERR_CODE_PTR_NULL;
    }

    /* sdp发测试命令: echo "wlan0 sdp_start type ratio total_period wake_period " > /sys/ccsys/ccpriv */
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::wal_get_cmd_one_arg return err_code %d!}", ret);
        return ret;
    }
    type = (osal_s32)oal_atoi((const osal_s8 *)name);
    if (type > 2) { /* 本命令仅支持type 0,1,2 */
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::get first para type %d invalid!}", type);
        return OAL_FAIL;
    }

    param = param + offset;
    ret = wal_get_cmd_one_arg(param, name, OAL_SIZEOF(name), &offset);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::wal_get_cmd_one_arg return err_code %d!}", ret);
        return ret;
    }
    /* sta up时信道切换的百分比ratio 仅支持1-9, 非法值时 使用5, 仅在联网成功后vap为sta并up时使用, 其他场景忽略该参数 */
    time_param->ratio = (osal_u8)oal_atoi((const osal_s8 *)name);

    time_param->type = (osal_u8)type;
    if (time_param->type == 0) { /* 私有同步帧测试，需获取时间参数 */
        ret = wal_ccpriv_sdp_parse_time(param, time_param);
        if (ret != OAL_SUCC) {
            oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::wal_ccpriv_sdp_parse_time return err %d!}", ret);
            return ret;
        }
    }
    send_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SDP_TEST_SYNC_PRIVATE,
        (osal_u8 *)&time_info, OAL_SIZEOF(time_info));
    if (OAL_UNLIKELY(send_ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_SDP, "{uapi_ccpriv_sdp_test::return err code %d!}", send_ret);
        return (osal_u32)send_ret;
    }

    return OAL_SUCC;
}
/* SDP Service CCPRIV END */

#ifdef _PRE_WLAN_FEATURE_P2P
static osal_u32 uapi_ccpriv_set_p2p_mode(oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 ret;
    osal_u32 p2p_protocol;
    osal_u32 p2p_band;
    osal_u32 p2p_enable;
    osal_s32 ret_val;
    p2p_common_info_stru p2p_common_info = {0};
    /*
     * 通用debug命令:
     * echo "p2p0 set_p2p_mode para0 para1 para2" > /sys/ccsys/ccpriv
     * para0 ---- enable  0:表示关闭设置    1:打开设置
     * para1 ---- protocol_mode  0:bgn      1:bgn+ax
     * para1 ---- band_width     0:20M      1:40M
    */

    /* 只能设置0和1表示使能和不使能 */
    ret = wal_cmd_get_digit_with_check_max(&param, 1, &p2p_enable);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_p2p_mode::p2p_enable err[%d]!}", ret);
        return ret;
    }
    p2p_common_info.enable = (osal_u8)p2p_enable;

    ret = wal_cmd_get_digit_with_check_max(&param, P2P_PROTOCOL_AX, &p2p_protocol);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_p2p_mode::p2p_protocol err[%d]!}", ret);
        return ret;
    }
    p2p_common_info.protocol_mode = (p2p_protocol_debug_enum_uint8)p2p_protocol;

    ret = wal_cmd_get_digit_with_check_max(&param, P2P_BAND_40M, &p2p_band);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_p2p_mode::p2p_band err[%d]!}", ret);
        return ret;
    }
    p2p_common_info.band_width = (p2p_band_debug_enum_uint8)p2p_band;

    /* 当前11ax不支持40M带宽，加上限制 */
    if ((p2p_protocol == P2P_PROTOCOL_AX) && (p2p_band == P2P_BAND_40M)) {
        wifi_printf("uapi_ccpriv_set_p2p_mode protocol 11ax not support 40M bandwidth\r\n");
        return OAL_FAIL;
    }

    wifi_printf("set_p2p_mode p2p_enable[%d] p2p_protocol[%d] p2p_band[%d]\r\n", p2p_enable, p2p_protocol, p2p_band);
    ret_val = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_C_CFG_P2P_SET_MODE,
        (osal_u8 *)&p2p_common_info, OAL_SIZEOF(p2p_common_info_stru));
    if (OAL_UNLIKELY(ret_val != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_p2p_mode::return err code [%d]!}", ret);
    }
    return (osal_u32)ret_val;
}

static osal_u32 uapi_ccpriv_get_p2p_mode(oal_net_device_stru *net_dev, osal_s8 *param)
{
    hmac_vap_stru *hmac_vap;
    struct osal_list_head *entry, *dlist_tmp;
    hmac_user_stru *hmac_user;
    osal_u8 *addr;

    hmac_vap = (hmac_vap_stru *)net_dev->ml_priv;
    if (hmac_vap == OSAL_NULL) {
        oam_error_log0(0, OAM_SF_ANY, "{uapi_ccpriv_get_p2p_mode::dev->ml_priv, return null!}");
        return OAL_FAIL;
    }
    wifi_printf("P2P Channel_num [%d]\r\n", hmac_vap->channel.chan_number);
    osal_list_for_each_safe(entry, dlist_tmp, &(hmac_vap->mac_user_list_head)) {
        hmac_user = osal_list_entry(entry, hmac_user_stru, user_dlist);
        if (hmac_user == OSAL_NULL) {
            continue;
        }
        addr = hmac_user->user_mac_addr;
        /* 1表示mac地址的第二位，2表示mac地址的第三位，3表示mac地址的第四位 */
        wifi_printf("P2P mac_addr[0x%x:0x%x:0x%x:0x%x:xx:xx]\r\n", addr[0], addr[1], addr[2], addr[3]);
        wifi_printf("P2P band_width [%d] protocol_mode[%d]\r\n",
            bw_enum_to_number(hmac_user->avail_bandwidth), hmac_user->avail_protocol_mode);
    }

    return OAL_SUCC;
}
#endif

/*****************************************************************************
 功能描述  : 设置随机mac addr扫描是否开启开关
 输入参数  : 无
 输出参数  : 无
*****************************************************************************/
OAL_STATIC osal_u32  uapi_ccpriv_set_random_mac_addr_scan(oal_net_device_stru *net_dev, osal_s8 *pc_param)
{
    osal_u32                      ul_ret;
    osal_s32                       l_ret;
    osal_u8                       rand_mac_addr_scan_switch;

    /* echo "wlan0 random_mac_addr_scan 0|1|2" > /sys/ccsys/ccpriv */

    /* 获取帧方向 */
    ul_ret = wal_cmd_get_u8_with_check_max(&pc_param, SCAN_RANDOM_MAX - 1, &rand_mac_addr_scan_switch);
    if (ul_ret != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_CFG, "{uapi_ccpriv_set_random_mac_addr_scan::get param error.}");
        return ul_ret;
    }

    l_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_RANDOM_MAC_ADDR_SCAN,
        (osal_u8 *)&rand_mac_addr_scan_switch, OAL_SIZEOF(rand_mac_addr_scan_switch));
    if (OAL_UNLIKELY(OAL_SUCC != l_ret)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_random_mac_addr_scan::return err code[%d]!}", l_ret);
        return (osal_u32)l_ret;
    }

    return OAL_SUCC;
}

#ifdef _PRE_WLAN_FEATURE_DFR
#define PLAT_DFR_CMD_WAIT_MS 100
osal_u32 wlan_pm_disable_check_wakeup(osal_s32 flag);
osal_void plat_dfr_trigger_panic(osal_void);
OAL_STATIC osal_u32 uapi_ccpirv_device_panic_recovery(oal_net_device_stru *net_dev, osal_s8 *param)
{
    wifi_printf("****device recovery****\r\n");
    plat_dfr_trigger_panic();
    return OAL_SUCC;
}
#endif

/*****************************************************************************
 功能描述  : 命令 移除或者恢复某个IE
 输入参数  : oal_net_device_stru *net_dev
             osal_s8 *pc_paramm
 输出参数  : 无
 返 回 值  : osal_u32

****************************************************************************/
OAL_STATIC osal_u32 uapi_ccpriv_remove_app_ie(oal_net_device_stru *net_dev, osal_s8 *pc_param)
{
    osal_s32                    l_ret;
    osal_u32                   ul_ret;
    osal_u32                   off_set;
    osal_s8                     ac_name[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    const osal_u8              remove_ie_len = 2;  /* 0/1 eid */
    osal_u8                    auc_value[WAL_MSG_WRITE_MAX_LEN];

    (osal_void)memset_s(&auc_value, OAL_SIZEOF(auc_value), 0, OAL_SIZEOF(auc_value));

    /***************************************************************************
                                抛事件到wal层处理
    ***************************************************************************/
    /* 获取移除的类型，类型暂只支持0/1 移除或者恢复 ccpriv "wlan0 remove_app_ie 0/1 eid" 0恢复该ie,1屏蔽该ie */
    ul_ret = wal_get_cmd_one_arg(pc_param, ac_name, OAL_SIZEOF(ac_name), &off_set);
    if (OAL_SUCC != ul_ret) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_remove_app_ie::wal_get_cmd_one_arg type return err_code %d!}",
                         ul_ret);
        return ul_ret;
    }
    auc_value[0] = (osal_u8)oal_atoi((const osal_s8 *)ac_name);

    /* 获取操作的EID */
    pc_param += off_set;
    ul_ret = wal_get_cmd_one_arg(pc_param, ac_name, OAL_SIZEOF(ac_name), &off_set);
    if (OAL_SUCC != ul_ret) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_remove_app_ie::wal_get_cmd_one_arg eid return err_code %d!}",
                         ul_ret);
        return ul_ret;
    }
    auc_value[1] = (osal_u8)oal_atoi((const osal_s8 *)ac_name);
    l_ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_REMOVE_APP_IE,
        (osal_u8 *)&auc_value, remove_ie_len);
    if (OAL_UNLIKELY(OAL_SUCC != l_ret)) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_remove_app_ie::return err code [%d]!}", l_ret);
        return (osal_u32)l_ret;
    }

    return OAL_SUCC;
}

OAL_STATIC osal_u32 wal_ccpriv_set_extend_ie_ext(oal_net_device_stru *net_dev, osal_s8 *param,
    app_ie_type_uint8 ie_index, osal_u8 ie_bitmap, osal_u32 ie_len)
{
    osal_u32 off_set = 0;
    osal_u32 ret;
    osal_s8 args[WAL_HIPRIV_CMD_NAME_MAX_LEN];
    oal_app_ie_stru extend_ie = {0};
    osal_s32 rst, i, temp;

    extend_ie.app_ie_type = ie_index;
    extend_ie.ie_type_bitmap = ie_bitmap;
    extend_ie.ie_len = ie_len;

    for (i = 0; i < ie_len; i++) {
        ret = wal_get_cmd_one_arg_digit(param, args, OAL_SIZEOF(args), &off_set, &temp);
        if (ret != OAL_SUCC) {
            oam_error_log1(0, OAM_SF_ANY,
                           "{wal_ccpriv_set_extend_ie_ext::rwal_get_cmd_one_arg_digit err [%d]!}", ret);
            return (osal_u32)ret;
        }
        if ((temp > 0xff) || (temp < 0)) {
            oam_error_log1(0, OAM_SF_ANY, "{wal_ccpriv_set_extend_ie_ext::ie[%d] out of range!!}", temp);
            return OAL_ERR_CODE_CONFIG_UNSUPPORT;
        }
        extend_ie.ie[i] = temp;
        param = param + off_set;
    }

    /***************************************************************************
        抛事件到wal层处理
    ***************************************************************************/
    rst = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_VENDOR_IE,
        (osal_u8 *)&extend_ie, OAL_SIZEOF(oal_app_ie_stru));
    if (rst != OAL_SUCC) {
        printk("func[%s] line[%d] rst[%d]\r\n", __func__, __LINE__, rst);
        oam_error_log1(0, OAM_SF_ANY, "{wal_ccpriv_set_extend_ie_ext:: return err code %d!}", rst);
        return rst;
    }
    return OAL_SUCC;
}

/*****************************************************************************
 功能描述  : 设置扩展字段
 修改历史      :
  1.日    期   : 2021年3月25日
    修改内容   : 新生成函数
*****************************************************************************/
OAL_STATIC osal_u32 uapi_ccpriv_set_extend_ie(oal_net_device_stru *net_dev, osal_s8 *param)
{
    app_ie_type_uint8 ie_index;
    osal_u8 ie_bitmap;
    osal_u32 off_set, ret, ie_len;
    osal_s8 args[WAL_HIPRIV_CMD_NAME_MAX_LEN];

    /* ccpriv “wlan0 set_extended_ie 1~4 0~7 ie_total_len IE_tag(221) IE_LEN(ie_total_len - 2) IE IE …… IE” */

    /* 获取第一个参数，支持扩展IE的index下标，1~4 */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::parse arg failed [%d]!}", ret);
        return ret;
    }
    if (args[0] < '1' || args[0] > '4') {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::extend ie_index [%c] is out of range!}", args[0]);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }
    ie_index = (app_ie_type_uint8)oal_atoi((const osal_s8 *)args) + OAL_APP_REASSOC_REQ_IE;
    param = param + off_set;

    /* 获取第二个参数，支持扩展IE的类型 bitmap，1(b) beacon 10(b) probe req 100(b) probe rsp 转换为10进制 0~7(dec) */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::parse arg failed [%d]!}", ret);
        return ret;
    }
    if (args[0] > '7' || args[0] < '0') {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::extend ie_bitmap [%c] is out of range!}", args[0]);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }
    ie_bitmap = (osal_u8)oal_atoi((const osal_s8 *)args);
    param = param + off_set;

    /* 获取第三个参数，IE字段的长度 */
    ret = wal_get_cmd_one_arg(param, args, OAL_SIZEOF(args), &off_set);
    if (ret != OAL_SUCC || (!oal_isdigit(args[0]))) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::parse arg failed [%d]!}", ret);
        return ret;
    }
    ie_len = (osal_u32)oal_atoi((const osal_s8 *)args);
    if (ie_len > WLAN_WPS_IE_MAX_SIZE || ie_len == 0) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_set_extend_ie::extend ie_len [%d] is out of range!}", ie_len);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }
    param = param + off_set;
    /* 获取完整IE payload，并发送消息 */
    ret = wal_ccpriv_set_extend_ie_ext(net_dev, param, ie_index, ie_bitmap, ie_len);

    return ret;
}

OSAL_STATIC osal_u32 uapi_ccpriv_set_app_ie_parse_cmd(oal_net_device_stru *net_dev, osal_s8 *pc_param,
    osal_u8 *buf, osal_s32 *len)
{
    osal_u8 i;
    osal_u32 off_set, ret;
    osal_s32 payload;
    osal_s8  ac_name[WAL_HIPRIV_CMD_NAME_MAX_LEN] = {0};

    ret = wal_get_cmd_one_arg(pc_param, ac_name, WAL_HIPRIV_CMD_NAME_MAX_LEN, &off_set);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie_parse_cmd::wal_get_cmd_one_arg ret err %d}", ret);
        return ret;
    }

    *len = (osal_s32)oal_atoi((const osal_s8 *)ac_name);
    if ((*len < 0) || ((*len != 0) && (*len != SET_APP_IE_CMD_PAYLOAD_LEN))) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie_parse_cmd:invalid len %d neither 0 nor 6}", *len);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }

    for (i = 0; i < *len; i++) {
        pc_param = pc_param + off_set;
        ret = wal_get_cmd_one_arg(pc_param, ac_name, WAL_HIPRIV_CMD_NAME_MAX_LEN, &off_set);
        if (ret != OAL_SUCC) {
            oam_warning_log2(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie_parse_cmd:payload[%d] ret err [%u]}", i, ret);
            return ret;
        }
        payload = (osal_s32)oal_atoi((const osal_s8 *)ac_name);
        /* payload 有效值校验 [0, 255] */
        if (payload < 0 || payload > 255) {
            oam_warning_log2(0, OAM_SF_CFG, "uapi_ccpriv_set_app_ie_parse_cmd:invalid payload[%d]:%d", i, payload);
            return OAL_ERR_CODE_CONFIG_UNSUPPORT;
        }
        buf[i] = (osal_u8)payload;
    }

    /* 命令仅支持vendor IE. 因此LEN 后面的 payload[0]必须是221 */
    if ((*len == SET_APP_IE_CMD_PAYLOAD_LEN) && (buf[0] != MAC_EID_VENDOR)) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie_parse_cmd::buf[0] = %d is not 221}", buf[0]);
        return OAL_ERR_CODE_CONFIG_UNSUPPORT;
    }

    /* 再解析一次,看看  payload实际长度是否超过len */
    pc_param = pc_param + off_set;
    ret = wal_get_cmd_one_arg(pc_param, ac_name, WAL_HIPRIV_CMD_NAME_MAX_LEN, &off_set);
    if (ret == OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie_parse_cmd::payload len > cmd_len[%d]}", *len);
        return OAL_ERR_CODE_INVALID_CONFIG;
    }

    return OAL_SUCC;
}

/***************************************************************************************************
 功能描述  : vendor specific IE管理帧上报功能的命令下发
 使用方法  : echo "wlan0 set_app_ie <LEN> <PAYLOAD[0]> <PAYLOAD[1]> ... <PAYLOAD[n]>" > /sys/ccsys/ccpriv
****************************************************************************************************/
OSAL_STATIC osal_u32 uapi_ccpriv_set_app_ie(oal_net_device_stru *net_dev, osal_s8 *pc_param)
{
    osal_u32 i, ret;
    osal_s32 len = 0;
    oal_app_ie_stru app_ie;
    osal_u8 buf[WAL_HIPRIV_CMD_NAME_MAX_LEN] = {0};

    /* 命令中所有字符有效性校验,必须是空格或数字 */
    for (i = 0; i < osal_strlen(pc_param); i++) {
        if (!((pc_param[i] == ' ') || (pc_param[i] >= '0' && pc_param[i] <= '9'))) {
            oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie::invalid char[%d] in cmd}", pc_param[i]);
            return OAL_ERR_CODE_INVALID_CONFIG;
        }
    }

    ret = uapi_ccpriv_set_app_ie_parse_cmd(net_dev, pc_param, (osal_u8 *)buf, &len);
    if (ret != OAL_SUCC) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie::parse cmd ret error[%d]}", ret);
        return ret;
    }

    memset_s(&app_ie, sizeof(oal_app_ie_stru), 0, sizeof(oal_app_ie_stru));
    app_ie.app_ie_type = OAL_APP_VENDOR_IE;
    app_ie.ie_len = len;
    if (memcpy_s(app_ie.ie, sizeof(app_ie.ie), buf, len) != EOK) {
        oam_warning_log0(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie::memcpy_s() failed}");
        return OAL_FAIL;
    }

    ret = (osal_u32)wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_SET_CUSTOMIZE_IE,
        (osal_u8 *)&app_ie, OAL_SIZEOF(app_ie));
    if (OAL_UNLIKELY(ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie::send msg failed[%d]!}", ret);
        return ret;
    }

    oam_warning_log1(0, OAM_SF_CFG, "{uapi_ccpriv_set_app_ie::set customize ie SUCC, len=%d}", app_ie.ie_len);
    return OAL_SUCC;
}

/*****************************************************************************
 功能描述  : 打印vap的所有参数信息
 输入参数  : net_dev : net_device
             pc_param    : 参数
 输出参数  : 无
 返 回 值  : 错误码

 修改历史      :
  1.日    期   : 2013年5月28日
    修改内容   : 新生成函数

*****************************************************************************/
OAL_STATIC osal_u32 uapi_ccpriv_vap_info_etc(oal_net_device_stru *net_dev, osal_s8 *pc_param)
{
    osal_s32 ret;
    osal_s32 value = 0;
    ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), WLAN_MSG_W2H_CFG_VAP_INFO,
        (osal_u8 *)&value, OAL_SIZEOF(value));
    if (OAL_UNLIKELY(ret != OAL_SUCC)) {
        oam_warning_log1(0, OAM_SF_ANY, "{uapi_ccpriv_vap_info_etc::return err code %d!}", ret);
        return (osal_u32)ret;
    }
    return OAL_SUCC;
}

#ifdef _PRE_WLAN_CFGID_DEBUG
/*****************************************************************************
 功能描述  : 打印vap的所有参数信息
 输入参数  : net_dev : net_device
             pc_param    : 参数
 输出参数  : 无
 返 回 值  : 错误码

 修改历史      :
  1.日    期   : 2013年5月28日
    修改内容   : 新生成函数

*****************************************************************************/
OAL_STATIC osal_u32  uapi_ccpriv_user_info(oal_net_device_stru *net_dev, osal_s8 *pc_param)
{
    hmac_vap_stru *hmac_vap = OAL_PTR_NULL;
    osal_s32 l_ret;
    osal_u16 user_idx = 0;
    mac_cfg_user_info_param_stru user_info;
    (osal_void)memset_s(&user_info, OAL_SIZEOF(user_info), 0, OAL_SIZEOF(user_info));

    hmac_vap = (hmac_vap_stru *)net_dev->ml_priv;
    l_ret = wal_get_user_by_mac(net_dev, pc_param, &user_idx);
    if (l_ret != OAL_SUCC) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_user_info::no such user!}\r\n");
        return OAL_FAIL;
    }
    user_info.user_idx = user_idx;
    l_ret = wal_sync_post2hmac_no_rsp(hmac_vap->vap_id, WLAN_MSG_W2H_CFG_USER_INFO,
        (osal_u8 *)&user_info, OAL_SIZEOF(user_info));
    if (OAL_UNLIKELY(l_ret != OAL_SUCC)) {
        oam_warning_log2(0, OAM_SF_ANY, "vap_id[%d] {uapi_ccpriv_user_info::return err code [%d]!}",
                         hmac_vap->vap_id, l_ret);
        return (osal_u32)l_ret;
    }

    return OAL_SUCC;
}
#endif

static OAL_CONST wal_ccpriv_cmd_entry_stru g_cmd_debug[] = {
#ifdef _PRE_WLAN_CFGID_DEBUG
#ifdef _PRE_WLAN_SMOOTH_PHASE
    {"set_smooth_phase_en",   uapi_ccpriv_set_smooth_phase_en},
#endif
    {"set_aging_time",          uapi_ccpriv_set_ap_user_aging_time}, /* 设置keepalive老化时间 */
#if defined(_PRE_MULTI_CORE_MODE_OFFLOAD_DMAC) && defined(_PRE_MULTI_CORE_MODE) \
        && (_PRE_MULTI_CORE_MODE_OFFLOAD_DMAC == _PRE_MULTI_CORE_MODE)
    /* wfa使用，固定指定AC的aifsn值, sh ccpriv.sh "Featureid0 aifsn_cfg 0|1(恢复|配置) 0|1|2|3(be-vo) val" */
    {"aifsn_cfg",               uapi_ccpriv_aifsn_cfg},
    /* wfa使用，固定指定AC的cwmaxmin值, sh ccpriv.sh "Featureid0 cw_cfg 0|1(恢复|配置) 0|1|2|3(be-vo) val" */
    {"cw_cfg",                  uapi_ccpriv_cw_cfg},
#endif
    /* 设置删除BA会话的配置命令: ccpriv "vap0 delba_req xx xx xx xx xx xx(mac地址) tidno direction" 该命令针对某一个VAP */
    {"delba_req",               uapi_ccpriv_delba_req},
    {"random_mac_oui",          uapi_ccpriv_send_random_mac_oui},   /* 随机mac扫描开关 random_mac_oui */
    /* 动态开启或者关闭wmm ccpriv "vap0 wmm_switch 0|1"(0不使能，1使能) */
    {"wmm_switch",              uapi_ccpriv_wmm_switch},
    {"multi_bssid_enable", uapi_ccpriv_multi_bssid_enable},
    {"dhcp_debug",              uapi_ccpriv_dhcp_debug},
    {"set_ru", uapi_ccpriv_set_ru_allocation}, /* 设置ru allocation值，常发需求 */
    /* 向目标STA/AP发送数据帧: ccpriv "vap0 packet_xmit (tid_no) (报文个数) (报文长度) (RA MAC)" */
    {"packet_xmit",             uapi_ccpriv_packet_xmit},
    /* 开启或关闭ampdu发送功能 ccpriv "vap0 ampdu_tx_on 0\1" */
    {"ampdu_tx_on",             uapi_ccpriv_ampdu_tx_on},
#ifdef _PRE_WLAN_FEATURE_11AX
    {"set_11ax_softap_para", uapi_ccpriv_set_11ax_softap_para},
    /* 设置时空流，单双用户，及使用的Ng, 命令为: echo "wlan0 sts_sung_mung [sts] [sung] [mung]" > /sys/ccsys/ccpriv" */
    {"sts_sung_mung",             uapi_ccpriv_set_sts_sung_mung},
#endif
    {"kick_user",               uapi_ccpriv_kick_user},             /* 手工删除user配置 */
    /* 设置20/40共存使能: ccpriv "vap0 2040_coexistence 0|1" 0表示20/40MHz共存使能，1表示20/40MHz共存不使能 */
    {"2040_coexistence",        uapi_ccpriv_set_2040_coext_support},
    {"set_keepalive_mode",      uapi_ccpriv_set_keepalive_mode},
    {"common_debug",            uapi_ccpriv_common_debug},
    {"ampdu_amsdu",             uapi_ccpriv_set_ampdu_amsdu},
    {"rssi_limit",      uapi_ccpriv_rssi_limit},         /* rssi门限开关和阈值 */
    /* 设置建立BA会话的配置命令:ccpriv
     * "vap0 addba_req xx xx xx xx xx xx(mac地址) tidno ba_policy buffsize timeout" 该命令针对某一个VAP */
    {"addba_req",               uapi_ccpriv_addba_req},
    /* 设置beacon帧发送策略配置命令: ccpriv "vap0 beacon_chain_switch 0/1"
     * 目前采取的是单通道模式(使用通道0)，0表示关闭双路轮流发送，1表示开启，该命令针对某一个VAP */
    {"beacon_chain_switch",     uapi_ccpriv_beacon_chain_switch},
    {"get_nv_power",            uapi_ccpriv_get_nvram_power},       /* 打印定制化功率 */
    {"set_scan_param",          uapi_ccpriv_set_scan_param},
    {"set_sleep",               uapi_ccpriv_set_sleep},              /* 设置允许睡眠 'wlan0 set_sleep 0/1 */
    {"userinfo",                uapi_ccpriv_user_info},
#ifdef _PRE_WLAN_FEATURE_11K
    {"send_radio_meas_req",     uapi_ccpriv_send_radio_meas_req},   /* radio measurement request */
    {"send_radio_meas_rpt",     uapi_ccpriv_send_radio_meas_rpt},   /* radio measurement report */
#endif
#endif /* end of _PRE_WLAN_CFGID_DEBUG */
    /* 下方函数对wifi ko的依赖没有被debug宏包裹 */
    /* 打印指定mac地址user的所有参数信息: ccpriv "vap0 userinfo XX XX XX XX XX XX(16进制oal_strtohex)" */
#ifdef _PRE_WLAN_FEATURE_ALWAYS_TX
    {"get_tx_fast_result",      uapi_ccpriv_get_fast_result},           /* 获取常发结果： */
    {"reset_tx_fast_result",    uapi_ccpriv_reset_fast_result},         /* 重置常发结果： */
#endif
#ifdef _PRE_WLAN_RF_CALI_DEBUG
    /* 单音测试 */
    {"tone_test",               uapi_ccpriv_signle_tone},
    {"txdc_step",               uapi_ccpriv_txdc_step},
#endif
#ifdef _PRE_WLAN_FEATURE_PK_MODE
    {"pk_mode_th_set",          uapi_ccpriv_pk_mode_th_reset},   /* 重设pk模式阈值 */
#endif
    /* echo "wlan0 cali [cali_type] [chnl] [band] [bw] [freq]" > /sys/ccsys/ccpriv" */
    {"cali",                    uapi_ccpriv_get_cali_info_dump},
    {"cali_debug",              uapi_ccpriv_fe_cali_debug},         /* 前端校准调试命令 */
    {"get_channel_list",        uapi_ccpriv_get_channel_list},      /* 读取当前管制域信息 */
    {"pkt_debug",               uapi_ccpriv_pkt_debug},
    {"thruput_test",            uapi_ccpriv_set_thruput_test},
    {"log_debug",               uapi_ccpriv_log_debug},
    {"log_limit",               uapi_ccpriv_log_limit},
    {"efuse_read",              uapi_ccpriv_efuse_read},
    {"set_log_level",           uapi_ccpriv_set_log_level},         /* DFX:设置日志等级 */
    {"sdp_start",               uapi_ccpriv_sdp_test},              /* SDP发送私有帧 */
    {"sdp_start_subscribe_svr", uapi_ccpriv_sdp_start_subscribe_svr},
    {"sdp_cancel_subscribe_svr", uapi_ccpriv_sdp_cancel_subscribe_svr},
#ifdef _PRE_WLAN_FEATURE_P2P
    {"set_p2p_mode",            uapi_ccpriv_set_p2p_mode},          /* 设置P2P的协议模式和带宽，默认不设置为11ax+20M */
    {"get_p2p_mode",            uapi_ccpriv_get_p2p_mode},          /* 获取P2P的连接信道，协议模式和带宽 */
#endif
    {"random_mac_addr_scan",    uapi_ccpriv_set_random_mac_addr_scan},
#ifdef _PRE_WLAN_FEATURE_DFR
    {"device_panic_recovery",   uapi_ccpirv_device_panic_recovery},
#endif
    {"remove_app_ie",           uapi_ccpriv_remove_app_ie},         /* 通过eid移除用户态下发的某个IE */
    {"set_extended_ie",         uapi_ccpriv_set_extend_ie},
    {"set_app_ie",              uapi_ccpriv_set_app_ie},
    {"info",                    uapi_ccpriv_vap_info_etc}, /* 打印vap的所有参数信息: ccpriv "vap0 info" */
#ifdef _PRE_WLAN_FEATURE_M2S
    /* mimo和siso切换: ccpriv "wlan0 set_m2s_switch  0/1/2/3/4/5...(参数查询/配置模式/resv/软切换或硬切换测试模式) */
    {"set_m2s_switch",           uapi_ccpriv_set_m2s_switch},
#endif
#ifdef _PRE_WLAN_FEATURE_WOW_OFFLOAD
    {"show_dhcpoffload_info",   uapi_ccpriv_show_dhcpoffload_info},
    /* 设置WOW_OFFLOAD模块是否打印或者清除收发包信息统计信息,0表示打印，1表示清空 "WLAN0 clear_wow_offload_info 0/1" */
    {"clear_wow_offload_info", uapi_ccpriv_clear_wow_offload_info},
#endif
#ifdef _PRE_WLAN_FEATURE_OPMODE_NOTIFY
    /* 设置VAP工作模式通知: ccpriv "vap0 set_opmode_notify 0/1"  0-不支持; 1-支持 */
    {"set_opmode_notify", uapi_ccpriv_set_opmode_notify},
#endif
#ifdef _PRE_WLAN_FEATURE_FTM
    /* ccpriv.sh "wlan0 ftm_debug ----------------------------------------------- */
    /* ---------- enable_ftm_initiator [0|1] */
    /* ---------- send_iftmr channel[] burst[0|1] ftms_per_burst[n] measure_req[0|1]
                  asap[0|1] bssid[xx:xx:xx:xx:xx:xx] */
    /* ---------- enable [0|1] */
    /* ---------- send_ftm bssid[xx:xx:xx:xx:xx:xx] */
    /* ---------- enable_ftm_resp [0|1] */
    /* ---------- set_ftm_m2s is_mimo[] tx_chain_selection[] */
    {"ftm_debug",              uapi_ccpriv_ftm},
#endif
#ifdef _PRE_WLAN_FEATURE_WUR_TX
    {"wur_send_setup", uapi_ccpriv_wur_send_setup}, /* 发送WUR Mode Setup帧 */
    {"wur_send_teardown", uapi_ccpriv_wur_send_teardown}, /* 发送WUR Mode Teardown帧 */
    {"wur_enable_option", uapi_ccpriv_wur_enable_option}, /* WUR使能开关 */
#endif
#ifdef _PRE_WLAN_FEATURE_SINGLE_PROXYSTA
    {"single_proxysta_debug",   uapi_ccpriv_single_proxysta_debug},
#endif
#ifdef _PRE_WLAN_FEATURE_WFA_SUPPORT
    {"sigma_traffic", uapi_ccpriv_sigma_traffic}, /* 开启驱动流量统计1-开启,0-关闭 */
    {"sigma_add_stream", uapi_ccpriv_sigma_add_stream}, /* 添加rx流接收端口号 */
#endif
#ifdef _PRE_WLAN_FEATURE_SMPS
    /* 配置device的smps模式 'wlan0 smps_mode      1/2/3' static/dynamic/disable */
    {"smps_mode",              uapi_ccpriv_set_smps_mode},
#endif
#ifdef _PRE_WLAN_DFT_STAT
    /* echo "wlan0 get_vap_stat [clr]" > /sys/ccsys/ccpriv" */
    {"get_vap_stat",       uapi_ccpriv_get_vap_stat},       /* 查询VAP的统计信息 */
    {"get_vap_aggre_info",        uapi_ccpriv_get_vap_aggre_info}, /* 查询vap实时聚合信息 */
    {"get_hw_stat_info",        uapi_ccpriv_get_hw_stat}, /* 查询hw实时状况信息 */
    {"enable_hw_stat_info",     uapi_ccpriv_hw_stat_enable}, /* 使能是否查询hw收发包信息 */
    {"get_vap_stat_info",        uapi_ccpriv_get_vap_stat_new}, /* 查询收发包的状况信息 */
    {"enable_vap_stat_info",     uapi_ccpriv_vap_stat_enable}, /* 使能收发包的能力 */
#endif
};

static const wal_debug_cmd_one_int_args g_debug_one_int_args[] = {
    {"tx_dscr_debug_on", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2D_C_CFG_SET_TX_DSCR_DEBUG},
    {"tx_pkt_trace", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2H_C_CFG_SET_TX_DATA_TYPE_DEBUG},
    {"stats_dump", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2H_C_CFG_STATS_DUMP},
    {"frw_dump", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2D_C_CFG_FRW_DUMP},
    {"mac_dump", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2H_C_CFG_MAC_DUMP},
    {"phy_dump", CCPRIV_SWITCH_OFF, CCPRIV_SWITCH_ON, WLAN_MSG_W2H_C_CFG_PHY_DUMP},
};

osal_u32 uapi_ccpriv_debug_set_one_arg_s32(oal_net_device_stru *net_dev, osal_s8 *param, const osal_char *cmd)
{
    osal_s32 ret, value;
    osal_u32 id;
    osal_u32 array_size = (osal_u32)uapi_array_size(g_debug_one_int_args);
    const wal_debug_cmd_one_int_args *item = OSAL_NULL;

    for (id = 0; id < array_size; id++) {
        if (osal_strcmp(g_debug_one_int_args[id].cmd_name, cmd) == 0) {
            item = &(g_debug_one_int_args[id]);
            break;
        }
    }
    if (item == OSAL_NULL) {
        oam_warning_log0(0, OAM_SF_ANY, "{uapi_ccpriv_debug_set_one_arg_s32::cmd not found.}");
        return OAL_ERR_CODE_CCPRIV_CMD_NOT_FOUND;
    }
    ret = wal_cmd_get_digit_with_range(&param, item->min, item->max, &value);
    if (ret != OAL_SUCC) {
        oam_warning_log2(0, OAM_SF_CFG, "{uapi_ccpriv_debug_set_one_arg_s32::msgid[%d] check para error[%d].}",
            item->msg_id, ret);
        return (osal_u32)ret;
    }
    if (item->msg_id < WLAN_MSG_W2D_C_END) {
        ret = wal_sync_send2device_no_rsp(wal_util_get_vap_id(net_dev), item->msg_id, (osal_u8 *)&value, sizeof(value));
    } else {
        ret = wal_sync_post2hmac_no_rsp(wal_util_get_vap_id(net_dev), item->msg_id, (osal_u8 *)&value, sizeof(value));
    }
    if (ret != OAL_SUCC) {
        oam_warning_log2(0, OAM_SF_ANY, "{uapi_ccpriv_debug_set_one_arg_s32::msgid[%d] send msg error[%d]!}",
            item->msg_id, ret);
        return (osal_u32)ret;
    }
    wifi_printf("OK, value[%d]\r\n", value);
    return OAL_SUCC;
}

osal_u32 wal_ccpriv_debug_cmd(const osal_s8 *cmd_name, oal_net_device_stru *net_dev, osal_s8 *param)
{
    osal_u32 cmd_idx;

    for (cmd_idx = 0; cmd_idx < OAL_ARRAY_SIZE(g_cmd_debug); cmd_idx++) {
        if (osal_strcmp((const osal_s8 *)g_cmd_debug[cmd_idx].cmd_name, cmd_name) == 0) {
            oam_warning_log0(0, OAM_SF_ANY, "{wal_ccpriv_debug_cmd::find cmd in debug list.}");
            wifi_printf("wal_ccpriv_debug_cmd::find cmd in debug list.\r\n");
            return g_cmd_debug[cmd_idx].func(net_dev, param);
        }
    }

    /* 执行单个int类型入参命令通用处理函数 */
    return uapi_ccpriv_debug_set_one_arg_s32(net_dev, param, cmd_name);
}

osal_u32 wal_ccpriv_set_alg_debug_flag(osal_u8 flag)
{
    osal_u32 ret;
    ret = (osal_u32)wal_sync_post2hmac_no_rsp(0, WLAN_MSG_W2H_CFG_ALG_CFG, &flag, OAL_SIZEOF(flag));
    if (OAL_UNLIKELY(ret != OAL_SUCC)) {
        oam_warning_log2(0, OAM_SF_ANY, "{wal_ccpriv_set_alg_debug_flag::errcode [%d], flag is [%d]!}", ret, flag);
        return ret;
    }

    return OAL_SUCC;
}

static osal_s32 wal_ccpriv_debug_init(osal_void)
{
    wal_register_debug_cmd(wal_ccpriv_debug_cmd);
    wifi_printf("wifi debug ko init ok\r\n");

    /* 加载后向wifi_alg发送一个debug注册成功的标志 */
    wal_ccpriv_set_alg_debug_flag(OAL_TRUE);
    return OAL_SUCC;
}

static osal_void wal_ccpriv_debug_exit(osal_void)
{
    /* 卸载后向wifi_alg发送一个debug去注册成功的标志 */
    wal_ccpriv_set_alg_debug_flag(OAL_FALSE);
    wal_unregister_debug_cmd();
    return;
}

oal_module_init(wal_ccpriv_debug_init);
oal_module_exit(wal_ccpriv_debug_exit);

oal_module_license("GPL");

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
