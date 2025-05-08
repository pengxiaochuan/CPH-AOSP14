/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: wpa helper function
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#ifndef BIT
#define BIT(x) (1U << (x))
#endif

#include "drivers/driver.h"
#include "wpa_supplicant_i.h"

static int wpa_helpers_set_countermeasures(void *priv, int enabled)
{
	return 0;
}

static int wpa_helpers_nl80211_authenticate(void *priv, struct wpa_driver_auth_params *params)
{
	return 0;
}

static int wpa_helpers_nl80211_associate(void *priv, struct wpa_driver_associate_params *params)
{
	return 0;
}

static int wpa_helpers_init_mesh(void *priv)
{
	return 0;
}

static int wpa_helpers_join_mesh(void *priv, struct wpa_driver_mesh_join_params *params)
{
	return 0;
}

static int wpa_helpers_leave_mesh(void *priv)
{
	return 0;
}

static int wpa_helpers_probe_mesh_link(void *priv, const u8 *addr, const u8 *eth, size_t len)
{
	return 0;
}

static int wpa_helpers_scan2(void *priv, struct wpa_driver_scan_params *params)
{
	return 0;
}

int wpa_helpers_sched_scan(void *priv, struct wpa_driver_scan_params *params)
{
	return 0;
}

int wpa_helpers_stop_sched_scan(void *priv)
{
	return 0;
}

static int wpa_helpers_get_bssid(void* wpa_s, u8* bssid)
{
    return 0;
}

static int wpa_helpers_get_ssid(void* wpa_s, u8* ssid)
{
    return 0;
}

static int wpa_helpers_set_key(void *priv, struct wpa_driver_set_key_params *params)
{
    return 0;
}

static int wpa_helpers_get_seqnum(const char *ifname, void *priv, const u8 *addr,
			  int idx, int link_id, u8 *seq)
{
    return 0;
}

static int wpa_helpers_sta_deauth(void *priv, const u8 *own_addr, const u8 *addr,
			  u16 reason, int link_id)
{
    return 0;
}

static int wpa_helpers_deauthenticate(void *priv, const u8 *addr, u16 reason_code)
{
	return 0;
}

static int wpa_helpers_add_pmkid(void *priv, struct wpa_pmkid_params *params)
{
	return 0;
}

static int wpa_helpers_remove_pmkid(void *priv, struct wpa_pmkid_params *params)
{
	return 0;
}

static int wpa_helpers_flush_pmkid(void *priv)
{
	return 0;
}

static int wpa_helpers_get_capa(void *priv, struct wpa_driver_capa *capa)
{
	return 0;
}

static const u8* wpa_helpers_get_mac_addr(void *priv)
{
    static const u8 mac_addr[6] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
    return mac_addr;
}

static int wpa_helpers_send_mlme(void *priv, const u8 *data, size_t data_len,
			 int noack, unsigned int freq, const u16 *csa_offs,
			 size_t csa_offs_len, int no_encrypt,
			 unsigned int wait, int link_id)
{
	return 0;
}

static int wpa_helpers_update_ft_ies(void *priv, const u8 *md, const u8 *ies, size_t ies_len)
{
	return 0;
}

static int wpa_helpers_set_ap(void *priv, struct wpa_driver_ap_params *params)
{
	return 0;
}

static int wpa_helpers_sta_add(void *priv, struct hostapd_sta_add_params *params)
{
	return 0;
}

static int wpa_helpers_sta_remove(void *priv, const u8 *addr)
{
    return 0;
}

static int wpa_helpers_tx_control_port(void *priv, const u8 *dest,
			       u16 proto, const u8 *buf, size_t len,
			       int no_encrypt, int link_id)
{
    return 0;
}

static int wpa_helpers_hapd_send_eapol(void *priv, const u8 *addr, const u8 *data,
			       size_t data_len, int encrypt,
			       const u8 *own_addr, u32 flags, int link_id)
{
    return 0;
}

static int wpa_helpers_sta_set_flags(void *priv, const u8 *addr, unsigned int total_flags, unsigned int flags_or,
           unsigned int flags_and)
{
    return 0;
}

static int wpa_helpers_send_action(void *priv, unsigned int freq, unsigned int wait_time, const u8 *dst,
           const u8 *src, const u8 *bssid, const u8 *data, size_t data_len, int no_cck)
{
    return 0;
}

static int wpa_helpers_set_freq(void *priv, struct hostapd_freq_params *freq)
{
    return 0;
}

static int wpa_wpa_helpers_if_add(void *priv, enum wpa_driver_if_type type, const char *ifname, const u8 *addr,
           void *bss_ctx, void **drv_priv, char *force_ifname, u8 *if_addr,
           const char *bridge, int use_existing, int setup_ap)
{
    return 0;
}

static int wpa_helpers_if_remove(void *bss, enum wpa_driver_if_type type, const char *ifname)
{
    return 0;
}

static int wpa_helpers_remain_on_channel(void *priv, unsigned int freq, unsigned int duration)
{
    return 0;
}

static int wpa_helpers_cancel_remain_on_channel(void *priv)
{
    return 0;
}

static int wpa_helpers_probe_req_report(void *priv, int report)
{
    return 0;
}

static int wpa_helpers_signal_monitor(void *priv, int threshold, int hysteresis)
{
    return 0;
}

static int wpa_helpers_signal_poll(void *priv, struct wpa_signal_info *si)
{
    return 0;
}

static int wpa_helpers_channel_info(void *priv, struct wpa_channel_info *ci)
{
    return 0;
}

static int wpa_helpers_read_sta_data(void *priv, struct hostap_sta_driver_data *data, const u8 *addr)
{
    return 0;
}

static int wpa_helpers_set_ap_wps_ie(void *priv, const struct wpabuf *beacon, const struct wpabuf *proberesp,
           const struct wpabuf *assocresp)
{
    return 0;
}

static int wpa_helpers_get_noa(void *priv, u8 *buf, size_t buf_len)
{
    return 0;
}

static int wpa_helpers_set_p2p_powersave(void *priv, int legacy_ps, int opp_ps, int ctwindow)
{
    return 0;
}

static int wpa_helpers_send_tdls_mgmt(void *priv, const u8 *dst, u8 action_code,
			      u8 dialog_token, u16 status_code, u32 peer_capab,
			      int initiator, const u8 *buf, size_t len,
			      int link_id)
{
    return 0;
}

static int wpa_helpers_tdls_oper(void *priv, enum tdls_oper oper, const u8 *peer)
{
    return 0;
}

static int wpa_helpers_driver_cmd(void *priv, char *cmd, char *buf, size_t buf_len)
{
    return 0;
}

static int wpa_helpers_switch_channel(void *priv, struct csa_settings *settings)
{
    return 0;
}

static int wpa_helpers_add_ts(void *priv, u8 tsid, const u8 *addr, u8 user_priority, u16 admitted_time)
{
    return 0;
}

static int wpa_helpers_del_ts(void *priv, u8 tsid, const u8 *addr)
{
    return 0;
}

static int wpa_helpers_tdls_enable_channel_switch(void *priv, const u8 *addr, u8 oper_class,
           const struct hostapd_freq_params *params)
{
    return 0;
}

static int wpa_helpers_tdls_disable_channel_switch(void *priv, const u8 *addr)
{
    return 0;
}

static int wpa_helpers_status(void *priv, char *buf, size_t buflen)
{
    return 0;
}

static int wpa_helpers_set_qos_map(void *priv, const u8 *qos_map_set, u8 qos_map_set_len)
{
    return 0;
}

static int wpa_helpers_get_wowlan(void *priv)
{
    return 0;
}

static int wpa_helpers_set_wowlan(void *priv, const struct wowlan_triggers *triggers)
{
    return 0;
}

static int wpa_helpers_vendor_cmd(void *priv, unsigned int vendor_id,
			  unsigned int subcmd, const u8 *data, size_t data_len,
			  enum nested_attr nested_attr_flag,
			  struct wpabuf *buf)
{
    return 0;
}

static int wpa_helpers_roaming(void *priv, int allowed, const u8 *bssid)
{
    return 0;
}

static int wpa_helpers_disable_fils(void *priv, int disable)
{
    return 0;
}

static int wpa_helpers_set_mac_addr(void *priv, const u8 *addr)
{
    return 0;
}

static int wpa_helpers_set_band(void *priv, u32 band_mask)
{
    return 0;
}

static int wpa_helpers_get_pref_freq_list(void *priv, enum wpa_driver_if_type if_type,
				  unsigned int *num,
				  struct weighted_pcl *freq_list)
{
    return 0;
}

static int wpa_helpers_abort_scan(void *priv, u64 scan_cookie)
{
    return 0;
}

static int wpa_helpers_configure_data_frame_filters(void *priv, u32 filter_flags)
{
    return 0;
}

static int wpa_helpers_get_ext_capab(void *priv, enum wpa_driver_if_type type, const u8 **ext_capa,
           const u8 **ext_capa_mask, unsigned int *ext_capa_len)
{
    return 0;
}

static int wpa_helpers_p2p_lo_start(void *priv, unsigned int freq, unsigned int period, unsigned int interval,
           unsigned int count, const u8 *device_types, size_t dev_types_len, const u8 *ies, size_t ies_len)
{
    return 0;
}

static int wpa_helpers_p2p_lo_stop(void *priv)
{
    return 0;
}

static int wpa_helpers_set_default_scan_ies(void *priv, const u8 *ies, size_t ies_len)
{
    return 0;
}

static int wpa_helpers_set_tdls_mode(void *priv, int tdls_external_control)
{
    return 0;
}

static int wpa_helpers_ignore_assoc_disallow(void *priv, int ignore_disallow)
{
    return 0;
}

static int wpa_helpers_set_bssid_blacklist(void *priv, unsigned int num_bssid, const u8 *bssid)
{
    return 0;
}

static int wpa_helpers_update_connection_params(void *priv, struct wpa_driver_associate_params *params,
           enum wpa_drv_update_connect_params_mask mask)
{
    return 0;
}

static int wpa_helpers_send_external_auth_status(void *priv, struct external_auth *params)
{
    return 0;
}

static int wpa_helpers_set_4addr_mode(void *priv, const char *bridge_ifname, int val)
{
    return 0;
}

static struct wpa_driver_ops wpa_helpers_driver = {
    .name = "wpa_driver",
    .desc = "wpa_driver",
    .init2 = NULL,
    .deinit = NULL,
    .set_param = NULL,
    .set_countermeasures = wpa_helpers_set_countermeasures,
    .authenticate = wpa_helpers_nl80211_authenticate,
    .associate = wpa_helpers_nl80211_associate,
    .init_mesh = wpa_helpers_init_mesh,
    .join_mesh = wpa_helpers_join_mesh,
    .leave_mesh = wpa_helpers_leave_mesh,
    .probe_mesh_link = wpa_helpers_probe_mesh_link,
    .scan2 = wpa_helpers_scan2,
    .sched_scan = wpa_helpers_sched_scan,
    .stop_sched_scan = wpa_helpers_stop_sched_scan,
    .get_bssid = wpa_helpers_get_bssid,
    .get_ssid = wpa_helpers_get_ssid,
    .set_key = wpa_helpers_set_key,
    .get_seqnum = wpa_helpers_get_seqnum,
    .sta_deauth = wpa_helpers_sta_deauth,
    .deauthenticate = wpa_helpers_deauthenticate,
    .add_pmkid = wpa_helpers_add_pmkid,
    .remove_pmkid = wpa_helpers_remove_pmkid,
    .flush_pmkid = wpa_helpers_flush_pmkid,
    .get_capa = wpa_helpers_get_capa,
    .poll = NULL,
    .get_ifname = NULL,
    .get_radio_name = NULL,
    .get_mac_addr = wpa_helpers_get_mac_addr,
    .set_operstate = NULL,
    .mlme_setprotection = NULL,
    .get_hw_feature_data = NULL,
    .set_country = NULL,
    .send_mlme = wpa_helpers_send_mlme,
    .update_ft_ies = wpa_helpers_update_ft_ies,
    .set_ap = wpa_helpers_set_ap,
    .sta_add = wpa_helpers_sta_add,
    .sta_remove = wpa_helpers_sta_remove,
    .tx_control_port = wpa_helpers_tx_control_port,
    .hapd_send_eapol = wpa_helpers_hapd_send_eapol,
    .sta_set_flags = wpa_helpers_sta_set_flags,
    .set_supp_port = NULL,
    .send_action = wpa_helpers_send_action,
    .send_action_cancel_wait = NULL,
    .set_freq = wpa_helpers_set_freq,
    .if_add = wpa_wpa_helpers_if_add,
    .if_remove = wpa_helpers_if_remove,
    .remain_on_channel = wpa_helpers_remain_on_channel,
    .cancel_remain_on_channel = wpa_helpers_cancel_remain_on_channel,
    .probe_req_report = wpa_helpers_probe_req_report,
    .deinit_ap = NULL,
    .deinit_p2p_cli = NULL,
    .suspend = NULL,
    .resume = NULL,
    .signal_monitor = wpa_helpers_signal_monitor,
    .signal_poll = wpa_helpers_signal_poll,
    .channel_info = wpa_helpers_channel_info,
    .read_sta_data = wpa_helpers_read_sta_data,
    .set_ap_wps_ie = wpa_helpers_set_ap_wps_ie,
    .get_noa = wpa_helpers_get_noa,
    .set_p2p_powersave = wpa_helpers_set_p2p_powersave,
    .ampdu = NULL, // todo
    .send_tdls_mgmt = wpa_helpers_send_tdls_mgmt,
    .tdls_oper = wpa_helpers_tdls_oper,
    .driver_cmd = wpa_helpers_driver_cmd,
    .set_rekey_info = NULL,
    .radio_disable = NULL, // todo
    .switch_channel = wpa_helpers_switch_channel,
    .add_tx_ts = wpa_helpers_add_ts,
    .del_tx_ts = wpa_helpers_del_ts,
    .tdls_enable_channel_switch = wpa_helpers_tdls_enable_channel_switch,
    .tdls_disable_channel_switch = wpa_helpers_tdls_disable_channel_switch,
    .wnm_oper = NULL, // todo
    .status = wpa_helpers_status,
    .set_qos_map = wpa_helpers_set_qos_map,
    .get_wowlan = wpa_helpers_get_wowlan,
    .set_wowlan = wpa_helpers_set_wowlan,
    .vendor_cmd = wpa_helpers_vendor_cmd,
    .roaming = wpa_helpers_roaming,
    .disable_fils = wpa_helpers_disable_fils,
    .set_mac_addr = wpa_helpers_set_mac_addr,
    // CONFIG_MACSEC skip
    .set_band = wpa_helpers_set_band,
    .get_pref_freq_list = wpa_helpers_get_pref_freq_list,
    .set_prob_oper_freq = NULL,
    .abort_scan = wpa_helpers_abort_scan,
    .configure_data_frame_filters = wpa_helpers_configure_data_frame_filters,
    .get_ext_capab = wpa_helpers_get_ext_capab,
    .p2p_lo_start = wpa_helpers_p2p_lo_start,
    .p2p_lo_stop = wpa_helpers_p2p_lo_stop,
    .set_default_scan_ies = wpa_helpers_set_default_scan_ies,
    .set_tdls_mode = wpa_helpers_set_tdls_mode,
    .get_bss_transition_status = NULL,
    .ignore_assoc_disallow = wpa_helpers_ignore_assoc_disallow,
    .set_bssid_tmp_disallow = wpa_helpers_set_bssid_blacklist,
    .update_connect_params = wpa_helpers_update_connection_params,
    .send_external_auth_status = wpa_helpers_send_external_auth_status,
    .set_4addr_mode = wpa_helpers_set_4addr_mode,
    .dpp_listen = NULL
};

struct wpa_supplicant* wpa_helpers_init()
{
    return &wpa_helpers_driver;
}

bool wpa_helpers_enable()
{
    return true;
}