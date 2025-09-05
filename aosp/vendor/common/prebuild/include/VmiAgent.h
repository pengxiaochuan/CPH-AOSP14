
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
#include "PacketQueue.h"

namespace android {

constexpr static uint32_t MAX_PACKET_SIZE = (10 * 1024 * 1024);
constexpr static uint32_t PACKET_HEADER_SIZE = (16);

class VmiAgent {
public:
    VmiAgent();
    ~VmiAgent();
    int Init(const std::string&);
    static std::shared_ptr<VmiAgent> GetInstance();
    std::unique_ptr<uint8_t[]> WaitForMessage(int id, MsgType type, size_t& size, int32_t timeout = 5000);
    int Write(const uint8_t* buffer, size_t size);
    void InitQueue(int, MsgType);
    void EnQueue(int, MsgType, std::unique_ptr<uint8_t[]>, size_t);
    int GetClientNum() { return m_clientNum.load(); }

private:
    void StateHandler(const std::string&);
    void IOThread();
    int InitServerFd();
    uint64_t GetCurrentTimeMs();
    void ProcessData();
    int Read(uint8_t *buffer, size_t size);

    std::string m_unixSocketName;
    std::mutex m_lock;
    std::thread* m_ioThread{nullptr};
    std::atomic_bool m_threadRun{false};
    std::atomic_bool m_connected{false};
    std::atomic_int_fast32_t m_clientNum{0};
    int m_serverFd{-1};
    int m_clientFd{-1};
    std::atomic_uint_fast64_t m_lastTime{0};
    std::atomic_uint_fast32_t m_messageCount{0};
    static std::shared_ptr<VmiAgent> g_instance;
    static std::mutex g_instanceLock;
    std::map<std::pair<int, MsgType>, PacketQueue> m_packetMap;
    std::mutex m_packetMapLock;
};

}

#endif
