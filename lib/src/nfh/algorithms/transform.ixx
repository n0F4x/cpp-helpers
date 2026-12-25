export module nfh.algorithms.transform;

import std;

import nfh.containers.Tuple;
import nfh.TypeList;

namespace nfh {

export template <typename... Ts, typename F>
auto transform(TypeList<Ts...>, F&& func) -> auto
{
    return Tuple<decltype(func.template operator()<Ts>())...> {
        func.template operator()<Ts>()...
    };
}

export template <typename... Ts, typename F, typename Projection_T>
auto transform(TypeList<Ts...>, F&& func, Projection_T&& project) -> auto
{
    return Tuple<decltype(std::invoke(func, project.template operator()<Ts>()))...> {
        std::invoke(func, project.template operator()<Ts>())...
    };
}

}   // namespace nfh
