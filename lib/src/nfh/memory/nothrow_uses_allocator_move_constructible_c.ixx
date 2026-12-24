export module nfh.memory.nothrow_uses_allocator_move_constructible_c;

import std;

import nfh.concepts.nothrow_move_constructible;
import nfh.concepts.nothrow_constructible_from;

namespace nfh {

namespace internal {

template <typename T, typename Allocator_T>
constexpr bool nothrow_uses_allocator_move_constructible_v{
    (!std::uses_allocator_v<T, Allocator_T> && nothrow_move_constructible_c<T>)
    || nothrow_constructible_from_c<T, std::allocator_arg_t, const Allocator_T&, T&&>
    || (!std::is_constructible_v<T, std::allocator_arg_t, const Allocator_T&, T&&>
        && nothrow_constructible_from_c<T, T&&, const Allocator_T&>)
};

/*
 * `std::pair` is weird.
 * See https://en.cppreference.com/cpp/memory/uses_allocator_construction_args
 */
template <typename First_T, typename Second_T, typename Allocator_T>
constexpr bool
    nothrow_uses_allocator_move_constructible_v<std::pair<First_T, Second_T>, Allocator_T>{
        nothrow_uses_allocator_move_constructible_v<First_T, Allocator_T>
        && nothrow_uses_allocator_move_constructible_v<Second_T, Allocator_T>
    };

}   // namespace internal

export template <typename T, typename Allocator_T>
concept nothrow_uses_allocator_move_constructible_c
    = internal::nothrow_uses_allocator_move_constructible_v<T, Allocator_T>;

}   // namespace nfh
