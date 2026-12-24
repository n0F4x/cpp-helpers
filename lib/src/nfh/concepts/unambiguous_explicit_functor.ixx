export module nfh.concepts.unambiguous_explicit_functor;

import std;

import nfh.concepts.unambiguous_static_functor;

namespace nfh {

export template <typename T>
concept unambiguous_explicit_functor_c
    = std::is_class_v<std::remove_cvref_t<T>>
   && requires { &std::remove_cvref_t<T>::operator(); }
   && !std::is_member_function_pointer_v<decltype(&std::remove_cvref_t<T>::operator())>
   && !unambiguous_static_functor_c<T>;

}   // namespace nfh
