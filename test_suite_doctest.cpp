#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("doctest is working") {
    int a = 2 + 2;
    CHECK(a == 4);
}