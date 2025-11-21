/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: VMi消息头定义
 */

#ifndef VMI_MSG_HEADER_H
#define VMI_MSG_HEADER_H

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <arpa/inet.h>

namespace android {

using MsgType = uint16_t;
using DevId = uint16_t;

struct DEV_VMI_HEADER {
    uint16_t version;
    uint16_t optType;
    uint16_t devType;
    uint16_t devId;
    uint32_t len;
    uint16_t nextProto;
    uint16_t hopLimits;
} __attribute__((packed));

struct DEV_VMI_RESPONSE {
    uint16_t errCode;
    uint8_t *message;
} __attribute__((packed));

struct DEV_DATA_VERSION {
    uint16_t devId;
    uint32_t version;
} __attribute__((packed));

class VmiMsgHeader {
public:
    explicit VmiMsgHeader(std::unique_ptr<uint8_t[]>&& buffer)
        : buffer(std::move(buffer)) {
        ParseHeader();
    }
    ~VmiMsgHeader() = default;

    // 获取各字段值的访问器
    uint16_t GetVersion() const { return version; }
    uint16_t GetOptType() const { return optType; }
    uint16_t GetDevType() const { return devType; }
    uint16_t GetDevId() const { return devId; }
    uint32_t GetLength() const { return len; }
    uint16_t GetNextProto() const { return nextProto; }
    uint16_t GetHopLimits() const { return hopLimits; }

private:
    std::unique_ptr<uint8_t[]> buffer;
    
    // 解析后的字段值（已转换为主机字节序）
    uint16_t version;
    uint16_t optType;
    uint16_t devType;
    uint16_t devId;
    uint32_t len;
    uint16_t nextProto;
    uint16_t hopLimits;

    // 解析包头
    void ParseHeader() {
        if (!buffer) {
            // 如果buffer为空，直接截断处理
            return;
        }

        // 直接通过结构体访问和类型转换读取各字段
        const DEV_VMI_HEADER* header = reinterpret_cast<const DEV_VMI_HEADER*>(buffer.get());
        version   = ntohs(header->version);
        optType   = ntohs(header->optType);
        devType   = ntohs(header->devType);
        devId     = ntohs(header->devId);
        len       = ntohl(header->len);
        nextProto = ntohs(header->nextProto);
        hopLimits = ntohs(header->hopLimits);
    }
};

}

#endif
