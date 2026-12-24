export module nfh.type_traits.forward_like;

import std;

namespace nfh {

export template <typename T, typename Like_T>
using forward_like_t = decltype(std::forward_like<Like_T>(std::declval<T>()));

}   // namespace nfh
