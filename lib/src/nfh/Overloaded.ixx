export module nfh.Overloaded;

import std;

import nfh.FunctionWrapper;

namespace nfh {

export template <typename... Ts>
class Overloaded : public FunctionWrapper<Ts>... {
public:
    template <typename... Us>
        requires(std::constructible_from<FunctionWrapper<Ts>, Us&&> && ...)
    constexpr explicit Overloaded(Us&&... funcs)
        : FunctionWrapper<Ts>{ std::forward<Us>(funcs) }...
    {
    }

    using FunctionWrapper<Ts>::operator()...;

    template <typename... Args_T>
        requires(!((std::invocable<FunctionWrapper<Ts>&, Args_T&&...>
                    || std::invocable<FunctionWrapper<Ts>&&, Args_T&&...>)
                   || ...))
    consteval static auto operator()(Args_T&&...) = delete
    // clang-format off
#if __cplusplus > 202302L && __cpp_deleted_function >= 202403L
        // clang-format on
        ("unsupported type")
#endif
            ;
};

export template <typename... Ts>
Overloaded(Ts&&...) -> Overloaded<std::remove_pointer_t<std::decay_t<Ts>>...>;

}   // namespace nfh
