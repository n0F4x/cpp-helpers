export module nfh.memory.Deleter;

import std;

namespace nfh {

export class Deleter {
    using Allocator = std::pmr::polymorphic_allocator<>;

public:
    constexpr explicit Deleter(const Allocator& allocator) : m_allocator{ allocator } {}

    template <typename T>
    constexpr auto operator()(T* pointer) -> void
    {
        m_allocator.delete_object(pointer);
    }

    [[nodiscard]]
    constexpr auto allocator() const noexcept -> Allocator
    {
        return m_allocator;
    }

private:
    Allocator m_allocator;
};

}   // namespace nfh
