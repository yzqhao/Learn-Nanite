#include "heap.h"
#include <memory>
#include <assert.h>

// ============== Heap Implementation ==============

void Heap::push_up(u32 i) {
    while (i > 0) {
        u32 parent = (i - 1) >> 1;
        if (heap[i].first < heap[parent].first) {
            std::swap(heap[i], heap[parent]);
            heap_indexes[heap[i].second] = i;
            heap_indexes[heap[parent].second] = parent;
            i = parent;
        } else {
            break;
        }
    }
}

void Heap::push_down(u32 i) {
    u32 n = static_cast<u32>(heap.size());
    while (true) {
        u32 left = (i << 1) + 1;
        u32 right = left + 1;
        u32 smallest = i;

        if (left < n && heap[left].first < heap[smallest].first) {
            smallest = left;
        }
        if (right < n && heap[right].first < heap[smallest].first) {
            smallest = right;
        }

        if (smallest != i) {
            std::swap(heap[i], heap[smallest]);
            heap_indexes[heap[i].second] = i;
            heap_indexes[heap[smallest].second] = smallest;
            i = smallest;
        } else {
            break;
        }
    }
}

void Heap::resize(u32 _num_index) {
    free();
    heap_indexes.resize(_num_index);
    heap.reserve(_num_index);
}

void Heap::clear() {
    heap.clear();
    for (auto& idx : heap_indexes) {
        idx.reset();
    }
}

u32 Heap::top() {
    assert(!heap.empty());
    return heap[0].second;
}

void Heap::pop() {
    assert(!heap.empty());

    u32 idx = heap[0].second;
    heap_indexes[idx].reset();

    if (heap.size() == 1) {
        heap.pop_back();
        return;
    }

    heap[0] = heap.back();
    heap.pop_back();
    heap_indexes[heap[0].second] = 0;
    push_down(0);
}

void Heap::add(f32 key, u32 idx) {
    assert(!is_present(idx));

    heap_indexes[idx] = static_cast<u32>(heap.size());
    heap.emplace_back(key, idx);
    push_up(static_cast<u32>(heap.size() - 1));
}

void Heap::update(f32 key, u32 idx) {
    assert(is_present(idx));

    u32 i = heap_indexes[idx].value();
    f32 old_key = heap[i].first;
    heap[i].first = key;

    if (key < old_key) {
        push_up(i);
    } else {
        push_down(i);
    }
}

void Heap::remove(u32 idx) {
    assert(is_present(idx));

    u32 i = heap_indexes[idx].value();
    f32 old_key = heap[i].first;
    heap_indexes[idx].reset();

    if (i == heap.size() - 1) {
        heap.pop_back();
        return;
    }

    heap[i] = heap.back();
    heap.pop_back();
    heap_indexes[heap[i].second] = i;

    f32 new_key = heap[i].first;
    if (new_key < old_key) {
        push_up(i);
    } else {
        push_down(i);
    }
}

f32 Heap::get_key(u32 idx) {
    assert(is_present(idx));
    return heap[heap_indexes[idx].value()].first;
}
