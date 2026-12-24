module;

export module nfh.concepts.unambiguous_functor;

import nfh.concepts.unambiguous_explicit_functor;
import nfh.concepts.unambiguous_implicit_functor;
import nfh.concepts.unambiguous_static_functor;

namespace nfh {

export template <typename T>
concept unambiguous_functor_c = unambiguous_explicit_functor_c<T>
                             || unambiguous_implicit_functor_c<T>
                             || unambiguous_static_functor_c<T>;

}   // namespace nfh
