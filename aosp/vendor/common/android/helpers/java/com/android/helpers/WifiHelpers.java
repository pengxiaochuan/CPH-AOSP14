/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Wifi common helper functions
 */
package com.android.helpers.WifiHelpers;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.UnsupportedEncodingException;
import android.os.SystemProperties;
import android.text.TextUtils;
import android.util.Log;
 
public class WifiHelpers {
    private static final boolean wifiEnable = true;
    private static final int WIFI_NETID = 100;
    private static final String DEFAULT_IFACE_NAME = "wlan0";
    private static final String SSID_PROPERTY_KEY = "persisty.sys.prop.writewifissid";
    private static final String DEFAULT_SSID = "wifi_free";
    private static final String DEFAULT_BSSID = "3c:84:6a:35:ac:e7";
    private static final String DEFAULT_MAC_ADDRESS = "00:00:00:00:00:00";
 
    private static final int DEFAULT_RSSI = -30;
    private static final int DEFAULT_FREQUENCY = 2437;
    private static final int DEFAULT_TXBITRATE = 100;
    private static final int MAX_WIFI_SSID = 32;

    private static String storedMacAddress = DEFAULT_MAC_ADDRESS;

    public WifiHelpers() {
    }

    public static boolean enable() {
        return wifiEnable;
    }

    public static boolean isWifiNetId(final int netId) {
        return wifiEnable && netId == WIFI_NETID;
    }

    public static int getWifiNetId() {
        return WIFI_NETID;
    }

    public static boolean isWifiIface(final String iface) {
        return wifiEnable && DEFAULT_IFACE_NAME.equals(iface);
    }

    public static String getIfaceName() {
        return DEFAULT_IFACE_NAME;
    }

    public static String getSsid() {
        return formatSsid(SystemProperties.get(SSID_PROPERTY_KEY, DEFAULT_SSID));
    }

    public static String getBssid() {
        return DEFAULT_BSSID;
    }

    public static int getRssi() {
        return DEFAULT_RSSI;
    }

    public static int getFrequency() {
        return DEFAULT_FREQUENCY;
    }

    public static int getTxBitrate() {
        return DEFAULT_TXBITRATE;
    }

    public static String getMacAddress() {
        if (!storedMacAddress.equals(DEFAULT_MAC_ADDRESS)) {
            return storedMacAddress;
        }
        Runtime rt = Runtime.getRuntime();
        String iface = getIfaceName();
        String result = DEFAULT_MAC_ADDRESS;
 
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(rt.exec("ifconfig " + iface).getInputStream()))) {
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (line.contains("HWaddr")) {
                    result = line.substring(line.indexOf("HWaddr") + "HWaddr".length()).trim();
                    storedMacAddress = result;
                    break;
                }
            }
        } catch (IOException e) {
            Log.e("WifiHelpers", "Failed to get mac address " + e.getMessage());
        }
        return result;
    }

    public static String formatSsid(String ssidName) {
        if (TextUtils.isEmpty(ssidName)) {
            return DEFAULT_SSID;
        }
        try {
            int ssidByteLength = ssidName.getBytes("UTF-8").length;
            if (ssidByteLength <= MAX_WIFI_SSID) {
                return ssidName;
            }
            int sumByteLength = 0;
            int endPosition = 0;
            for (int i = 0; i < ssidName.length(); i++) {
                sumByteLength += String.valueOf(ssidName.charAt(i)).getBytes("UTF-8").length;
                if (sumByteLength > MAX_WIFI_SSID) {
                    endPosition = i;
                    break;
                }
            }
            ssidName = ssidName.substring(0, endPosition);
        } catch (UnsupportedEncodingException e) {
            Log.e("WifiHelpers", "convert fail" + e.getMessage());
        }
        return ssidName;
    }
}
