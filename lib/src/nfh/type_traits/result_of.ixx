export module nfh.type_traits.result_of;

import std;

import nfh.concepts.function;
import nfh.concepts.function_pointer;
import nfh.concepts.function_reference;
import nfh.concepts.member_function_pointer;
import nfh.concepts.unambiguous_functor;
import nfh.concepts.unambiguously_invocable;
import nfh.type_traits.Signature;

namespace nfh {

namespace internal {

template <unambiguously_invocable_c F>
struct ResultOf;

template <function_c F>
struct ResultOf<F> {
    using type = typename Signature<F>::result_t;
};

template <typename F>
    requires function_pointer_c<std::remove_reference_t<F>>
struct ResultOf<F> {
    using type =
        typename Signature<std::remove_pointer_t<std::remove_reference_t<F>>>::result_t;
};

template <function_reference_c F>
struct ResultOf<F> {
    using type = typename Signature<std::remove_reference_t<F>>::result_t;
};

template <member_function_pointer_c F>
struct ResultOf<F> {
    using type = typename Signature<F>::result_t;
};

template <unambiguous_functor_c F>
struct ResultOf<F> {
    using type = typename ResultOf<decltype(&std::remove_cvref_t<F>::operator())>::type;
};

}   // namespace internal

export template <typename F>
using result_of_t = typename internal::ResultOf<F>::type;

}   // namespace nfh
