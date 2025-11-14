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

const uint16_t DEV_OPT_CAMERA_GET_PARAM_REQ  = 0x1;
const uint16_t DEV_OPT_CAMERA_GET_PARAM_RSP  = 0x1001;
const uint16_t DEV_OPT_CAMERA_SET_PARAM_REQ  = 0x2;
const uint16_t DEV_OPT_CAMERA_SET_PARAM_RSP  = 0x1002;
const uint16_t DEV_OPT_CAMERA_GET_INFO_REQ  = 0x3;
const uint16_t DEV_OPT_CAMERA_GET_INFO_RSP  = 0x1003;
const uint16_t DEV_OPT_CAMERA_START_PREVIEW_REQ = 0x4;
const uint16_t DEV_OPT_CAMERA_START_PREVIEW_RSP = 0x1004;
const uint16_t DEV_OPT_CAMERA_STOP_PREVIEW_REQ  = 0x5;
const uint16_t DEV_OPT_CAMERA_STOP_PREVIEW_RSP  = 0x1005;
const uint16_t DEV_OPT_CAMERA_USE_FORMAT_REQ = 0x6;
const uint16_t DEV_OPT_CAMERA_USE_FORMAT_RSP = 0x1006;
const uint16_t DEV_OPT_CAMERA_GET_SIZE_REQ  = 0x7;
const uint16_t DEV_OPT_CAMERA_GET_SIZE_RSP  = 0x1007;
const uint16_t DEV_OPT_CAMERA_FRAME = 0x8;

// 摄像头帧数据的类型
const uint8_t VMI_CAMERA_FORMAT_H264 = 0x01;
const uint8_t VMI_CAMERA_FORMAT_JPEG = 0x02;
const uint8_t VMI_CAMERA_FORMAT_I420 = 0x03;
const uint8_t VMI_CAMERA_FORMAT_LOCAL = 0x04;
const uint8_t VMI_CAMERA_FORMAT_INVALID = 0xFF;

struct DEV_CAMERA_HEADER {
    uint16_t version;
    uint16_t optType;
    uint16_t devType;
    uint16_t devId;
    uint32_t len;
    uint16_t nextProto;
    uint16_t hopLimits;
} __attribute__((packed));

struct DEV_CAMERA_START_REVIEW_REQ {
    struct DEV_CAMERA_HEADER devCameraHeader;
    uint16_t width;
    uint16_t height;
    uint16_t fps;	
    DEV_CAMERA_START_REVIEW_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_START_PREVIEW_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER) + sizeof(uint16_t)*3);
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
        width  = htons(640); //default value;
        height = htons(480); //default value;
        fps    = htons(30);  //default value;
    }
} __attribute__((packed));

struct DEV_CAMERA_START_REVIEW_RSP {
    struct DEV_CAMERA_HEADER devCameraHeader;  
    DEV_CAMERA_START_REVIEW_RSP()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_START_PREVIEW_RSP);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER) + sizeof(uint16_t));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
    uint16_t result;
} __attribute__((packed));

struct DEV_CAMERA_STOP_REVIEW_REQ{
    struct DEV_CAMERA_HEADER devCameraHeader;  
    
    DEV_CAMERA_STOP_REVIEW_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_STOP_PREVIEW_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0); 
    }
} __attribute__((packed));

struct DEV_CAMERA_STOP_REVIEW_RSP {
    struct DEV_CAMERA_HEADER devCameraHeader;
    DEV_CAMERA_STOP_REVIEW_RSP()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_STOP_PREVIEW_RSP);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER) + sizeof(uint16_t));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
    uint16_t result;
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_REQ {
    struct DEV_CAMERA_HEADER devCameraHeader;
    
    DEV_CAMERA_GET_PARAM_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_PARAM_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_RSP_DATA {
    uint16_t result;
    uint8_t data[0];
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_RSP {
    struct DEV_CAMERA_HEADER devCameraHeader;
    DEV_CAMERA_GET_PARAM_RSP()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_PARAM_RSP);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_PARAM_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_REQ {
    struct DEV_CAMERA_HEADER devCameraHeader;

    DEV_CAMERA_GET_INFO_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_INFO_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_RSP_DATA {
    uint16_t result;
    uint8_t facing;
    uint16_t orientation;

} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_RSP {
    struct DEV_CAMERA_HEADER devCameraHeader;
    DEV_CAMERA_GET_INFO_RSP()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_INFO_RSP);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_INFO_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_REQ {
    struct DEV_CAMERA_HEADER devCameraHeader;

    DEV_CAMERA_GET_SIZE_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_SIZE_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER));
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_RSP_DATA {
    uint16_t result;
    uint16_t width;
    uint16_t height;

} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_RSP {
    struct DEV_CAMERA_HEADER devCameraHeader;
    DEV_CAMERA_GET_SIZE_RSP()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_GET_SIZE_RSP);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.len = htonl(sizeof(struct DEV_CAMERA_HEADER) + sizeof(uint16_t) * 3);
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_SIZE_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_SET_PARAM_REQ {
    struct DEV_CAMERA_HEADER devCameraHeader;
    uint8_t data[0];

    DEV_CAMERA_SET_PARAM_REQ()
    {
        devCameraHeader.version   = htons(0x1);
        devCameraHeader.optType   = htons(DEV_OPT_CAMERA_SET_PARAM_REQ);
        devCameraHeader.devType   = htons(0x1);
        devCameraHeader.nextProto = htons(0x0);
        devCameraHeader.hopLimits = htons(0x0);
    }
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
        const uint8_t* ptr = buffer.get();
        
        // 直接通过指针访问和类型转换读取各字段
        version   = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, version)));
        optType   = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, optType)));
        devType   = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, devType)));
        devId     = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, devId)));
        len       = ntohl(*reinterpret_cast<const uint32_t*>(ptr + offsetof(DEV_CAMERA_HEADER, len)));
        nextProto = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, nextProto)));
        hopLimits = ntohs(*reinterpret_cast<const uint16_t*>(ptr + offsetof(DEV_CAMERA_HEADER, hopLimits)));
    }
};

}

#endif
