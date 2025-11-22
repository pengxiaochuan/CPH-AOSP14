/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: 定义VmiCamera接口的抽象类
 */

#ifndef VMI_CAMERA_H
#define VMI_CAMERA_H

#include <cstdint>
#include <memory>

#include "VmiCameraHeader.h"

namespace android {

class VmiCamera {
public:
    VmiCamera() = default;
    virtual ~VmiCamera() = default;

    VmiCamera(const VmiCamera&) = delete;
    VmiCamera& operator=(const VmiCamera&) = delete;

    virtual void Init() = 0;
    virtual std::unique_ptr<uint8_t[]> GetFrame(size_t&, size_t&, size_t&) = 0;
    virtual int StartPreview(size_t, size_t, size_t) = 0;
    virtual int StopPreview() = 0;
    virtual bool Simulate() = 0;
};

class VmiCameraFactory {
public:
    static std::unique_ptr<VmiCamera> CreateVmiCamera(int, int);
};

}

#endif // VMI_CAMERA_H

