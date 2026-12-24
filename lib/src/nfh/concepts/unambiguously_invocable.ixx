export module nfh.concepts.unambiguously_invocable;

import std;

import nfh.concepts.function;
import nfh.concepts.function_pointer;
import nfh.concepts.function_reference;
import nfh.concepts.member_function_pointer;
import nfh.concepts.unambiguous_functor;

namespace nfh {

export template <typename T>
concept unambiguously_invocable_c = function_c<T>                                    //
                                 || function_pointer_c<std::remove_reference_t<T>>   //
                                 || function_reference_c<T>
                                 || member_function_pointer_c<T>
                                 || unambiguous_functor_c<T>;

}   // namespace nfh
