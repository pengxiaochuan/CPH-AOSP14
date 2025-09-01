/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: VmiAgent接收队列的包装类，带有退出机制避免锁销毁后访问
 */

#ifndef PACKET_QUEUE_H
#define PACKET_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <cstdint>
#include <chrono>

namespace android {

constexpr static uint32_t PUBLIC_QUEUE_ID = 0xFF;

class PacketQueue {
private:
    // 包装缓冲区及其大小的结构体
    struct BufferWithSize {
        std::unique_ptr<uint8_t[]> buffer;
        size_t size;
    };

public:
    PacketQueue() : m_running(true) {}
    ~PacketQueue() {
        // 析构时设置退出标志并唤醒所有等待线程
        stop();
    }

    // 禁止拷贝和移动，避免锁和条件变量的不安全操作
    PacketQueue(const PacketQueue&) = delete;
    PacketQueue& operator=(const PacketQueue&) = delete;
    PacketQueue(PacketQueue&&) = delete;
    PacketQueue& operator=(PacketQueue&&) = delete;

    // 入队操作 - 保存缓冲区大小
    // 当队列已停止时，忽略入队操作
    void enqueue(std::unique_ptr<uint8_t[]> buffer, size_t size) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_running) {  // 只有运行中才处理入队
            m_queue.push({std::move(buffer), size});
            m_cond.notify_one();
        }
    }

    // 出队操作（阻塞模式） - 返回缓冲区大小
    // 当队列已停止时，返回空指针
    std::unique_ptr<uint8_t[]> dequeue(size_t& outSize) {
        std::unique_lock<std::mutex> lock(m_mutex);
        // 等待队列非空或已停止
        m_cond.wait(lock, [this] { return !m_queue.empty() || !m_running; });
        
        // 如果队列已停止，直接返回空
        if (!m_running) {
            outSize = 0;
            return nullptr;
        }
        
        auto item = std::move(m_queue.front());
        m_queue.pop();
        outSize = item.size;
        return std::move(item.buffer);
    }

    // 出队操作（带超时） - 返回缓冲区大小
    // 当队列已停止时，返回空指针
    std::unique_ptr<uint8_t[]> dequeue(size_t& outSize, std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(m_mutex);
        // 等待队列非空、已停止或超时
        if (!m_cond.wait_for(lock, timeout, [this] { return !m_queue.empty() || !m_running; })) {
            outSize = 0;
            return nullptr; // 超时
        }
        
        // 如果队列已停止，直接返回空
        if (!m_running) {
            outSize = 0;
            return nullptr;
        }
        
        auto item = std::move(m_queue.front());
        m_queue.pop();
        outSize = item.size;
        return std::move(item.buffer);
    }

    // 停止队列，唤醒所有等待线程，后续操作将被忽略
    void stop() {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_running) {
            m_running = false;
            m_cond.notify_all(); // 唤醒所有等待的线程
        }
    }

    // 清空队列内容
    void clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        while (!m_queue.empty()) {
            m_queue.pop();
        }
        m_cond.notify_all(); // 唤醒所有等待的线程
    }

    // 检查队列是否为空
    bool empty() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.empty();
    }

    // 获取队列大小
    size_t size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.size();
    }

private:
    std::queue<BufferWithSize> m_queue;
    mutable std::mutex m_mutex;       //  mutable允许在const函数中加锁
    std::condition_variable m_cond;   // 条件变量用于等待/通知机制
    bool m_running;                   // 运行状态标志，控制队列生命周期
};

} // namespace android

#endif // PACKET_QUEUE_H

