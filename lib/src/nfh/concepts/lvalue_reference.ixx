export module nfh.concepts.lvalue_reference;

import std;

namespace nfh {

export template <typename T>
concept lvalue_reference_c = std::is_lvalue_reference_v<T>;

}   // namespace nfh
