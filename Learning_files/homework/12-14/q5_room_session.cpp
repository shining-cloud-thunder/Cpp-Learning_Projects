#include <iostream>
#include <memory>
#include <string>

// ================= 强引用版：双方都用 shared_ptr =================
class RoomStrong;

class SessionStrong {
public:
    std::shared_ptr<RoomStrong> m_room;   // 回指房间（强）
    inline static int destroyed = 0;
    ~SessionStrong() {
        ++destroyed;
        std::cout << "析构 SessionStrong" << std::endl;
    }
};

class RoomStrong {
public:
    std::shared_ptr<SessionStrong> m_session;   // 持有会话（强）
    inline static int destroyed = 0;
    ~RoomStrong() {
        ++destroyed;
        std::cout << "析构 RoomStrong" << std::endl;
    }
};

void strongDemo() {
    std::cout << "=== 强引用版 ===" << std::endl;
    std::shared_ptr<RoomStrong> room;
    {
        room = std::make_shared<RoomStrong>();
        std::shared_ptr<SessionStrong> session = std::make_shared<SessionStrong>();
        room->m_session = session;
        session->m_room = room;   // 环：RoomStrong <-> SessionStrong
        std::cout << "块内 room.use_count=" << room.use_count() << std::endl;   // 2
    }
    std::cout << "块结束 room.use_count=" << room.use_count() << std::endl;     // 仍是 2
    std::cout << "析构次数：Session=" << SessionStrong::destroyed
              << " Room=" << RoomStrong::destroyed << "（泄漏）" << std::endl;
}

// ================= weak_ptr 版：回指改成弱引用 =================
class RoomWeak;

class SessionWeak {
public:
    std::weak_ptr<RoomWeak> m_room;   // 只观察，不增加强计数
    inline static int destroyed = 0;
    ~SessionWeak() {
        ++destroyed;
        std::cout << "析构 SessionWeak" << std::endl;
    }
};

class RoomWeak {
public:
    std::shared_ptr<SessionWeak> m_session;
    inline static int destroyed = 0;
    ~RoomWeak() {
        m_session.reset();   // 先放掉会话，使析构顺序为 Session → Room
        ++destroyed;
        std::cout << "析构 RoomWeak" << std::endl;
    }
};

void weakDemo() {
    std::cout << "=== weak_ptr 版 ===" << std::endl;
    {
        std::shared_ptr<RoomWeak> room = std::make_shared<RoomWeak>();
        std::shared_ptr<SessionWeak> session = std::make_shared<SessionWeak>();
        room->m_session = session;
        session->m_room = room;   // 只加弱计数

        std::cout << "块内 room.use_count=" << room.use_count() << std::endl;   // 1
        if (std::shared_ptr<RoomWeak> locked = session->m_room.lock()) {
            std::cout << "lock() 成功，房间还活着" << std::endl;
        }
    }   // 块结束：RoomWeak、SessionWeak 都能正常析构
    std::cout << "析构次数：Session=" << SessionWeak::destroyed
              << " Room=" << RoomWeak::destroyed << std::endl;
}

int main() {
    strongDemo();
    weakDemo();
    return 0;
}
