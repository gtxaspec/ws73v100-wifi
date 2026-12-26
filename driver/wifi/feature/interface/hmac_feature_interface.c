/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: hmac feature
 * Create: 2023-2-17
 */

#include "hmac_feature_interface.h"
#include "hmac_main.h"
#include "oal_ext_if.h"
#include "oam_struct.h"
#include "oam_ext_if.h"
#include "frw_ext_if.h"
#include "mac_device_ext.h"
#include "mac_resource_ext.h"
#include "mac_regdomain.h"
#include "dmac_ext_if_hcm.h"
#include "hmac_fsm.h"
#include "hmac_vap.h"
#include "hmac_tx_amsdu.h"
#include "hmac_rx_data.h"
#include "hmac_11i.h"
#include "hmac_mgmt_classifier.h"
#include "hmac_chan_mgmt.h"
#include "hmac_dfs.h"
#include "hmac_m2u.h"
#include "hmac_sdp.h"
#include "hmac_data_acq.h"
#include "hmac_rx_filter.h"
#include "hmac_config.h"
#include "hmac_resource.h"
#include "hmac_device.h"
#include "hmac_scan.h"
#include "hmac_dfx.h"
#include "frw_hmac.h"
#include "soc_osal.h"
#if defined(_PRE_PRODUCT_ID_HOST)
#include "hmac_cali_mgmt.h"
#endif
#ifdef _PRE_CONFIG_CONN_EXT_SYSFS_SUPPORT
#ifndef WIFI_LITE_EXTREME
#include "oal_kernel_file.h"
#endif
#endif
#if defined(_PRE_PRODUCT_ID_HOST)
#include "hcc_host_if.h"
#endif
#include "oal_netbuf_ext.h"
#include "hmac_device.h"
#include "hmac_vap.h"
#include "hmac_resource.h"
#include "hmac_mgmt_classifier.h"
#include "plat_pm_wlan.h"
#include "hmac_wow.h"
#include "hmac_dhcp_offload.h"
#include "hmac_arp_offload.h"
#include "hmac_rekey_offload.h"
#ifdef _PRE_WLAN_FEATURE_FTM
#include "hmac_ftm.h"
#endif
#include "diag_log_common.h"
#include "common_dft.h"
#include "hmac_config.h"
#include "alg_main.h"
#include "hmac_auto_adjust_freq.h"
#include "wlan_msg.h"
#include "hmac_rx_data_event.h"
 
#include "hmac_mgmt_classifier.h"
#include "hmac_mgmt_sta.h"
#include "hmac_beacon.h"
#include "hmac_chan_mgmt.h"
#include "hmac_btcoex.h"
#include "hmac_btcoex_ba.h"
#ifdef _PRE_WLAN_FEATURE_P2P
#include "hmac_p2p.h"
#endif
#ifdef _PRE_WLAN_FEATURE_SCHEDULE
#include "alg_schedule_if.h"
#endif
#ifdef _PRE_WLAN_FEATURE_WUR_TX
#include "hmac_wur_ap.h"
#endif
 
#ifdef _PRE_WLAN_FEATURE_DFS
#include "hmac_dfs.h"
#endif
#include "hmac_single_proxysta.h"
#include "hmac_sample_daq.h"
#ifdef _PRE_WLAN_FEATURE_DAQ
#include "hmac_sample_daq_phy.h"
#include "diag_sample_data.h"
#endif
#include "hmac_psm_ap.h"
#include "hmac_psm_sta.h"
#include "hmac_alg_notify.h"
#include "hmac_alg_config.h"
#include "frw_util_notifier.h"
#include "hmac_sr_sta.h"
#include "hmac_hook.h"
#include "msg_blockack_rom.h"
#include "hmac_csa_ap.h"
#include "hmac_csa_sta.h"
#include "hmac_apf.h"
#include "hmac_slp.h"
#include "hmac_latency_stat.h"
#include "hmac_frag.h"
#include "hmac_bsrp_nfrp.h"
#include "hmac_mbo.h"
#include "hmac_11k.h"
#include "hmac_ccpriv.h"
#include "hmac_wps.h"
#include "hmac_csi.h"
#include "hmac_blacklist.h"
#include "hmac_wapi.h"
#include "hmac_radar_sensor.h"
#include "hmac_promisc.h"
#include "hmac_roam_if.h"
#include "hmac_wmm.h"
#include "hmac_11v.h"
#include "hmac_sta_pm.h"
#include "hmac_uapsd_sta.h"
#include "hmac_ant_sel.h"
#include "hmac_psd.h"
#include "hmac_11r.h"
#include "hmac_twt.h"
#include "hmac_dnb_sta.h"
#include "hmac_uapsd.h"
#include "hmac_achba.h"
#include "hmac_mfg.h"
#include "hmac_al_tx_rx.h"
#include "hmac_tcp_opt.h"
#ifdef _PRE_WLAN_FEATURE_20_40_80_COEXIST
#include "hmac_obss_sta.h"
#include "hmac_obss_ap.h"
#endif
#include "hmac_net_diagnosis.h"
#include "hmac_forward_layer.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

osal_void *g_feature_fhook_tb[HMAC_FHOOK_INDEX_BUTT];

osal_void hmac_feature_hook_register(hmac_fhook_index_enum fhook_idx, osal_void *fun)
{
    if (osal_unlikely(fhook_idx >= HMAC_FHOOK_INDEX_BUTT)) {
        return;
    }

    g_feature_fhook_tb[fhook_idx] = fun;
}

osal_void hmac_feature_hook_unregister(hmac_fhook_index_enum fhook_idx)
{
    if (osal_unlikely(fhook_idx >= HMAC_FHOOK_INDEX_BUTT)) {
        return;
    }

    g_feature_fhook_tb[fhook_idx] = OSAL_NULL;
}

WIFI_HMAC_TCM_TEXT WIFI_TCM_TEXT osal_void *hmac_get_feature_fhook(hmac_fhook_index_enum fhook_idx)
{
    if (osal_unlikely(fhook_idx >= HMAC_FHOOK_INDEX_BUTT)) {
        return OSAL_NULL;
    }
    return g_feature_fhook_tb[fhook_idx];
}

WIFI_TCM_TEXT osal_u8 hmac_vap_id_param_check(osal_u8 vap_id)
{
    if (osal_unlikely(vap_id == 0 || vap_id >= WLAN_VAP_MAX_NUM_PER_DEVICE_LIMIT)) {
        return OSAL_FALSE;
    }
    return OSAL_TRUE;
}

osal_u8 hmac_vap_mode_param_check(const hmac_vap_stru *hmac_vap)
{
    if (osal_unlikely(hmac_vap == OSAL_NULL || hmac_vap_id_param_check(hmac_vap->vap_id) == OSAL_FALSE || \
        hmac_vap->vap_mode == WLAN_VAP_MODE_CONFIG)) {
        return OSAL_FALSE;
    }
    return OSAL_TRUE;
}

osal_u8 hmac_user_assoc_id_param_check(osal_u16 assoc_id)
{
    if (osal_unlikely(assoc_id >= WLAN_USER_MAX_USER_LIMIT)) {
        return OSAL_FALSE;
    }
    return OSAL_TRUE;
}

osal_u32 hmac_alg_config_init(osal_void);
osal_u32 hmac_sta_sr_init(osal_void);
osal_u32 hmac_single_proxysta_init(osal_void);
osal_u32 hmac_csa_sta_init(osal_void);
osal_u32 hmac_csa_ap_init(osal_void);
osal_u32 hmac_sdp_msg_init(osal_void);
osal_u32 hmac_m2u_init(osal_void);
osal_u32 hmac_apf_init(osal_void);
osal_u32 hmac_slp_init(osal_void);
osal_u32 hmac_radar_sensor_init(osal_void);
osal_u32 hmac_latency_stat_init(osal_void);
osal_u32 hmac_frag_init(osal_void);
osal_u32 hmac_auto_adjust_freq_init(osal_void);
osal_u32 hmac_wapi_init(osal_void);
osal_u32 hmac_bsrp_nfrp_init(osal_void);
osal_u32 hmac_btcoex_init(osal_void);
osal_u32 hmac_mbo_sta_init(osal_void);
osal_u32 hmac_11k_init(osal_void);
osal_u32 hmac_tx_amsdu_init(osal_void);
osal_u32 hmac_wow_init(osal_void);
osal_u32 hmac_dhcp_offload_init(osal_void);
osal_u32 hmac_arp_offload_init(osal_void);
osal_u32 hmac_rekey_offload_init(osal_void);
osal_u32 hmac_csi_init(osal_void);
osal_u32 hmac_blacklist_register_init(osal_void);
osal_u32 hmac_dfx_init(osal_void);
osal_u32 hmac_promis_init(osal_void);
osal_u32 hmac_wps_init(osal_void);
osal_u32 hmac_roam_sta_init(osal_void);
osal_u32 hmac_11v_init(osal_void);
osal_u32 hmac_sta_pm_init(osal_void);
osal_u32 hmac_uapsd_sta_init(osal_void);
osal_u32 hmac_psd_init(osal_void);
osal_u32 hmac_ant_sel_init(osal_void);
osal_u32 hmac_11r_init(osal_void);
osal_u32 hmac_sta_dnb_init(osal_void);
osal_u32 hmac_twt_sta_init(osal_void);
osal_u32 hmac_uapsd_ap_init(osal_void);
osal_u32 hmac_achba_init(osal_void);
osal_u32 hmac_mfg_init(osal_void);
osal_u32 hmac_sample_daq_init(osal_void);
osal_u32 hmac_tcp_opt_init(osal_void);
osal_u32 hmac_sta_obss_init(osal_void);
osal_u32 hmac_ap_obss_init(osal_void);
osal_void hmac_ccpriv_deinit(osal_void);
osal_void hmac_wmm_deinit(osal_void);
osal_void hmac_alg_config_deinit(osal_void);
osal_void hmac_sta_sr_deinit(osal_void);
osal_void hmac_single_proxysta_deinit(osal_void);
osal_void hmac_csa_sta_deinit(osal_void);
osal_void hmac_csa_ap_deinit(osal_void);
osal_void hmac_sdp_msg_deinit(osal_void);
osal_void hmac_m2u_deinit(osal_void);
osal_void hmac_apf_deinit(osal_void);
osal_void hmac_slp_deinit(osal_void);
osal_void hmac_radar_sensor_deinit(osal_void);
osal_void hmac_latency_stat_deinit(osal_void);
osal_void hmac_frag_deinit(osal_void);
osal_void hmac_auto_adjust_freq_deinit(osal_void);
osal_void hmac_wapi_deinit(osal_void);
osal_void hmac_bsrp_nfrp_deinit(osal_void);
osal_void hmac_btcoex_deinit(osal_void);
osal_void hmac_mbo_sta_deinit(osal_void);
osal_void hmac_11k_deinit(osal_void);
osal_void hmac_tx_amsdu_deinit(osal_void);
osal_void hmac_wow_deinit(osal_void);
osal_void hmac_dhcp_offload_deinit(osal_void);
osal_void hmac_arp_offload_deinit(osal_void);
osal_void hmac_rekey_offload_deinit(osal_void);
osal_void hmac_csi_deinit(osal_void);
osal_void hmac_blacklist_register_deinit(osal_void);
osal_void hmac_dfx_deinit(osal_void);
osal_void hmac_promis_deinit(osal_void);
osal_void hmac_wps_deinit(osal_void);
osal_void hmac_roam_sta_deinit(osal_void);
osal_void hmac_11v_deinit(osal_void);
osal_void hmac_sta_pm_deinit(osal_void);
osal_void hmac_psd_deinit(osal_void);
osal_void hmac_uapsd_sta_deinit(osal_void);
osal_void hmac_ant_sel_deinit(osal_void);
osal_void hmac_11r_deinit(osal_void);
osal_void hmac_sta_dnb_deinit(osal_void);
osal_void hmac_twt_sta_deinit(osal_void);
osal_void hmac_uapsd_ap_deinit(osal_void);
osal_void hmac_achba_deinit(osal_void);
osal_void hmac_mfg_deinit(osal_void);
osal_void hmac_sample_daq_deinit(osal_void);
osal_void hmac_tcp_opt_deinit(osal_void);
osal_void hmac_sta_obss_deinit(osal_void);
osal_void hmac_ap_obss_deinit(osal_void);
 
  /* 后续需要各个模块自己注册初始化函数 */
osal_void frw_wifi_module_exit(osal_void)
{
    osal_u32 i = 0;
 
#ifdef CONTROLLER_CUSTOMIZATION
    frw_wifi_module_func_exit module_exit_func[] = {
        hmac_ccpriv_deinit,        hmac_wmm_deinit,             hmac_alg_config_deinit,
        hmac_sta_sr_deinit,        hmac_single_proxysta_deinit, hmac_csa_sta_deinit,
        hmac_csa_ap_deinit,        hmac_sdp_msg_deinit,         hmac_m2u_deinit,
        hmac_apf_deinit,           hmac_slp_deinit,             hmac_11v_deinit,
        hmac_latency_stat_deinit,  hmac_11r_deinit,             hmac_auto_adjust_freq_deinit,
        hmac_bsrp_nfrp_deinit,     hmac_frag_deinit,
        hmac_mbo_sta_deinit,       hmac_11k_deinit,             hmac_tx_amsdu_deinit,
        hmac_wow_deinit,           hmac_dhcp_offload_deinit,    hmac_arp_offload_deinit,
        hmac_rekey_offload_deinit, hmac_csi_deinit,             hmac_blacklist_register_deinit,
        hmac_dfx_deinit,           hmac_promis_deinit,          hmac_wps_deinit,
        hmac_roam_sta_deinit,      hmac_sta_pm_deinit,
        hmac_psd_deinit,           hmac_uapsd_sta_deinit,       hmac_ant_sel_deinit,
        hmac_sta_dnb_deinit,       hmac_twt_sta_deinit,
        hmac_uapsd_ap_deinit,      hmac_mfg_deinit,
        hmac_sample_daq_deinit,    hmac_tcp_opt_deinit,         hmac_sta_obss_deinit,
        hmac_btcoex_deinit,
    };
#elif defined(_PRE_WLAN_FEATURE_WS73)
    frw_wifi_module_func_exit module_exit_func[] = {
        hmac_wmm_deinit,
#ifdef _PRE_WLAN_SUPPORT_CCPRIV_CMD
        hmac_alg_config_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_SR
        hmac_sta_sr_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_SINGLE_PROXYSTA
        hmac_single_proxysta_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_CSA
        hmac_csa_sta_deinit,
        hmac_csa_ap_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_SDP
        hmac_sdp_msg_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_M2U
        hmac_m2u_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_APF
        hmac_apf_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_SLP
        hmac_slp_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_RADAR_SENSOR
        hmac_radar_sensor_deinit,
#endif
#ifdef _PRE_WLAN_LATENCY_STAT
        hmac_latency_stat_deinit,
#endif
        hmac_frag_deinit,
#ifdef _PRE_WLAN_FEATURE_AUTO_ADJUST_FREQ
        hmac_auto_adjust_freq_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_WAPI
        hmac_wapi_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_BSRP
        hmac_bsrp_nfrp_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_BTCOEX
        hmac_btcoex_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_MBO
        hmac_mbo_sta_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_11K
        hmac_11k_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_TX_AMSDU
        hmac_tx_amsdu_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_WOW_OFFLOAD
        hmac_wow_deinit,
        hmac_dhcp_offload_deinit,
        hmac_arp_offload_deinit,
        hmac_rekey_offload_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_CSI
        hmac_csi_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_BLACKLIST
        hmac_blacklist_register_deinit,
#endif
#ifdef _PRE_WLAN_DFT_STAT
        hmac_dfx_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_PROMISC
        hmac_promis_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_WPS
        hmac_wps_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_ROAM
        hmac_roam_sta_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_11V
        hmac_11v_deinit,
#endif
 
        hmac_sta_pm_deinit,
#ifdef _PRE_WLAN_FEATURE_PSD
        hmac_psd_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_STA_UAPSD
        hmac_uapsd_sta_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_ANT_SEL
        hmac_ant_sel_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_11R
        hmac_11r_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_DNB
        hmac_sta_dnb_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_TWT
        hmac_twt_sta_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_STA_UAPSD
        hmac_uapsd_ap_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_ACHBA
        hmac_achba_deinit,
#endif
#if defined(_PRE_WLAN_FEATURE_MFG_TEST) && defined(_PRE_WLAN_SUPPORT_CCPRIV_CMD)
        hmac_mfg_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_DAQ
        hmac_sample_daq_deinit,
#endif
#ifdef _PRE_WLAN_TCP_OPT
        hmac_tcp_opt_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_20_40_80_COEXIST
        hmac_sta_obss_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_20_40_80_COEXIST_AP
        hmac_ap_obss_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_NET_DIAGNOSIS
        hmac_net_diagnosis_deinit,
#endif
#ifdef _PRE_WLAN_FEATURE_FORWARD_LAYER
        hmac_forward_layer_deinit,
#endif
        hmac_ccpriv_deinit,
    };
#else
    frw_wifi_module_func_exit module_exit_func[] = {
        hmac_ccpriv_deinit,                hmac_wmm_deinit,                     hmac_alg_config_deinit_weakref,
        hmac_sta_sr_deinit_weakref,        hmac_single_proxysta_deinit_weakref, hmac_csa_sta_deinit_weakref,
        hmac_csa_ap_deinit_weakref,        hmac_sdp_deinit_weakref,             hmac_m2u_deinit_weakref,
        hmac_apf_deinit_weakref,           hmac_slp_deinit_weakref,             hmac_radar_sensor_deinit_weakref,
        hmac_latency_stat_deinit_weakref,  hmac_frag_deinit_weakref,            hmac_auto_freq_deinit_weakref,
        hmac_wapi_deinit_weakref,          hmac_bsrp_nfrp_deinit_weakref,       hmac_btcoex_deinit_weakref,
        hmac_mbo_sta_deinit_weakref,       hmac_11k_deinit_weakref,             hmac_tx_amsdu_deinit_weakref,
        hmac_wow_deinit_weakref,           hmac_dhcp_offload_deinit_weakref,    hmac_arp_offload_deinit_weakref,
        hmac_rekey_offload_deinit_weakref, hmac_csi_deinit_weakref,             hmac_blacklist_deinit_weakref,
        hmac_dfx_deinit_weakref,           hmac_promis_deinit_weakref,          hmac_wps_deinit_weakref,
        hmac_roam_sta_deinit_weakref,      hmac_11v_deinit_weakref,             hmac_sta_pm_deinit_weakref,
        hmac_psd_deinit_weakref,           hmac_uapsd_sta_deinit_weakref,       hmac_ant_sel_deinit_weakref,
        hmac_11r_deinit_weakref,           hmac_sta_dnb_deinit_weakref,         hmac_twt_sta_deinit_weakref,
        hmac_uapsd_ap_deinit_weakref,      hmac_achba_deinit_weakref,           hmac_mfg_deinit_weakref,
        hmac_sample_daq_deinit_weakref,    hmac_tcp_opt_deinit_weakref,         hmac_sta_obss_deinit_weakref,
        hmac_ap_obss_deinit_weakref,       hmac_net_diagnosis_deinit_weakref,   hmac_forward_layer_deinit_weakref,
    };
#endif
 
    for (i = 0; i < sizeof(module_exit_func) / sizeof(module_exit_func[0]); i++) {
        if (module_exit_func[i] == OSAL_NULL) {
            continue;
        }
 
        module_exit_func[i]();
    }
}
 
  /* 后续需要各个模块自己注册初始化函数 */
osal_void frw_wifi_module_init(osal_void)
{
    osal_u32 i = 0;
 
#ifdef CONTROLLER_CUSTOMIZATION
    frw_wifi_module_func_init module_init_func[] = {
        hmac_ccpriv_init,        hmac_wmm_init,             hmac_alg_config_init,
        hmac_sta_sr_init,        hmac_single_proxysta_init, hmac_csa_sta_init,
        hmac_csa_ap_init,        hmac_sdp_msg_init,         hmac_m2u_init,
        hmac_apf_init,           hmac_slp_init,             hmac_11v_init,
        hmac_latency_stat_init,  hmac_11r_init,             hmac_auto_adjust_freq_init,
        hmac_bsrp_nfrp_init,     hmac_frag_init,
        hmac_mbo_sta_init,       hmac_11k_init,             hmac_tx_amsdu_init,
        hmac_wow_init,           hmac_dhcp_offload_init,    hmac_arp_offload_init,
        hmac_rekey_offload_init, hmac_csi_init,             hmac_blacklist_register_init,
        hmac_dfx_init,           hmac_promis_init,          hmac_wps_init,
        hmac_roam_sta_init,      hmac_sta_pm_init,
        hmac_uapsd_sta_init,     hmac_psd_init,             hmac_ant_sel_init,
        hmac_sta_dnb_init,       hmac_twt_sta_init,
        hmac_uapsd_ap_init,      hmac_mfg_init,
        hmac_sample_daq_init,    hmac_tcp_opt_init,         hmac_sta_obss_init,
        hmac_btcoex_init,
    };
#elif defined(_PRE_WLAN_FEATURE_WS73)
    frw_wifi_module_func_init module_init_func[] = {
        hmac_ccpriv_init,
        hmac_wmm_init,
#ifdef _PRE_WLAN_SUPPORT_CCPRIV_CMD
        hmac_alg_config_init,
#endif
#ifdef _PRE_WLAN_FEATURE_SR
        hmac_sta_sr_init,
#endif
#ifdef _PRE_WLAN_FEATURE_SINGLE_PROXYSTA
        hmac_single_proxysta_init,
#endif
#ifdef _PRE_WLAN_FEATURE_CSA
        hmac_csa_sta_init,
        hmac_csa_ap_init,
#endif
#ifdef _PRE_WLAN_FEATURE_SDP
        hmac_sdp_msg_init,
#endif
#ifdef _PRE_WLAN_FEATURE_M2U
        hmac_m2u_init,
#endif
#ifdef _PRE_WLAN_FEATURE_APF
        hmac_apf_init,
#endif
#ifdef _PRE_WLAN_FEATURE_SLP
        hmac_slp_init,
#endif
#ifdef _PRE_WLAN_FEATURE_RADAR_SENSOR
        hmac_radar_sensor_init,
#endif
#ifdef _PRE_WLAN_LATENCY_STAT
        hmac_latency_stat_init,
#endif
        hmac_frag_init,
#ifdef _PRE_WLAN_FEATURE_AUTO_ADJUST_FREQ
        hmac_auto_adjust_freq_init,
#endif
#ifdef _PRE_WLAN_FEATURE_WAPI
        hmac_wapi_init,
#endif
#ifdef _PRE_WLAN_FEATURE_BSRP
        hmac_bsrp_nfrp_init,
#endif
#ifdef _PRE_WLAN_FEATURE_BTCOEX
        hmac_btcoex_init,
#endif
#ifdef _PRE_WLAN_FEATURE_MBO
        hmac_mbo_sta_init,
#endif
#ifdef _PRE_WLAN_FEATURE_11K
        hmac_11k_init,
#endif
#ifdef _PRE_WLAN_FEATURE_TX_AMSDU
        hmac_tx_amsdu_init,
#endif
#ifdef _PRE_WLAN_FEATURE_WOW_OFFLOAD
        hmac_wow_init,
        hmac_dhcp_offload_init,
        hmac_arp_offload_init,
        hmac_rekey_offload_init,
#endif
#ifdef _PRE_WLAN_FEATURE_CSI
        hmac_csi_init,
#endif
#ifdef _PRE_WLAN_FEATURE_BLACKLIST
        hmac_blacklist_register_init,
#endif
#ifdef _PRE_WLAN_DFT_STAT
        hmac_dfx_init,
#endif
#ifdef _PRE_WLAN_FEATURE_PROMISC
        hmac_promis_init,
#endif
#ifdef _PRE_WLAN_FEATURE_WPS
        hmac_wps_init,
#endif
#ifdef _PRE_WLAN_FEATURE_ROAM
        hmac_roam_sta_init,
#endif
#ifdef _PRE_WLAN_FEATURE_11V
        hmac_11v_init,
#endif
        hmac_sta_pm_init,
#ifdef _PRE_WLAN_FEATURE_STA_UAPSD
        hmac_uapsd_sta_init,
#endif
#ifdef _PRE_WLAN_FEATURE_PSD
        hmac_psd_init,
#endif
#ifdef _PRE_WLAN_FEATURE_ANT_SEL
        hmac_ant_sel_init,
#endif
#ifdef _PRE_WLAN_FEATURE_11R
        hmac_11r_init,
#endif
#ifdef _PRE_WLAN_FEATURE_DNB
        hmac_sta_dnb_init,
#endif
#ifdef _PRE_WLAN_FEATURE_TWT
        hmac_twt_sta_init,
#endif
#ifdef _PRE_WLAN_FEATURE_STA_UAPSD
        hmac_uapsd_ap_init,
#endif
#ifdef _PRE_WLAN_FEATURE_ACHBA
        hmac_achba_init,
#endif
#if defined(_PRE_WLAN_FEATURE_MFG_TEST) && defined(_PRE_WLAN_SUPPORT_CCPRIV_CMD)
        hmac_mfg_init,
#endif
#ifdef _PRE_WLAN_FEATURE_DAQ
        hmac_sample_daq_init,
#endif
#ifdef _PRE_WLAN_TCP_OPT
        hmac_tcp_opt_init,
#endif
#ifdef _PRE_WLAN_FEATURE_20_40_80_COEXIST
        hmac_sta_obss_init,
#endif
#ifdef _PRE_WLAN_FEATURE_20_40_80_COEXIST_AP
        hmac_ap_obss_init,
#endif
#ifdef _PRE_WLAN_FEATURE_NET_DIAGNOSIS
        hmac_net_diagnosis_init,
#endif
#ifdef _PRE_WLAN_FEATURE_FORWARD_LAYER
        hmac_forward_layer_init,
#endif
    };
#else
    frw_wifi_module_func_init module_init_func[] = {
        hmac_ccpriv_init,                hmac_wmm_init,                     hmac_alg_config_init_weakref,
        hmac_sta_sr_init_weakref,        hmac_single_proxysta_init_weakref, hmac_csa_sta_init_weakref,
        hmac_csa_ap_init_weakref,        hmac_sdp_init_weakref,             hmac_m2u_init_weakref,
        hmac_apf_init_weakref,           hmac_slp_init_weakref,             hmac_radar_sensor_init_weakref,
        hmac_latency_stat_init_weakref,  hmac_frag_init_weakref,            hmac_auto_freq_init_weakref,
        hmac_wapi_init_weakref,          hmac_bsrp_nfrp_init_weakref,       hmac_btcoex_init_weakref,
        hmac_mbo_sta_init_weakref,       hmac_11k_init_weakref,             hmac_tx_amsdu_init_weakref,
        hmac_wow_init_weakref,           hmac_dhcp_offload_init_weakref,    hmac_arp_offload_init_weakref,
        hmac_rekey_offload_init_weakref, hmac_csi_init_weakref,             hmac_blacklist_init_weakref,
        hmac_dfx_init_weakref,           hmac_promis_init_weakref,          hmac_wps_init_weakref,
        hmac_roam_sta_init_weakref,      hmac_11v_init_weakref,             hmac_sta_pm_init_weakref,
        hmac_uapsd_sta_init_weakref,     hmac_psd_init_weakref,             hmac_ant_sel_init_weakref,
        hmac_11r_init_weakref,           hmac_sta_dnb_init_weakref,         hmac_twt_sta_init_weakref,
        hmac_uapsd_ap_init_weakref,      hmac_achba_init_weakref,           hmac_mfg_init_weakref,
        hmac_sample_daq_init_weakref,    hmac_tcp_opt_init_weakref,         hmac_sta_obss_init_weakref,
        hmac_ap_obss_init_weakref,       hmac_net_diagnosis_init_weakref,   hmac_forward_layer_init_weakref,
    };
#endif
 
    for (i = 0; i < sizeof(module_init_func) / sizeof(module_init_func[0]); i++) {
        if (module_init_func[i] == OSAL_NULL) {
            continue;
        }
 
        if (module_init_func[i]() != OSAL_SUCCESS) {
            wifi_printf("module_init_failed[%p]!\r\n\r\n", module_init_func[i]);
        }
    }
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
