#include "Vec.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using std::cout;
using std::setw;
using std::size_t;
using std::uint64_t;

// 单独计数，不把计数器的开销算进 Vec<int> 的耗时。
// 实验中只有传给 push_back 的样本由默认构造产生，容器内的对象都是副本。
struct Probe {
    static uint64_t inserted, relocated, live;
    bool is_input = true;

    Probe() { ++live; }
    Probe(const Probe& from) : is_input(false)
    {
        if (from.is_input)
            ++inserted;
        else
            ++relocated;
        ++live;
    }
    ~Probe() { --live; }
};

uint64_t Probe::inserted = 0;
uint64_t Probe::relocated = 0;
uint64_t Probe::live = 0;

struct Counts {
    size_t grows = 0;
    size_t capacity = 0;
    uint64_t copies = 0;
};

Counts count_operations(Growth policy, size_t n, bool trace = false)
{
    Probe::inserted = Probe::relocated = 0;
    Counts result;
    const Probe input;
    Vec<Probe> v(policy);

    for (size_t i = 0; i < n; ++i) {
        const auto before_insert = Probe::inserted;
        const auto before_copy = Probe::relocated;
        v.push_back(input);
        if (v.capacity() != result.capacity) {
            ++result.grows;
            result.capacity = v.capacity();
        }

        // 唯一不在容器里的存活对象是 input。
        if (Probe::inserted != i + 1 || Probe::live != v.size() + 1)
            throw std::logic_error("Unexpected number of constructed objects");

        if (trace) {
            const auto added = Probe::inserted - before_insert;
            const auto old = Probe::relocated - before_copy;
            cout << setw(5) << v.size() << setw(6) << v.capacity()
                 << setw(6) << old << setw(6) << added << setw(8) << old + added
                 << setw(7) << Probe::live - 1 << '\n';
        }
    }
    result.copies = Probe::relocated;
    return result;
}

// 用独立计算的理论值核对计数，包括空容器的首次分配。
void check_counts(size_t n, Counts twice, Counts one)
{
    size_t capacity = 0, grows = 0;
    while (capacity < n) {
        capacity = capacity == 0 ? 1 : 2 * capacity;
        ++grows;
    }
    const uint64_t twice_copies = capacity == 0 ? 0 : capacity - 1;
    const uint64_t one_copies = n == 0 ? 0 : uint64_t(n) * (n - 1) / 2;
    if (twice.capacity != capacity || twice.grows != grows || twice.copies != twice_copies ||
        one.capacity != n || one.grows != n || one.copies != one_copies || Probe::live != 0)
        throw std::logic_error("Measured counts differ from the prediction");
}

// 从空 Vec 开始，只计时 n 次 push_back。停止计时后逐个验证结果。
double time_us(Growth policy, size_t n)
{
    using Clock = std::chrono::steady_clock;
    Vec<int> v(policy);
    const auto start = Clock::now();
    for (size_t i = 0; i < n; ++i)
        v.push_back(static_cast<int>(i));
    const auto stop = Clock::now();

    if (v.size() != n)
        throw std::logic_error("Wrong size");
    for (size_t i = 0; i < n; ++i)
        if (v[i] != static_cast<int>(i))
            throw std::logic_error("Wrong value");
    return std::chrono::duration<double, std::micro>(stop - start).count();
}

int main()
{
    const auto twice = Growth::doubling;
    const auto one = Growth::plus_one;

    cout << "Doubling, constructions per push_back\n"
         << " size   cap   old   new   total   live\n";
    count_operations(twice, 9, true);
    for (size_t n = 0; n <= 17; ++n)
        check_counts(n, count_operations(twice, n), count_operations(one, n));

    constexpr size_t rounds = 21;
    cout << "\nVec<int>: median of " << rounds << " runs, times in microseconds\n"
         << setw(6) << "n" << setw(9) << "x2_cap" << setw(9) << "x2_grow"
         << setw(9) << "+1_grow" << setw(9) << "x2_old" << setw(13) << "+1_old"
         << setw(10) << "x2_us" << setw(13) << "+1_us" << setw(10) << "speedup" << '\n';
    for (size_t n : {1000, 5000, 10000, 20000, 50000}) {
        const Counts a = count_operations(twice, n);
        const Counts b = count_operations(one, n);
        check_counts(n, a, b);

        // 各预热一次，正式计时交替先后顺序，取每组中位数。
        time_us(twice, n);
        time_us(one, n);
        std::array<double, rounds> x, y;
        for (size_t r = 0; r < rounds; ++r) {
            if (r % 2 == 0) {
                x[r] = time_us(twice, n);
                y[r] = time_us(one, n);
            } else {
                y[r] = time_us(one, n);
                x[r] = time_us(twice, n);
            }
        }
        std::sort(x.begin(), x.end());
        std::sort(y.begin(), y.end());
        const double x_us = x[rounds / 2], y_us = y[rounds / 2];
        cout << setw(6) << n << setw(9) << a.capacity << setw(9) << a.grows
             << setw(9) << b.grows << setw(9) << a.copies << setw(13) << b.copies
             << std::fixed << std::setprecision(3) << setw(10) << x_us << setw(13) << y_us
             << std::setprecision(1) << setw(10) << y_us / x_us << '\n';
    }
}
