#pragma once

#include <cstddef>
#include <iostream>
#include <memory>
#include <string>

class Session {
public:
    Session(int fd, const std::string &name, const std::string &peer)
        : m_fd(fd), m_peer(peer), m_name(name) {}

    ~Session() { std::cout << "会话 fd=" << m_fd << " 释放" << std::endl; }

    int fd() const { return m_fd; }
    const std::string &peer() const { return m_peer; }
    const std::string &name() const { return m_name; }

private:
    int m_fd;
    std::string m_peer;
    std::string m_name;
};

class SessionPool {
public:
    static constexpr std::size_t kMax = 8;

    // 显式按槽位从前到后释放，保证打印顺序与槽位顺序一致
    ~SessionPool() {
        for (std::size_t i = 0; i < kMax; ++i) {
            m_slots[i].reset();
        }
    }

    // 先查重，再找第一个空坑位；满了返回 false
    bool add(int fd, const std::string &peer) {
        for (std::size_t i = 0; i < kMax; ++i) {
            if (m_slots[i] && m_slots[i]->fd() == fd) {
                return false;
            }
        }
        for (std::size_t i = 0; i < kMax; ++i) {
            if (!m_slots[i]) {
                m_slots[i] = std::make_unique<Session>(fd, peer, peer);
                ++m_count;
                return true;
            }
        }
        return false;
    }

    // 删除后把后面的元素依次 move 前移，保持槽位连续
    bool remove(int fd) {
        for (std::size_t i = 0; i < kMax; ++i) {
            if (m_slots[i] && m_slots[i]->fd() == fd) {
                for (std::size_t j = i; j + 1 < kMax; ++j) {
                    m_slots[j] = std::move(m_slots[j + 1]);
                }
                m_slots[kMax - 1].reset();
                --m_count;
                return true;
            }
        }
        return false;
    }

    // 只返回裸指针，不转移所有权
    Session *find(int fd) const {
        for (std::size_t i = 0; i < kMax; ++i) {
            if (m_slots[i] && m_slots[i]->fd() == fd) {
                return m_slots[i].get();
            }
        }
        return nullptr;
    }

    std::size_t size() const { return static_cast<std::size_t>(m_count); }

    // 综合题广播用：按槽位遍历，空槽返回 nullptr
    Session *at(std::size_t i) const {
        return i < kMax ? m_slots[i].get() : nullptr;
    }

private:
    std::unique_ptr<Session> m_slots[kMax];
    int m_count = 0;
};
