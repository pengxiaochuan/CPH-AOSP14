/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: VmiGnss 虚拟Gnss定位实现单例
 */

#ifndef VMI_GNSS_H
#define VMI_GNSS_H

#include <memory>
#include <mutex>
#include <cstdint>

#include <aidl/android/hardware/gnss/BnGnss.h>
#include <aidl/android/hardware/gnss/BnGnssMeasurementInterface.h>

#include "VmiGnssHeader.h"

namespace android {

namespace gnss {

using aidl::android::hardware::gnss::GnssData;
using aidl::android::hardware::gnss::GnssLocation;
using GnssSvInfo = aidl::android::hardware::gnss::IGnssCallback::GnssSvInfo;

class VmiGnss {
public:
    ~VmiGnss();
    VmiGnss(const VmiGnss&) = delete;
    VmiGnss& operator=(const VmiGnss&) = delete;
    VmiGnss(VmiGnss&&) = delete;
    VmiGnss& operator=(VmiGnss&&) = delete;

    static std::shared_ptr<VmiGnss> GetInstance();

public:
    int StartLocation();
    int StopLocation();
    int StartMeasurement();
    int StopMeasurement();

    std::unique_ptr<GnssLocation> GetLocation();
    std::unique_ptr<GnssData> GetMeasurementData();
    std::unique_ptr<std::vector<GnssSvInfo>> GetSvInfoList();

    void SetFifoLocation(std::unique_ptr<GnssLocation> fifoLoc);
    void SetFifoMeasurement(std::unique_ptr<GnssData> fifoMeasurement);
};

}  // namespace gnss

}  // namespace android

#endif //VMI_GNSS_H
