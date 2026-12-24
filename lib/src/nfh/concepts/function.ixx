export module nfh.concepts.function;

import std;

namespace nfh {

export template <typename F>
concept function_c = std::is_function_v<F>;

}   // namespace nfh
