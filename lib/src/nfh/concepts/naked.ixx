export module nfh.concepts.naked;

import std;

namespace nfh {

export template <typename T>
concept naked_c = std::same_as<T, std::remove_cvref_t<T>>;

}   // namespace nfh
