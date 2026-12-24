export module nfh.containers.MoveOnlyFunction;

import std;

import nfh.concepts.function;
import nfh.containers.Function;

namespace nfh {

export using nfh::storable_in_function_c;
export using nfh::decays_to_storable_in_function_c;

export template <
    function_c  Signature_T,
    std::size_t size_T      = default_function_size(),
    std::size_t alignment_T = default_function_alignment()>
using MoveOnlyFunction = Function<Signature_T, true, size_T, alignment_T>;

export using nfh::any_cast;

}   // namespace nfh
