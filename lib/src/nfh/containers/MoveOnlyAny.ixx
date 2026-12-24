export module nfh.containers.MoveOnlyAny;

import std;

import nfh.containers.Any;

namespace nfh {

export using nfh::storable_in_any_c;
export using nfh::decays_to_storable_in_any_c;

export using nfh::default_any_size;
export using nfh::default_any_alignment;
export using nfh::DefaultAnyPolicy;

export template <
    std::size_t size_T                    = default_any_size(),
    std::size_t alignment_T               = default_any_alignment(),
    template <typename> typename Policy_T = DefaultAnyPolicy>
using BasicMoveOnlyAny = BasicAny<true, size_T, alignment_T, Policy_T>;

export using MoveOnlyAny = BasicMoveOnlyAny<>;

export template <typename T>
concept move_only_any_c = any_c<T> && (T::is_move_only());

export using nfh::any_cast;

}   // namespace nfh
