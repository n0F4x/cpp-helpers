export module nfh.concepts.storable;

import std;

namespace nfh {

export template <typename T>
concept storable_c = !std::is_abstract_v<T> && std::destructible<T>;

}   // namespace nfh
