export module nfh.concepts.member_function_pointer;

import std;

namespace nfh {

export template <typename F>
concept member_function_pointer_c = std::is_member_function_pointer_v<F>;

}   // namespace nfh
