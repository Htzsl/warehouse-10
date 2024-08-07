#include <iostream>
#include "Vector.h"
using namespace bit;

// ²âÊÔ´úÂë
int main() {
    bit::vector<int> v;

    for (int i = 0; i < 10; ++i) {
        v.push_back(i + 1);
    }
    std::cout << "Size: " << v.size() << ", Capacity: " << v.capacity() << std::endl;

    v.reserve(100);
    v.resize(20, 5);
    std::cout << "Size: " << v.size() << ", Capacity: " << v.capacity() << std::endl;

    v.reserve(50);
    v.resize(5);
    std::cout << "Size: " << v.size() << ", Capacity: " << v.capacity() << std::endl;

    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    return 0;
}
