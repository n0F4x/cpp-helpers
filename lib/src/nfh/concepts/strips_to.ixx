export module nfh.concepts.strips_to;

import std;

namespace nfh {

export template <typename T, typename U>
concept strips_to_c = std::same_as<std::remove_cvref_t<T>, U>;

}   // namespace nfh
