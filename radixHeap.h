#pragma once



#include <bit>
#include <vector>

using namespace std;
using TWeight = uint32_t;
/**
 * 单调优先队列(radix heap), 仅限pop值单调不减的场合(Dijkstra)。
 * 按与Last的最高不同位分桶, 不做全序: push无比较, pop只在桶变空时整桶重分配一次。
 * 比二叉堆快在: 无依赖数据的分支, 同桶元素连续存放
 */
template<typename T>
class TRadixHeap {
public:
	//TWeight是uint32: 等值桶 + 32个位桶, 再留一格给bit_width上界
	static constexpr uint32_t BucketCount = 34;

	void Clear() {
		for (auto& b : Buckets) b.clear();
		Last = 0;
		Count = 0;
	}

	//给每个桶留点容量, 免得反复分配
	void Reserve(uint32_t perBucket) {
		for (auto& b : Buckets) b.reserve(perBucket);
	}

	bool Empty() const { return Count == 0; }

	// 获取当前Last，供测试或调试使用
	TWeight GetLast() const {
		return Last;
	}

	TWeight PeekKey(TWeight(*keyOf)(const T&)) const {
		//桶0非空，所有元素的权重都等于Last
		if (!Buckets[0].empty()) return Last;

		//找到最低的非空桶
		uint32_t idx = 1;
		while (idx < BucketCount && Buckets[idx].empty()) idx++;

		//找到该桶中的最小key
		const vector<T>& bucket = Buckets[idx];
		TWeight minKey = keyOf(bucket[0]);
		for (size_t i = 1; i < bucket.size(); i++) {
			TWeight k = keyOf(bucket[i]);
			if (k < minKey) minKey = k;
		}

		return minKey;
	}

	void Push(const T& value, TWeight key) {
		Buckets[bucketOf(key)].push_back(value);
		Count++;
	}

	//取最小: 桶0非空直接取; 否则用最低非空桶的最小key更新Last并整桶重分配
	T Pop(TWeight(*keyOf)(const T&)) {
		if (!Buckets[0].empty()) {
			T ret = Buckets[0].back();
			Buckets[0].pop_back();
			Count--;
			return ret;
		}

		uint32_t idx = 1;
		while (idx < BucketCount && Buckets[idx].empty()) idx++;

		//找这桶里最小的key, 它就是全局最小
		vector<T>& bucket = Buckets[idx];
		TWeight    minKey = keyOf(bucket[0]);
		for (size_t i = 1; i < bucket.size(); i++) {
			TWeight k = keyOf(bucket[i]);
			if (k < minKey) minKey = k;
		}

		Last = minKey;

		//重分配: 换了Last之后桶号会变小
		Scratch.swap(bucket);
		bucket.clear();
		for (const T& v : Scratch) Buckets[bucketOf(keyOf(v))].push_back(std::move(v));
		Scratch.clear();

		T ret = Buckets[0].back();
		Buckets[0].pop_back();
		Count--;
		return ret;
	}

private:
	//key与Last的最高不同位决定桶号: 相等落桶0, 否则bit_width(key^Last)在1..32
	uint32_t bucketOf(TWeight key) const {
		TWeight x = key ^ Last;
		return x == 0 ? 0 : (uint32_t)std::bit_width(x);
	}

	vector<T> Buckets[BucketCount];
	vector<T> Scratch;          //重分配的临时区, 复用免得每次分配
	TWeight   Last = 0;        //已弹出的最大key, 单调不减
	uint32_t  Count = 0;
};
