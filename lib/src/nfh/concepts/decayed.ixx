export module nfh.concepts.decayed;

import std;

namespace nfh {

export template <typename T>
concept decayed_c = std::same_as<T, std::decay_t<T>>;

}   // namespace nfh
