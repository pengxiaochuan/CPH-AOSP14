
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: UNIX Socket Server，提供接收和发送消息的接口
 */

#ifndef VMI_AGENT_H
#define VMI_AGENT_H

#include <mutex>
#include <thread>
#include <string>
#include <queue>
#include <map>
#include <atomic>
#include "VmiMsgHeader.h"

namespace android {

constexpr static uint32_t MAX_PACKET_SIZE = (10 * 1024 * 1024);
constexpr static uint32_t PACKET_HEADER_SIZE = (16);

class VmiAgent {
public:
    VmiAgent();
    ~VmiAgent();
    int Init(const std::string&);
    static std::shared_ptr<VmiAgent> GetInstance();
};

}

#endif
