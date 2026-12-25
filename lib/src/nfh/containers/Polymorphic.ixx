module;

#include "nfh/contract_macros.hpp"

export module nfh.containers.Polymorphic;

import std;

import nfh.concepts.decayed;
import nfh.concepts.specialization_of;
import nfh.concepts.strips_to;
import nfh.concepts.storable;
import nfh.containers.SmallBuffer;
import nfh.contracts;
import nfh.memory.LifeCycleEraseMechanism;
import nfh.reflection;
import nfh.type_traits.const_like;
import nfh.type_traits.forward_like;

namespace nfh {

export consteval auto default_polymorphic_size() -> std::size_t
{
    return 3 * sizeof(void*);
}

export consteval auto default_polymorphic_alignment() -> std::size_t
{
    return alignof(std::max_align_t);
}

template <typename T>
concept interface_c = std::destructible<T>;

export template <
    interface_c Interface_T,
    bool        is_move_only_T = false,
    std::size_t size_T         = default_polymorphic_size(),
    std::size_t alignment_T    = default_polymorphic_alignment()>
class Polymorphic;

namespace internal {

class PolymorphicBase {};

}   // namespace internal

export template <typename T, typename Polymorphic_T>
concept storable_in_polymorphic_c
    = std::derived_from<Polymorphic_T, internal::PolymorphicBase>
   && std::derived_from<T, typename Polymorphic_T::InterfaceType>
   && ::nfh::storable_c<T>
   && (Polymorphic_T::is_move_only() || std::copyable<T>);

export template <typename T, typename Polymorphic_T>
concept decays_to_storable_in_polymorphic_c
    = storable_in_polymorphic_c<std::decay_t<T>, Polymorphic_T>;

export template <decayed_c T, typename Polymorphic_T>
    requires storable_in_polymorphic_c<T, std::remove_cvref_t<Polymorphic_T>>
[[nodiscard]]
auto any_cast(Polymorphic_T&& polymorphic) -> forward_like_t<T, Polymorphic_T>;

export template <decayed_c T, typename Polymorphic_T>
    requires std::derived_from<std::remove_cvref_t<Polymorphic_T>, internal::PolymorphicBase>
[[nodiscard]]
auto reinterpret_any_cast(Polymorphic_T&& polymorphic)
    -> forward_like_t<T, Polymorphic_T>;

export template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
class Polymorphic : public internal::PolymorphicBase {
public:
    using InterfaceType  = Interface_T;
    using allocator_type = std::pmr::polymorphic_allocator<>;

    [[nodiscard]]
    consteval static auto is_move_only() -> bool;
    [[nodiscard]]
    consteval static auto size() -> std::size_t;
    [[nodiscard]]
    consteval static auto alignment() -> std::size_t;

    Polymorphic(const Polymorphic&)
        requires(!is_move_only_T);
    Polymorphic(const Polymorphic&, const allocator_type& allocator)
        requires(!is_move_only_T);
    Polymorphic(Polymorphic&&) noexcept;
    Polymorphic(Polymorphic&&, const allocator_type& allocator);
    ~Polymorphic();

    template <typename T>
    explicit Polymorphic(T&& value)
        requires(!strips_to_c<T, Polymorphic>)
             && (!nfh::specialization_of_c<std::remove_cvref_t<T>, std::in_place_type_t>)
             && std::constructible_from<std::remove_cvref_t<T>, T&&>
             && storable_in_polymorphic_c<std::remove_cvref_t<T>, Polymorphic>;
    template <typename T>
    explicit Polymorphic(std::allocator_arg_t, const allocator_type& allocator, T&& value)
        requires(!strips_to_c<T, Polymorphic>)
             && (!nfh::specialization_of_c<std::remove_cvref_t<T>, std::in_place_type_t>)
             && std::constructible_from<std::remove_cvref_t<T>, T&&>
             && storable_in_polymorphic_c<std::remove_cvref_t<T>, Polymorphic>;

    template <typename T, typename... Args_T>
    explicit Polymorphic(std::in_place_type_t<T>, Args_T&&... args)
        requires std::constructible_from<T, Args_T&&...>
              && storable_in_polymorphic_c<T, Polymorphic>;
    template <typename T, typename... Args_T>
    explicit Polymorphic(
        std::allocator_arg_t,
        const allocator_type& allocator,
        std::in_place_type_t<T>,
        Args_T&&... args
    )
        requires std::constructible_from<T, Args_T&&...>
              && storable_in_polymorphic_c<T, Polymorphic>;

    auto operator=(const Polymorphic&) -> Polymorphic&
        requires(!is_move_only_T);
    // ReSharper disable once CppSpecialFunctionWithoutNoexceptSpecification
    // NOLINTNEXTLINE(*-noexcept-move-operations,*-noexcept-move,*-noexcept-move-constructor)
    auto operator=(Polymorphic&&) -> Polymorphic&
        requires(!is_move_only_T);
    auto operator=(Polymorphic&&) noexcept -> Polymorphic&
        requires is_move_only_T;

    [[nodiscard]]
    auto operator->() noexcept -> Interface_T*;
    [[nodiscard]]
    auto operator->() const noexcept -> const Interface_T*;

    [[nodiscard]]
    auto operator*() noexcept -> Interface_T&;
    [[nodiscard]]
    auto operator*() const noexcept -> const Interface_T&;

    [[nodiscard]]
    auto get_allocator() const noexcept -> allocator_type;

    // ReSharper disable once CppSpecialFunctionWithoutNoexceptSpecification
    // NOLINTNEXTLINE(*-noexcept-swap)
    auto swap(Polymorphic& other) -> void;

    template <decayed_c T, typename Polymorphic_T>
        requires storable_in_polymorphic_c<T, std::remove_cvref_t<Polymorphic_T>>
    friend auto any_cast(Polymorphic_T&& polymorphic) -> forward_like_t<T, Polymorphic_T>;

    template <decayed_c T, typename Polymorphic_T>
        requires std::derived_from<std::remove_cvref_t<Polymorphic_T>, PolymorphicBase>
    friend auto reinterpret_any_cast(Polymorphic_T&& polymorphic)
        -> forward_like_t<T, Polymorphic_T>;

private:
    using Storage    = SmallBuffer<std::max(size_T, sizeof(void*)), alignment_T>;
    using AccessFunc = auto(Storage& storage) -> Interface_T*;

    allocator_type                                               m_allocator;
    LifeCycleEraseMechanism<is_move_only_T, size_T, alignment_T> m_erase_mechanism;
    std::reference_wrapper<AccessFunc>                           m_access;
    Storage                                                      m_storage;

    template <typename T>
    static auto access(Storage& storage) -> Interface_T*;

    [[nodiscard]]
    auto interface_pointer() noexcept -> Interface_T*;
    [[nodiscard]]
    auto interface_pointer() const noexcept -> const Interface_T*;

    auto reset() -> void;
};

// ReSharper disable once CppSpecialFunctionWithoutNoexceptSpecification
// NOLINTNEXTLINE(*-noexcept-swap)
export template <
    typename Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto swap(
    Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>& lhs,
    Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>& rhs
) -> void;

}   // namespace nfh

namespace nfh {

template <decayed_c T, typename Polymorphic_T>
    requires storable_in_polymorphic_c<T, std::remove_cvref_t<Polymorphic_T>>
auto any_cast(Polymorphic_T&& polymorphic) -> forward_like_t<T, Polymorphic_T>
{
    PRECOND(
        polymorphic.Polymorphic::m_erase_mechanism.type_hash() == nfh::hash_u64<T>(),
        std::format(
            "`Polymorphic` has type {}, but requested type is {}",
            polymorphic.Polymorphic::m_erase_mechanism.type_name(),
            nfh::name_of<T>()
        )
    );

    auto* const address{
        polymorphic.Polymorphic::m_erase_mechanism
            .address_of(polymorphic.Polymorphic::m_storage),
    };

    PRECOND(address != nullptr);

    return std::forward_like<Polymorphic_T>(
        *static_cast<const_like_t<T, std::remove_reference_t<Polymorphic_T>>*>(address)
    );
}

template <decayed_c T, typename Polymorphic_T>
    requires std::derived_from<std::remove_cvref_t<Polymorphic_T>, internal::PolymorphicBase>
auto reinterpret_any_cast(Polymorphic_T&& polymorphic) -> forward_like_t<T, Polymorphic_T>
{
    auto* const address{ polymorphic.Polymorphic::interface_pointer() };

    PRECOND(address != nullptr);

    return reinterpret_cast<forward_like_t<T, Polymorphic_T>>(*address);
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
consteval auto
    Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::is_move_only() -> bool
{
    return is_move_only_T;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
consteval auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::size()
    -> std::size_t
{
    return size_T;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
consteval auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::alignment()
    -> std::size_t
{
    return alignment_T;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    const Polymorphic& other
)
    requires(!is_move_only_T)
    : Polymorphic{ other, other.m_allocator }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    const Polymorphic&    other,
    const allocator_type& allocator
)
    requires(!is_move_only_T)
    : m_allocator{ allocator },
      m_erase_mechanism{ other.m_erase_mechanism },
      m_access{ other.m_access },
      m_storage{ m_erase_mechanism.copy_construct(m_allocator, other.m_storage) }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    Polymorphic&& other
) noexcept
    : m_allocator{ other.m_allocator },
      m_erase_mechanism{ other.m_erase_mechanism },
      m_access{ other.m_access },
      m_storage{ m_erase_mechanism.move_construct(std::move(other.m_storage)) }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    Polymorphic&&         other,
    const allocator_type& allocator
)
    : m_allocator{ allocator },
      m_erase_mechanism{ other.m_erase_mechanism },
      m_access{ other.m_access },
      m_storage{
          m_erase_mechanism
              .move_construct(m_allocator, other.m_allocator, std::move(other.m_storage)),
      }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::~Polymorphic()
{
    m_erase_mechanism.drop(m_allocator, m_storage);
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
template <typename T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(T&& value)
    requires(!strips_to_c<T, Polymorphic>)
         && (!nfh::specialization_of_c<std::remove_cvref_t<T>, std::in_place_type_t>)
         && std::constructible_from<std::remove_cvref_t<T>, T&&>
         && storable_in_polymorphic_c<std::remove_cvref_t<T>, Polymorphic>

    : Polymorphic{
          std::allocator_arg,
          std::pmr::get_default_resource(),
          std::forward<T>(value),
      }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
template <typename T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    std::allocator_arg_t,
    const allocator_type& allocator,
    T&&                   value
)
    requires(!strips_to_c<T, Polymorphic>)
         && (!nfh::specialization_of_c<std::remove_cvref_t<T>, std::in_place_type_t>)
         && std::constructible_from<std::remove_cvref_t<T>, T&&>
         && storable_in_polymorphic_c<std::remove_cvref_t<T>, Polymorphic>
    : Polymorphic{
          std::allocator_arg,
          allocator,
          std::in_place_type<std::remove_cvref_t<T>>,
          std::forward<T>(value),
      }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
template <typename T, typename... Args_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    std::in_place_type_t<T> in_place_type,
    Args_T&&... args
)
    requires std::constructible_from<T, Args_T&&...>
          && storable_in_polymorphic_c<T, Polymorphic>
    : Polymorphic{
          std::allocator_arg,
          std::pmr::get_default_resource(),
          in_place_type,
          std::forward<Args_T>(args)...,
      }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
template <typename T, typename... Args_T>
Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::Polymorphic(
    std::allocator_arg_t,
    const allocator_type&   allocator,
    std::in_place_type_t<T> in_place_type,
    Args_T&&... args
)
    requires std::constructible_from<T, Args_T&&...>
              && storable_in_polymorphic_c<T, Polymorphic>
    : m_allocator{ allocator },
      m_erase_mechanism{ std::type_identity<T>{} },
      m_access{ access<T> },
      m_storage{
          m_erase_mechanism.construct(
              std::allocator_arg,
              m_allocator,
              in_place_type,
              std::forward<Args_T>(args)...
          ),
      }
{
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator=(
    const Polymorphic& other
) -> Polymorphic&
    requires(!is_move_only_T)
{
    if (this == &other)
    {
        return *this;
    }

    other.m_erase_mechanism
        .copy_assign(m_allocator, m_storage, m_erase_mechanism, other.m_storage);
    m_erase_mechanism = other.m_erase_mechanism;
    m_access          = other.m_access;

    return *this;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
// NOLINTNEXTLINE(*-noexcept-move-operations,*-noexcept-move,*-noexcept-move-constructor)
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator=(
    Polymorphic&& other
) -> Polymorphic&
    requires(!is_move_only_T)
{
    if (this == &other)
    {
        return *this;
    }

    if (m_allocator != other.m_allocator)
    {
        operator=(other);
        return *this;
    }

    swap(other);
    other.reset();

    return *this;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator=(
    Polymorphic&& other
) noexcept -> Polymorphic&
    requires is_move_only_T
{
    if (this == &other)
    {
        return *this;
    }

    swap(other);
    other.reset();

    return *this;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator->() noexcept
    -> Interface_T*
{
    auto* const address{ interface_pointer() };
    PRECOND(address != nullptr);
    return address;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator->() const noexcept
    -> const Interface_T*
{
    auto* const address{ interface_pointer() };
    PRECOND(address != nullptr);
    return address;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator*() noexcept
    -> Interface_T&
{
    auto* const address{ interface_pointer() };
    PRECOND(address != nullptr);
    return *address;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::operator*() const noexcept
    -> const Interface_T&
{
    auto* const address{ interface_pointer() };
    PRECOND(address != nullptr);
    return *address;
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::
    get_allocator() const noexcept -> allocator_type
{
    return m_allocator;
}

// NOLINTNEXTLINE(*-noexcept-swap)
template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::swap(
    Polymorphic& other
) -> void
{
    m_erase_mechanism.swap(
        m_allocator,
        m_storage,
        other.m_allocator,
        other.m_storage,
        other.m_erase_mechanism
    );
    std::swap(m_erase_mechanism, other.m_erase_mechanism);
    std::swap(m_access, other.m_access);
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::reset() -> void
{
    m_erase_mechanism.reset(m_allocator, m_storage);
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
template <typename T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::access(
    Storage& storage
) -> Interface_T*
{
    if constexpr (uses_small_buffer_optimization_c<T, size_T, alignment_T>)
    {
        return storage.template launder<T>();
    }
    else
    {
        return *storage.template launder<T*>();
    }
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::interface_pointer() noexcept
    -> Interface_T*
{
    return m_access(m_storage);
}

template <
    interface_c Interface_T,
    bool        is_move_only_T,
    std::size_t size_T,
    std::size_t alignment_T>
auto Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>::
    interface_pointer() const noexcept -> const Interface_T*
{
    return m_access(const_cast<Storage&>(m_storage));
}

// ReSharper disable once CppSpecialFunctionWithoutNoexceptSpecification
// NOLINTNEXTLINE(*-noexcept-swap)
template <typename Interface_T, bool is_move_only_T, std::size_t size_T, std::size_t alignment_T>
auto swap(
    Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>& lhs,
    Polymorphic<Interface_T, is_move_only_T, size_T, alignment_T>& rhs
) -> void
{
    lhs.swap(rhs);
}

}   // namespace nfh
