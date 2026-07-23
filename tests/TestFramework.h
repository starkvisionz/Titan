#pragma once

// Minimal dependency-free test harness. Deliberately tiny: the engine libraries
// are pure C++ so their tests need neither JUCE nor a third-party framework,
// which keeps the test build fast and network-free.

#include <cmath>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace titan::test
{
struct Registry
{
    struct Case
    {
        std::string name;
        std::function<void()> fn;
    };

    std::vector<Case>& cases()
    {
        static std::vector<Case> c;
        return c;
    }

    int& failures()
    {
        static int f = 0;
        return f;
    }

    static Registry& instance()
    {
        static Registry r;
        return r;
    }
};

struct Registrar
{
    Registrar(const std::string& name, std::function<void()> fn)
    {
        Registry::instance().cases().push_back({name, std::move(fn)});
    }
};

inline void reportFailure(const char* file, int line, const std::string& message)
{
    ++Registry::instance().failures();
    std::printf("  FAIL %s:%d — %s\n", file, line, message.c_str());
}

inline bool approxEqual(double a, double b, double tol)
{
    return std::fabs(a - b) <= tol;
}

inline int runAll()
{
    auto& reg = Registry::instance();
    int passedCases = 0;
    for (auto& c : reg.cases())
    {
        const int before = reg.failures();
        std::printf("[ RUN  ] %s\n", c.name.c_str());
        c.fn();
        if (reg.failures() == before)
        {
            std::printf("[ PASS ] %s\n", c.name.c_str());
            ++passedCases;
        }
        else
        {
            std::printf("[ FAIL ] %s\n", c.name.c_str());
        }
    }

    const std::size_t total = reg.cases().size();
    std::printf("\n%d/%zu test cases passed, %d assertion failure(s).\n",
                passedCases, total, reg.failures());
    return reg.failures() == 0 ? 0 : 1;
}
} // namespace titan::test

#define TITAN_TEST(name)                                                        \
    static void name();                                                         \
    static ::titan::test::Registrar registrar_##name(#name, name);              \
    static void name()

#define CHECK(cond)                                                             \
    do {                                                                        \
        if (!(cond))                                                            \
            ::titan::test::reportFailure(__FILE__, __LINE__, "CHECK(" #cond ")"); \
    } while (0)

#define CHECK_NEAR(a, b, tol)                                                   \
    do {                                                                        \
        if (!::titan::test::approxEqual((a), (b), (tol)))                       \
            ::titan::test::reportFailure(__FILE__, __LINE__,                    \
                "CHECK_NEAR(" #a ", " #b ") got " + std::to_string((double)(a)) \
                + " vs " + std::to_string((double)(b)));                        \
    } while (0)
