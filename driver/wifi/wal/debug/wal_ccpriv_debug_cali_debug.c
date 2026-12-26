/*
 * Copyright (c) CompanyNameMagicTag 2022-2023. All rights reserved.
 * Description: wal ccpriv debug for fe cali.
 */
#include "wal_ccpriv_debug_cali_debug.h"
#include "cali_debug_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
// 校准类型 与 FE_CALI_DEBUG_CALI_TYPE_* 对应
osal_char *cali_debug_cali_type[FE_CALI_DEBUG_CALI_TYPE_BUTT] = {
    "tx_dc",
    "rx_dc",
    "tx_pwr",
    "tx_iq",
    "rx_iq",
    "rc"
};

osal_u32 uapi_ccpriv_fe_cali_debug_param(osal_s8 *param, osal_u8 *cmd_data,
    osal_u16 cmd_data_max_len, osal_u16 *cmd_data_len)
{
    osal_u8 cali_type_num = 0;
    osal_u8 index;
    fe_cali_debug_cmd_param_stru *cmd_param = (fe_cali_debug_cmd_param_stru *)cmd_data;
    osal_u8 cmd_param_len = OAL_SIZEOF(fe_cali_debug_cmd_param_stru);
    const osal_char delim[] = " ";
    osal_char *str = OAL_PTR_NULL;
    osal_char *context = OAL_PTR_NULL;
/*
    wlan0 cali_debug cali_type function value0 value1 … valuen
    cali_debug 命令头
    cali_type 校准类型，按需添加类型字符串
        tx_dc  rx_dc  tx_pwr  tx_iq  rx_iq  rc
    function 执行功能，校准内部自行定义枚举，如配置通路，执行校准，修改补偿值等
    value 命令可用的参数，按需添加，解析命令时获取参数数值和参数个数
*/
    if (cmd_data == OSAL_NULL || cmd_data_len == OSAL_NULL || cmd_data_max_len < cmd_param_len) {
        oam_error_log0(0, OAM_SF_ANY, "uapi_ccpriv_fe_cali_debug input param error!");
        return OAL_FAIL;
    }

    /* 参数1:校准类型 */
    str = strtok_s(param, delim, &context);
    if (str == OAL_PTR_NULL) {
        oam_error_log0(0, OAM_SF_ANY, "{uapi_ccpriv_fe_cali_debug::get cali type error!}");
        return OAL_FAIL;
    }
    cali_type_num = sizeof(cali_debug_cali_type) / sizeof(osal_char *);
    for (index = 0; index < cali_type_num; index++) {
        if (strcmp(str, cali_debug_cali_type[index]) == 0) {
            cmd_param->cali_type = index;
            break;
        }
    }
    if (index >= FE_CALI_DEBUG_CALI_TYPE_BUTT) {
        oam_error_log2(0, OAM_SF_ANY, "cali type wrong, index:%d/%d.", index, FE_CALI_DEBUG_CALI_TYPE_BUTT);
        return OAL_FAIL;
    }
    /* 参数2:执行功能 */
    str = strtok_s(OAL_PTR_NULL, delim, &context);
    if (str == OAL_PTR_NULL) {
        oam_error_log0(0, OAM_SF_ANY, "{uapi_ccpriv_fe_cali_debug::get cali function error!}");
        return OAL_FAIL;
    }
    cmd_param->cali_func_idx = oal_atoi(str);
    /* 参数3:功能参数 */
    str = strtok_s(OAL_PTR_NULL, delim, &context);
    index = 0;
    while (str != OAL_PTR_NULL && index < FE_CALI_DEBUG_CMD_PARAM_NUM_MAX_LEN) {
        cmd_param->cali_param[index++] = oal_atoi(str);
        str = strtok_s(OAL_PTR_NULL, delim, &context);
    }
    cmd_param->cali_param_num = index;
    oam_info_log4(0, OAM_SF_ANY, "cali param type:%d function:%d paramnum:%d_%d\n",
        cmd_param->cali_type, cmd_param->cali_func_idx, cmd_param->cali_param_num, cmd_param->cali_param[0]);
    *cmd_data_len = cmd_param_len;
    return OAL_SUCC;
}
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
