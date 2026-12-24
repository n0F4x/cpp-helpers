export module nfh.type_traits.always_true;

namespace nfh {

export template <typename>
struct always_true {
    constexpr static bool value = true;
};

}   // namespace nfh
