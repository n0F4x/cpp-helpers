#include <catch2/catch_test_macros.hpp>

import std;

import nfh.Overloaded;

namespace {

auto function() -> void {}

auto seven() -> int
{
    return 7;
}

auto twice(const int value) -> int
{
    return value * 2;
}

}   // namespace

TEST_CASE("nfh::Overloaded")
{
    SECTION("construct from lambda")
    {
        nfh::Overloaded{ [] {} };
    }

    SECTION("construct from function")
    {
        nfh::Overloaded{ function };
    }

    SECTION("construct from function pointer")
    {
        auto* pointer{ &twice };

        nfh::Overloaded{ pointer };
    }

    SECTION("call without arguments")
    {
        REQUIRE(nfh::Overloaded{ seven }() == 7);
        REQUIRE(nfh::Overloaded{ seven, twice }() == 7);
        REQUIRE(nfh::Overloaded{ seven, twice }(4) == 8);
    }

    SECTION("reject unsupported arguments")
    {
        using Nullary = decltype(nfh::Overloaded{ seven });
        using Unary   = decltype(nfh::Overloaded{ twice });

        static_assert(!std::invocable<Nullary, int>);
        static_assert(!std::invocable<Unary>);
        static_assert(!std::invocable<Unary, const char*>);
        static_assert(!std::invocable<Unary, int, int>);
    }

    SECTION("construct from static lambda")
    {
        nfh::Overloaded{ [] static {} };
    }
}
