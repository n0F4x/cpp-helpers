export module nfh.concepts.function_pointer;

import std;

namespace nfh {

export template <typename T>
concept function_pointer_c
    = std::is_pointer_v<T> && std::is_function_v<std::remove_pointer_t<T>>;

}   // namespace nfh
