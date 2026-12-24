export module nfh.ScopeExit;

import std;

import nfh.concepts.storable;

namespace nfh {

export template <storable_c CleanUp_T>
    requires(std::is_nothrow_invocable_v<CleanUp_T>)
class [[nodiscard]]
ScopeExit {
public:
    ScopeExit(const ScopeExit&) = delete;
    constexpr ~ScopeExit();

    constexpr explicit(false) ScopeExit(const CleanUp_T& clean_up) noexcept
        requires(std::is_nothrow_constructible_v<CleanUp_T, const CleanUp_T&>);
    constexpr explicit(false) ScopeExit(CleanUp_T&& clean_up) noexcept
        requires(std::is_nothrow_constructible_v<CleanUp_T, CleanUp_T &&>);

private:
    CleanUp_T m_clean_up;
};

}   // namespace nfh

namespace nfh {

template <storable_c CleanUp_T>
    requires(std::is_nothrow_invocable_v<CleanUp_T>)
constexpr ScopeExit<CleanUp_T>::~ScopeExit()
{
    std::invoke(m_clean_up);
}

template <storable_c CleanUp_T>
    requires(std::is_nothrow_invocable_v<CleanUp_T>)
constexpr ScopeExit<CleanUp_T>::ScopeExit(const CleanUp_T& clean_up) noexcept
    requires(std::is_nothrow_constructible_v<CleanUp_T, const CleanUp_T&>)
    : m_clean_up{ clean_up }
{
}

template <storable_c CleanUp_T>
    requires(std::is_nothrow_invocable_v<CleanUp_T>)
constexpr ScopeExit<CleanUp_T>::ScopeExit(CleanUp_T&& clean_up) noexcept
    requires(std::is_nothrow_constructible_v<CleanUp_T, CleanUp_T &&>)
    : m_clean_up{ std::move(clean_up) }
{
}

}   // namespace nfh
