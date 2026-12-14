#pragma once
#include <cassert>
#include <set>
#include <new>
#include <random>
#include <sstream>
#include <type_traits>
inline std::mt19937 engine;
inline std::set<void*> live;
inline int allocated, released, destroyed, failAt;
inline int coefficient = 2, heroFactor = 4;
struct Audit {
    static void* operator new(std::size_t size) {
        if (allocated + 1 == failAt) throw std::bad_alloc();
        void* p = ::operator new(size);
        assert(live.insert(p).second);
        ++allocated;
        return p;
    }
    static void operator delete(void* p) noexcept {
        assert(live.erase(p) == 1);
        ++released;
        ::operator delete(p);
    }
    ~Audit() {
        if (live.count(this)) ++destroyed;
    }
};
