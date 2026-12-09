// 题目三：运算符重载
#include "../net_class_integration/net_class_integration.hpp"

class Packet {
private:
    std::string m_data;
    uint32_t m_seq;

public:
    Packet(uint32_t seq = 0) : m_seq(seq) {}

    Packet& operator+=(const std::string &chunk) {
        m_data += chunk;
        return *this;
    }

    char& operator[](int index) { return m_data[index]; }
    const char& operator[](int index) const { return m_data[index]; }

    int size() const { return static_cast<int>(m_data.size()); }
    const std::string& data() const { return m_data; }
};

std::ostream& operator<<(std::ostream &os, const Packet &p) {
    os << p.data();
    return os;
}

// 对照模板里的 printAddr
bool is_same_addr(const TcpAddress &a, const TcpAddress &b) {
    return a == b;
}

void print_addr(const TcpAddress &addr) {
    std::cout << "监听地址：" << addr << std::endl;
}

int main() {
    TcpAddress a;
    a.set_ip("127.0.0.1");
    a.set_port(8080);

    TcpAddress b;
    b.set_ip("127.0.0.1");
    b.set_port(8080);

    TcpAddress c;
    c.set_ip("127.0.0.1");
    c.set_port(8081);

    std::cout << "a == b: " << (a == b) << std::endl;
    std::cout << "a != c: " << (a != c) << std::endl;
    std::cout << "a < c: " << (a < c) << std::endl;
    std::cout << "is_same_addr(a, b): " << is_same_addr(a, b) << std::endl;
    print_addr(a);

    Packet p;
    p += "GET";
    p += " /";
    std::cout << p << std::endl; // GET /

    p[0] = 'g';
    std::cout << p << std::endl; // gET /

    const Packet cp = p;
    char ch = cp[0]; // const 对象调用 const 版 operator[]
    std::cout << "cp[0]: " << ch << std::endl;
    // cp[0] = 'x'; // 这里必须编译报错：const 版本返回 const char&，不能修改

    return 0;
}
