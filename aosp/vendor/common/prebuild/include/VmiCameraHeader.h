/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: VMi消息头定义
 */

#ifndef VMI_CAMERA_HEADER_H
#define VMI_CAMERA_HEADER_H

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <arpa/inet.h>

#include "VmiMsgHeader.h"

namespace android {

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

struct DEV_CAMERA_START_REVIEW_REQ : public DEV_VMI_HEADER {
    uint16_t width;
    uint16_t height;
    uint16_t fps;	
    DEV_CAMERA_START_REVIEW_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_START_PREVIEW_REQ);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER) + sizeof(uint16_t)*3);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
        this->width  = htons(640); //default value;
        this->height = htons(480); //default value;
        this->fps    = htons(30);  //default value;
    }
} __attribute__((packed));

struct DEV_CAMERA_START_REVIEW_RSP : public DEV_VMI_HEADER {
    DEV_CAMERA_START_REVIEW_RSP()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_START_PREVIEW_RSP);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER) + sizeof(uint16_t));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
    uint16_t result;
} __attribute__((packed));

struct DEV_CAMERA_STOP_REVIEW_REQ : public DEV_VMI_HEADER {
    DEV_CAMERA_STOP_REVIEW_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_STOP_PREVIEW_REQ);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0); 
    }
} __attribute__((packed));

struct DEV_CAMERA_STOP_REVIEW_RSP : public DEV_VMI_HEADER {
    DEV_CAMERA_STOP_REVIEW_RSP()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_STOP_PREVIEW_RSP);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER) + sizeof(uint16_t));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
    uint16_t result;
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_REQ : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_PARAM_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_PARAM_REQ);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_RSP_DATA {
    uint16_t result;
    uint8_t data[0];
} __attribute__((packed));

struct DEV_CAMERA_GET_PARAM_RSP : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_PARAM_RSP()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_PARAM_RSP);
        this->devType   = htons(0x1);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_PARAM_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_REQ : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_INFO_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_INFO_REQ);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_RSP_DATA {
    uint16_t result;
    uint8_t facing;
    uint16_t orientation;

} __attribute__((packed));

struct DEV_CAMERA_GET_INFO_RSP : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_INFO_RSP()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_INFO_RSP);
        this->devType   = htons(0x1);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_INFO_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_REQ : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_SIZE_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_SIZE_REQ);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_RSP_DATA {
    uint16_t result;
    uint16_t width;
    uint16_t height;

} __attribute__((packed));

struct DEV_CAMERA_GET_SIZE_RSP : public DEV_VMI_HEADER {
    DEV_CAMERA_GET_SIZE_RSP()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_GET_SIZE_RSP);
        this->devType   = htons(0x1);
        this->len = htonl(sizeof(struct DEV_VMI_HEADER) + sizeof(struct DEV_CAMERA_GET_SIZE_RSP_DATA));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
    struct DEV_CAMERA_GET_SIZE_RSP_DATA* rspData;
} __attribute__((packed));

struct DEV_CAMERA_SET_PARAM_REQ : public DEV_VMI_HEADER {
    uint8_t data[0];

    DEV_CAMERA_SET_PARAM_REQ()
    {
        this->version   = htons(0x1);
        this->optType   = htons(DEV_OPT_CAMERA_SET_PARAM_REQ);
        this->devType   = htons(0x1);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

}

#endif
