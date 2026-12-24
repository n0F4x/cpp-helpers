export module nfh.concepts.nothrow_move_constructible;

import nfh.concepts.nothrow_constructible_from;
import nfh.concepts.nothrow_convertible_to;

namespace nfh {

export template <typename T>
concept nothrow_move_constructible_c
    = nothrow_constructible_from_c<T, T> && nothrow_convertible_to_c<T, T>;

}   // namespace nfh
