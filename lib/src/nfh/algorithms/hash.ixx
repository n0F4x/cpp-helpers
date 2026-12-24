export module nfh.algorithms.hash;

import std;

namespace nfh {

export [[nodiscard]]
constexpr auto hash_u64(std::string_view string) noexcept -> std::uint64_t;

}   // namespace nfh

namespace nfh {

constexpr auto hash_u64(const std::string_view string) noexcept -> std::uint64_t
{
    /*
     * "Fowler–Noll–Vo - 1a" hash function
     */

    constexpr std::uint64_t offset{ 14'695'981'039'346'656'037ull };
    // ReSharper disable once CppTooWideScope
    constexpr std::uint64_t prime{ 1'099'511'628'211ull };

    std::uint64_t result{ offset };

    for (const auto character : string)
    {
        result = (result ^ static_cast<std::uint64_t>(character)) * prime;
    }

    return result;
}

}   // namespace nfh
