
#include "radixHeap.h"


#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cstdint>

using namespace std;

struct TestNode {
    uint32_t id;
    TWeight weight;
};

TWeight GetKey(const TestNode& node) {
    return node.weight;
}

int main() {

    constexpr uint32_t TEST_COUNT = 10000;

    TRadixHeap<TestNode> heap;

    mt19937 rng(123456);

    // 其他元素全部大于1000
    uniform_int_distribution<uint32_t> dist(1000, UINT32_MAX);

    vector<TWeight> keys;

    // 1. 插入一个明确知道的最小值
    TWeight knownMin = 111;

    heap.Push({ 0, knownMin }, knownMin);
    keys.push_back(knownMin);


    // 2. 再插入9999个随机值
    for (uint32_t i = 2; i < TEST_COUNT; i++) {

        TWeight key = dist(rng);

        heap.Push({ i, key }, key);
        keys.push_back(key);
    }

    // 3. 计算队列当前实际最小值
    TWeight expectedMin = *min_element(
        keys.begin(), keys.end()
    );
    TWeight curlast = heap.GetLast();
    // 4. 获取RadixHeap返回的最小值
    TWeight peekMin = heap.PeekKey(GetKey);

    // 5. 打印PeekKey结果
    cout << "==============================" << endl;
    cout << "队列元素数量: " << TEST_COUNT << endl;
    cout << "我知道的最小值: " << expectedMin << endl;
    cout << "PeekKey返回值:  " << peekMin << endl;

    if (expectedMin == peekMin) {
        cout << "[PASS] PeekKey正确！" << endl;
    }
    else {
        cout << "[FAIL] PeekKey错误！" << endl;
    }

    // 6. Pop最小值
    TestNode popped = heap.Pop(GetKey);

    // 7. 查看Pop之后的Last
    TWeight last = heap.GetLast();
    cout << "Pop之前的Last: " << curlast << endl;
    cout << "Pop弹出的值:   " << popped.weight << endl;
    cout << "Pop之后的Last: " << last << endl;
    cout << "Last是否等于123: "
        << (last == 123 ? "YES" : "NO") << endl;

    cout << "==============================" << endl;
    return 0;
}
