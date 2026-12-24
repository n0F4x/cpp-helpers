#include <catch2/catch_test_macros.hpp>

import nfh.Overloaded;

namespace {

auto function() -> void {}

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

    SECTION("construct from static lambda")
    {
        nfh::Overloaded{ [] static {} };
    }
}
