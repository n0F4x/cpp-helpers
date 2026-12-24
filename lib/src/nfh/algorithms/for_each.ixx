export module nfh.algorithms.for_each;

import std;

import nfh.TypeList;

namespace nfh {

export template <typename... Ts, typename F>
auto for_each(TypeList<Ts...>, F&& func) -> F
{
    (func.template operator()<Ts>(), ...);
    return std::forward<F>(func);
}

export template <typename... Ts, typename F, typename Projection_T>
auto for_each(TypeList<Ts...>, F&& func, Projection_T&& project) -> F
{
    (std::invoke(func, project.template operator()<Ts>()), ...);
    return std::forward<F>(func);
}

}   // namespace nfh
