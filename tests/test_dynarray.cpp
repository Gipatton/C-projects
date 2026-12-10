#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>

#include "dynarray.hpp"
#include "vec3.hpp"

static int failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);    \
            ++failures;                                                    \
        }                                                                  \
    } while (0)

static void test_push_and_grow() {
    DynArray<int> a;
    for (int i = 0; i < 100; ++i) a.push_back(i);
    CHECK(a.size() == 100);
    CHECK(a.capacity() >= 100);
    CHECK(a[0] == 0);
    CHECK(a[99] == 99);
}

static void test_insert_erase() {
    DynArray<int> a = {1, 2, 4, 5};
    a.insert(2, 3);
    CHECK(a == (DynArray<int>{1, 2, 3, 4, 5}));
    a.erase(0);
    CHECK(a == (DynArray<int>{2, 3, 4, 5}));
    a.erase(3);
    CHECK(a.size() == 3);
    CHECK(a.back() == 4);
}

static void test_copy_and_move() {
    DynArray<std::string> a = {"x", "y"};
    DynArray<std::string> b = a;
    b[0] = "changed";
    CHECK(a[0] == "x");

    DynArray<std::string> c = std::move(b);
    CHECK(c[0] == "changed");
    CHECK(b.empty());

    a = c;
    CHECK(a == c);
}

static void test_bounds() {
    DynArray<int> a = {1};
    bool threw = false;
    try {
        a.at(5);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);
}

static void test_vec3() {
    Vec3 a(1, 0, 0);
    Vec3 b(0, 1, 0);
    CHECK(dot(a, b) == 0.0);

    Vec3 c = cross(a, b);
    CHECK(c.x == 0.0 && c.y == 0.0 && c.z == 1.0);
    CHECK(std::fabs(Vec3(3, 4, 0).length() - 5.0) < 1e-9);
    CHECK(Vec3().normalized().length() == 0.0);
}

int main() {
    test_push_and_grow();
    test_insert_erase();
    test_copy_and_move();
    test_bounds();
    test_vec3();

    if (failures == 0) {
        std::printf("all tests passed\n");
        return 0;
    }
    std::printf("%d check(s) failed\n", failures);
    return 1;
}
