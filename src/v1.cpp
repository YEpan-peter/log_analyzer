#include <iostream>
#include <fstream>   // 文件读写
#include <string>
#include <unordered_map> // 哈希表，用来计数

int main() {
    std::ifstream file("./data/access.log"); // 打开文件
    if (!file) {
        std::cerr << "无法打开 access.log" << std::endl;
        return 1;
    }

    std::unordered_map<std::string, int> urlCount; // key=URL, value=次数
    std::string line;
    while (std::getline(file, line)) {  // 每次读一行
        // CLF格式： ... "GET /path HTTP/1.1" ...
        // 简单策略：找引号内的部分，再取第二个字段
        size_t firstQuote = line.find('"');
        size_t secondQuote = line.find('"', firstQuote + 1);
        if (firstQuote == std::string::npos || secondQuote == std::string::npos)
            continue;   // 格式不符，跳过

        std::string request = line.substr(firstQuote + 1, secondQuote - firstQuote - 1);
        // request 像这样： "GET /index.html HTTP/1.1"
        // 分解为 方法 路径 协议
        size_t space1 = request.find(' ');
        size_t space2 = request.find(' ', space1 + 1);
        if (space1 == std::string::npos || space2 == std::string::npos)
            continue;

        std::string url = request.substr(space1 + 1, space2 - space1 - 1);
        urlCount[url]++;   // 计数
    }

    // 输出结果
    std::cout << "URL 出现次数统计：" << std::endl;
    for (const auto& pair : urlCount) {
        std::cout << pair.second << " 次  " << pair.first << std::endl;
    }

    return 0;
}
