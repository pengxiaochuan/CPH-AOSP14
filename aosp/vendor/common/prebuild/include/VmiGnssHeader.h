/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: VmiLocation消息头定义
 */

#ifndef VMI_LOCATION_HEADER_H
#define VMI_LOCATION_HEADER_H

#include "VmiMsgHeader.h"

namespace android {

namespace gnss {

const MsgType DEV_OPT_GNSS_LOCATION_START_REQ = 0x0;
const MsgType DEV_OPT_GNSS_LOCATION_STOP_REQ = 0X1;
const MsgType DEV_OPT_GNSS_LOCATION_DATA_REQ = 0x2;
const MsgType DEV_OPT_GNSS_MEASUREMENT_START_REQ = 0x3;
const MsgType DEV_OPT_GNSS_MEASUREMENT_STOP_REQ = 0x4;
const MsgType DEV_OPT_GNSS_MEASUREMENT_DATA_REQ = 0x5;

const MsgType DEV_OPT_GNSS_LOCATION_DATA_LIST_REQ = 0x6;
const MsgType DEV_OPT_GNSS_TRAJECTORY_FILE_ADD_REQ = 0x7;
const MsgType DEV_OPT_GNSS_TRAJECTORY_FILE_DEL_REQ = 0x8;
const MsgType DEV_OPT_GNSS_MEASUREMENT_DATA_LIST_REQ = 0x9;
const MsgType DEV_OPT_GNSS_MEASUREMENT_FILE_SET_REQ = 0x10;

const MsgType DEV_OPT_GNSS_VERSION_RESPONSE = 0x100;
const MsgType DEV_OPT_GNSS_DATA_RESPONSE = 0x101;

const uint8_t MEASUREMENTS_MAX_NUM = 64;

const DevId GNSS_LOCATION = 0x0;
const DevId GNSS_MEASUREMENT = 0x1;
const DevId GNSS_GPX = 0x2;

const uint16_t DEV_LOCATION = 0x4;

enum VmiGnssErrors {
    GNSS_SUCCESS = 0,
    GNSS_DISABLED,
    GNSS_RESPONSE_TIME_OUT,
    GNSS_RESPONSE_NO_DATA,
    GNSS_RESPONSE_WRONG_VERSION,
    GNSS_INVALID_LOCATION_COORD_ERR,
    GNSS_INVALID_TRAJECTORY_FILE_ERR,
    GNSS_INVALID_MEASUREMENT_DATA_ERR,
    GNSS_INVALID_DATA_VERSIONS_ERR,
    GPX_FILE_OPEN_FAILED,
    GPX_FILE_SIZE_EXCEED,
    GPX_FILE_EXTENSION_ERROR,
    GPX_XML_PARSING_ERROR,
    GPX_XML_NO_ELEMENTS,
    GPX_UNSUPPORTED_VERSION,
    GPX_NO_TRACKS,
    GPX_INVALID_WAYPOINT,
    GPX_NOT_PLAYING,
    MEASUREMENT_FILE_OPEN_FAILED,
    MEASUREMENT_PARSE_JSON_FAILED,
    MEASUREMENT_MISSING_ELEMENT,
    MEASUREMENT_INVALID_PARAM,
    FIFO_INJECTION_PRIORITY_OVERRIDE_ERR,
};

enum GnssMeasurementVersions {
    MEASUREMENT_V1 = 1,
    MEASUREMENT_V2 = 1 << 1,
};

enum GnssDataSource {
    CMD,
    CME,
    BINDER,
    INIT,
};

struct GnssClock_V1 {
    uint16_t flags;
    int16_t leapSecond;
    int64_t timeNs;
    double timeUncertaintyNs;
    int64_t fullBiasNs;
    double biasNs;
    double biasUncertaintyNs;
    double driftNsps;
    double driftUncertaintyNsps;
    uint32_t hwClockDiscontinuityCount;
} __attribute__((packed));

struct GnssMeasurement_V1 {
    uint32_t flags;
    int16_t svid;
    uint8_t constellation;
    double timeOffsetNs;
    uint32_t state;
    int64_t receivedSvTimeInNs;
    int64_t receivedSvTimeUncertaintyInNs;
    double cN0Dbhz;
    double pseudorangeRateMps;
    double pseudorangeRateUncertaintyMps;
    uint16_t accumulatedDeltaRangeState;
    double accumulatedDeltaRangeM;
    double accumulatedDeltaRangeUncertaintyM;
    float carrierFrequencyHz;
    int64_t carrierCycles;
    double carrierPhase;
    double carrierPhaseUncertainty;
    uint8_t multipathIndicator;
    double snrDb;
} __attribute__((packed));

struct GnssMeasurementPacket_V1 {
    GnssClock_V1 clock;
    uint8_t count;
    GnssMeasurement_V1 measurements[MEASUREMENTS_MAX_NUM];
} __attribute__((packed));

enum GnssConstellationType_V2 {
    UNKNOWN = 0,
    GPS = 1,
    SBAS = 2,
    GLONASS = 3,
    QZSS = 4,
    BEIDOU = 5,
    GALILEO = 6,
    IRNSS = 7,
};

enum CodeType_V2 {
    // const @utf8InCpp String CODE_TYPE_UNKNOWN = "UNKNOWN";
    CODE_TYPE_UNKNOWN = 0,
    // const @utf8InCpp String CODE_TYPE_A = "A";
    CODE_TYPE_A = 1,
    // const @utf8InCpp String CODE_TYPE_B = "B";
    CODE_TYPE_B = 2,
    // const @utf8InCpp String CODE_TYPE_C = "C";
    CODE_TYPE_C = 3,
    // const @utf8InCpp String CODE_TYPE_D = "D";
    CODE_TYPE_D = 4,
    // const @utf8InCpp String CODE_TYPE_I = "I";
    CODE_TYPE_I = 5,
    // const @utf8InCpp String CODE_TYPE_L = "L";
    CODE_TYPE_L = 6,
    // const @utf8InCpp String CODE_TYPE_M = "M";
    CODE_TYPE_M = 7,
    // const @utf8InCpp String CODE_TYPE_N = "N";
    CODE_TYPE_N = 8,
    // const @utf8InCpp String CODE_TYPE_P = "P";
    CODE_TYPE_P = 9,
    // const @utf8InCpp String CODE_TYPE_Q = "Q";
    CODE_TYPE_Q = 10,
    // const @utf8InCpp String CODE_TYPE_S = "S";
    CODE_TYPE_S = 11,
    // const @utf8InCpp String CODE_TYPE_W = "W";
    CODE_TYPE_W = 12,
    // const @utf8InCpp String CODE_TYPE_X = "X";
    CODE_TYPE_X = 13,
    // const @utf8InCpp String CODE_TYPE_Y = "Y";
    CODE_TYPE_Y = 14,
    // const @utf8InCpp String CODE_TYPE_Z = "Z";
    CODE_TYPE_Z = 15,
};

struct GnssSignalType_V2 {
    uint8_t constellation;  // @see GnssConstellationType_V2
    double carrierFrequencyHz;
    uint8_t codeType;  // @see CodeType
} __attribute__((packed));

struct GnssClock_V2 : public GnssClock_V1 {
    GnssSignalType_V2 referenceSignalTypeForIsb;
} __attribute__((packed));

struct GnssMeasurement_V2 : public GnssMeasurement_V1 {
    GnssSignalType_V2 signalType;
    double basebandCN0DbHz;
    double agcLevelDb;
    double fullInterSignalBiasNs;
    double fullInterSignalBiasUncertaintyNs;
    double satelliteInterSignalBiasNs;
    double satelliteInterSignalBiasUncertaintyNs;
} __attribute__((packed));

struct GnssMeasurementPacket_V2 {
    GnssClock_V2 clock;
    uint8_t count;
    GnssMeasurement_V2 measurements[MEASUREMENTS_MAX_NUM];
} __attribute__((packed));

struct DEV_GNSS_LOCATION_START_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_LOCATION_START_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_LOCATION_START_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_LOCATION);
        this->len = htonl(sizeof(struct DEV_GNSS_LOCATION_START_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_LOCATION_STOP_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_LOCATION_STOP_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_LOCATION_STOP_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_LOCATION);
        this->len = htonl(sizeof(struct DEV_GNSS_LOCATION_STOP_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_LOCATION_DATA_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_LOCATION_DATA_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_LOCATION_DATA_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_LOCATION);
        this->len = htonl(sizeof(struct DEV_GNSS_LOCATION_DATA_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_MEASUREMENT_START_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_MEASUREMENT_START_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_MEASUREMENT_START_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_MEASUREMENT);
        this->len = htonl(sizeof(struct DEV_GNSS_MEASUREMENT_START_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_MEASUREMENT_STOP_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_MEASUREMENT_STOP_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_MEASUREMENT_STOP_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_MEASUREMENT);
        this->len = htonl(sizeof(struct DEV_GNSS_MEASUREMENT_STOP_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_MEASUREMENT_DATA_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_MEASUREMENT_DATA_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_MEASUREMENT_DATA_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_MEASUREMENT);
        this->len = htonl(sizeof(struct DEV_GNSS_MEASUREMENT_DATA_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_LOCATION_DATA_LIST_REQ : public DEV_VMI_HEADER {

    DEV_GNSS_LOCATION_DATA_LIST_REQ()
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_LOCATION_DATA_LIST_REQ);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(GNSS_MEASUREMENT);
        this->len = htonl(sizeof(struct DEV_GNSS_LOCATION_DATA_LIST_REQ));
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_VERSION_RESPONSE : public DEV_VMI_HEADER {

    DEV_GNSS_VERSION_RESPONSE(DevId devId, int respLen)
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_VERSION_RESPONSE);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(devId);
        this->len = htonl(sizeof(struct DEV_GNSS_VERSION_RESPONSE) + respLen);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

struct DEV_GNSS_DATA_RESPONSE : public DEV_VMI_HEADER {

    DEV_GNSS_DATA_RESPONSE(DevId devId, int respLen)
    {
        this->version = htons(0x1);
        this->optType = htons(DEV_OPT_GNSS_DATA_RESPONSE);
        this->devType = htons(DEV_LOCATION);
        this->devId = htons(devId);
        this->len = htonl(sizeof(struct DEV_GNSS_DATA_RESPONSE) + respLen);
        this->nextProto = htons(0x0);
        this->hopLimits = htons(0x0);
    }
} __attribute__((packed));

}  // namespace gnss

}  // namespace android

#endif  // VMI_LOCATION_HEADER_H

