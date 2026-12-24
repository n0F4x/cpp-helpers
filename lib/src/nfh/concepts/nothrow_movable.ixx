export module nfh.concepts.nothrow_movable;

import std;

import nfh.concepts.nothrow_assignable_from;
import nfh.concepts.nothrow_move_constructible;

namespace nfh {

export template <typename T>
concept nothrow_movable_c = std::is_object_v<T>
                         && nothrow_move_constructible_c<T>
                         && nothrow_assignable_from_c<T&, T>
                         && std::swappable<T>;

}   // namespace nfh
