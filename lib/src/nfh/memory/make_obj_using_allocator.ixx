export module nfh.memory.make_obj_using_allocator;

import std;

import nfh.concepts.specialization_of;

namespace nfh {

/*
 * Builds a `T` from `args`, routing `allocator` to it by whichever half of the
 * uses-allocator protocol `T` speaks.
 *
 * The dispatch is `construct_at_using_allocator`'s, in the one form that also works for a
 * type that cannot be copied or moved: each branch is a *prvalue*, so guaranteed elision
 * initialises the caller's object directly and no constructor other than the one named
 * here ever runs. That matters because every task in the framework is immovable - a task
 * is an address, not a value - and building one as a local is exactly what `exec::run`
 * does to keep a root submission off the heap.
 *
 * Parentheses rather than braces, matching what `std::construct_at` does: an
 * initializer-list constructor must not hijack a call meant for another overload, and
 * parenthesized aggregate initialisation covers the aggregates braces would have.
 */
export template <typename T, typename Allocator_T, typename... Args_T>
[[nodiscard]]
// ReSharper disable once CppNotAllPathsReturnValue
constexpr auto make_obj_using_allocator(const Allocator_T& allocator, Args_T&&... args)
    -> T
{
    if constexpr (!std::uses_allocator_v<T, Allocator_T>)
    {
        return T(std::forward<Args_T>(args)...);
    }
    else if constexpr (
        std::is_constructible_v<T, std::allocator_arg_t, const Allocator_T&, Args_T...>
    )
    {
        return T(std::allocator_arg, allocator, std::forward<Args_T>(args)...);
    }
    else if constexpr (std::is_constructible_v<T, Args_T..., const Allocator_T&>)
    {
        return T(std::forward<Args_T>(args)..., allocator);
    }
    else
    {
        static_assert(false, "invalid `uses_allocator` specialization");
    }
}

/*
 * `std::pair` is weird.
 * See https://en.cppreference.com/cpp/memory/uses_allocator_construction_args
 */
export template <typename T, typename Allocator_T, typename... Args_T>
    requires specialization_of_c<T, std::pair>
[[nodiscard]]
constexpr auto make_obj_using_allocator(const Allocator_T& allocator, Args_T&&... args)
    -> T
{
    return std::make_obj_using_allocator<T>(allocator, std::forward<Args_T>(args)...);
}

}   // namespace nfh
