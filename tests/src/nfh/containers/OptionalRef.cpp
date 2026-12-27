#include <catch2/catch_test_macros.hpp>

import std;

import nfh.containers.OptionalRef;
import nfh.contracts;

namespace nfh {

TEST_CASE("nfh::OptionalRef")
{
    SECTION("operator*")
    {
        SECTION("precondition violation")
        {
            constexpr OptionalRef<int> optional;
            REQUIRE_THROWS_AS(*optional, PreconditionViolation);
        }
    }

    SECTION("transform")
    {
        {
            constexpr OptionalRef<int> optional{};
            [[maybe_unused]]
            constexpr auto result{ optional.transform([](int&) -> float { return {}; }) };

            STATIC_REQUIRE(std::is_same_v<decltype(result), const std::optional<float>>);
        }

        SECTION("with value")
        {
            constexpr static int   value{ 2 };
            constexpr OptionalRef  optional{ value };
            constexpr static float other_value{ 3.2f };
            constexpr auto         result{
                optional.transform([](const int&) -> float { return other_value; })
            };

            STATIC_REQUIRE(result.value() == other_value);
        }

        SECTION("without value")
        {
            constexpr OptionalRef<int> optional{};
            constexpr static float     other_value{ 3.2f };
            constexpr auto             result{
                optional.transform([](int&) -> float { return other_value; })
            };

            STATIC_REQUIRE(!result.has_value());
        }
    }

    SECTION("or_else")
    {
        {
            constexpr OptionalRef<int> optional{};
            [[maybe_unused]]
            auto result{ optional.or_else([] -> OptionalRef<int> { return {}; }) };

            STATIC_REQUIRE(
                std::is_same_v<decltype(result), std::remove_const_t<decltype(optional)>>
            );
        }

        SECTION("with value")
        {
            constexpr static int  value{ 2 };
            constexpr OptionalRef optional{ value };
            constexpr auto        result{
                optional.or_else([] -> OptionalRef<const int> { return {}; })
            };

            STATIC_REQUIRE(*result == value);
        }

        SECTION("without value")
        {
            constexpr OptionalRef<int> optional{};
            constexpr auto             result{
                optional.or_else([] -> OptionalRef<int> { return std::nullopt; }),
            };

            STATIC_REQUIRE(result.has_value() == false);
        }
    }

    SECTION("value_or")
    {
        SECTION("returns by value, like `std::optional<T&>`")
        {
            STATIC_REQUIRE(
                std::is_same_v<decltype(std::declval<OptionalRef<int>>().value_or(0)), int>
            );
            STATIC_REQUIRE(
                std::is_same_v<
                    decltype(std::declval<OptionalRef<const int>>().value_or(0)),
                    int>
            );
        }

        SECTION("with value")
        {
            constexpr static int             value{ 2 };
            constexpr OptionalRef<const int> optional{ value };

            STATIC_REQUIRE(optional.value_or(3) == value);
        }

        SECTION("without value")
        {
            constexpr OptionalRef<const int> optional{};

            STATIC_REQUIRE(optional.value_or(3) == 3);
        }

        SECTION("result is a copy of the referenced value")
        {
            int                    value{ 2 };
            const OptionalRef<int> optional{ value };

            int copy{ optional.value_or(0) };
            ++copy;

            REQUIRE(value == 2);
            REQUIRE(copy == 3);
        }
    }
}

}   // namespace nfh
