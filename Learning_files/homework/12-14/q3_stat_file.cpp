#include <fstream>
#include <iostream>
#include <string>

struct FileStat {
    int lines = 0;
    long long bytes = 0;
    std::string longestLine;
};

FileStat statFile(const std::string &path) {
    FileStat st;
    std::ifstream fin(path);
    if (!fin.is_open()) {
        return st;   // 文件不存在：返回空统计，不崩
    }

    // 关键：先定位到末尾取大小，再必须 seekg 回开头，否则后面读出来 0 行
    fin.seekg(0, std::ios::end);
    st.bytes = static_cast<long long>(fin.tellg());
    fin.seekg(0, std::ios::beg);

    std::string line;
    while (std::getline(fin, line)) {
        ++st.lines;
        if (line.size() > st.longestLine.size()) {
            st.longestLine = line;
        }
    }
    return st;
}

int main() {
    const std::string path = "logs/hyper.log";
    FileStat st = statFile(path);

    if (st.lines == 0) {
        std::cout << "文件不存在或为空：" << path << std::endl;
        return 1;
    }

    // 再扫一遍，只为找到最长行的行号（FileStat 里没有这个字段）
    int longestNo = 0;
    {
        std::ifstream fin(path);
        std::string line;
        int no = 0;
        while (std::getline(fin, line)) {
            ++no;
            if (line == st.longestLine) {
                longestNo = no;
                break;
            }
        }
    }

    std::cout << "文件：" << path << std::endl;
    std::cout << "行数：" << st.lines << std::endl;
    std::cout << "字节：" << st.bytes << std::endl;
    std::cout << "最长行（第 " << longestNo << " 行，"
              << st.longestLine.size() << " 字节）：" << st.longestLine << std::endl;
    return 0;
}
