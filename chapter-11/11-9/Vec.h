#ifndef GUARD_11_9_VEC_H
#define GUARD_11_9_VEC_H

#include <algorithm>
#include <cstddef>
#include <memory>

enum class Growth { doubling, plus_one };

// 从 11-7 的 Vec 保留本实验用到的部分。两种策略共用同一套插入和复制代码。
template<class T>
class Vec {
public:
    typedef std::size_t size_type;
    typedef T* iterator;

    explicit Vec(Growth policy = Growth::doubling) : policy(policy) {}
    Vec(const Vec&) = delete;
    Vec& operator=(const Vec&) = delete;
    ~Vec() { uncreate(); }

    size_type size() const { return data ? avail - data : 0; }
    size_type capacity() const { return data ? limit - data : 0; }
    const T& operator[](size_type i) const { return data[i]; }

    void push_back(const T& t)
    {
        if (avail == limit)
            grow();
        alloc.construct(avail, t);  // 每次追加只在空位上构造一个新元素
        ++avail;
    }

private:
    iterator data = nullptr;
    iterator avail = nullptr;
    iterator limit = nullptr;
    std::allocator<T> alloc;
    Growth policy;

    void uncreate()
    {
        while (avail != data)
            alloc.destroy(--avail);
        if (data)
            alloc.deallocate(data, capacity());
        data = avail = limit = nullptr;
    }

    void grow()
    {
        const size_type old_capacity = capacity();
        // 实验唯一改变的地方。两种策略第一次都分配一个位置。
        const size_type new_size = policy == Growth::doubling
            ? std::max(size_type(1), 2 * old_capacity)
            : old_capacity + 1;

        iterator new_data = alloc.allocate(new_size);
        iterator new_avail = new_data;
        try {
            // 仅拷贝构造已有的元素，剩余的空位保留为未初始化内存。
            if (data)
                new_avail = std::uninitialized_copy(data, avail, new_data);
        } catch (...) {
            alloc.deallocate(new_data, new_size);
            throw;
        }

        uncreate();
        data = new_data;
        avail = new_avail;
        limit = data + new_size;
    }
};

#endif
