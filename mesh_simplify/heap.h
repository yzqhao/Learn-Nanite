#pragma once
#include <util/types.h>
#include <vector>
#include <unordered_map>
#include <optional>
#include <cassert>

class Heap {
    std::vector<std::pair<f32, u32>> heap; // (key, index)
    std::vector<std::optional<u32>> heap_indexes; // index -> position in heap

    void push_up(u32 i);
    void push_down(u32 i);
public:
    Heap() = default;
    Heap(u32 _num_index) { resize(_num_index); }
    ~Heap() = default;

    void free() {
        heap.clear();
        heap_indexes.clear();
    }
    void resize(u32 _num_index);

    f32 get_key(u32 idx);
    void clear();
    bool empty() { return heap.empty(); }
    bool is_present(u32 idx) {
        return idx < heap_indexes.size() && heap_indexes[idx].has_value();
    }
    u32 top();
    void pop();
    void add(f32 key, u32 idx);
    void update(f32 key, u32 idx);
    void remove(u32 idx);
};
