export module nfh.concepts.nothrow_convertible_to;

import std;

namespace nfh {

export template <typename From_T, typename To_T>
concept nothrow_convertible_to_c
    = std::is_nothrow_convertible_v<From_T, To_T> && requires {
          { static_cast<To_T>(std::declval<From_T>()) } noexcept;
      };

}   // namespace nfh
