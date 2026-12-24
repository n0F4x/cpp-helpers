export module nfh.algorithms.any_of;

import std;

import nfh.TypeList;

namespace nfh {

export template <typename... Ts, typename F>
auto any_of(TypeList<Ts...>, F&& func) -> bool
{
    return (func.template operator()<Ts>() || ...);
}

export template <typename... Ts, typename F, typename Projection_T>
auto any_of(TypeList<Ts...>, F&& func, Projection_T&& project) -> bool
{
    return (std::invoke(func, project.template operator()<Ts>()) || ...);
}

}   // namespace nfh
