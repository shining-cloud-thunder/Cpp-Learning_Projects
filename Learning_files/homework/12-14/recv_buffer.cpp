#include <cstring>
#include <iostream>
#include <memory>

class RecvBuffer {
public:
    explicit RecvBuffer(int capacity)
        : m_capacity(capacity), m_buf(std::make_unique<char[]>(capacity)) {
        std::cout << "初始容量：" << m_capacity << std::endl;
    }

    // 容量不够就按 2 倍扩容：申请新数组 → 拷贝旧数据 → 旧数组自动 delete[]
    void ensure(int need) {
        if (need <= m_capacity) {
            return;
        }
        int newCap = m_capacity > 0 ? m_capacity : 1;
        while (newCap < need) {
            newCap *= 2;
        }
        std::cout << "扩容：" << m_capacity << " -> " << newCap << std::endl;

        std::unique_ptr<char[]> bigger = std::make_unique<char[]>(newCap);
        std::memcpy(bigger.get(), m_buf.get(), static_cast<std::size_t>(m_capacity));
        m_buf = std::move(bigger);   // 旧的 unique_ptr<char[]> 离开作用域，自动用 delete[] 释放
        m_capacity = newCap;
    }

    int capacity() const { return m_capacity; }

private:
    int m_capacity;
    std::unique_ptr<char[]> m_buf;   // 注意：unique_ptr<T[]> 析构时用的是 delete[]
};

int main() {
    RecvBuffer buf(8);
    buf.ensure(20);
    buf.ensure(50);
    buf.ensure(10);   // 容量够，不扩容
    std::cout << "最终容量：" << buf.capacity() << std::endl;
    return 0;
}
