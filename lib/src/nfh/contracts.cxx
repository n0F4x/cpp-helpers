module;

#include <cstdio>

#include <fmt/color.h>

module nfh.contracts;

namespace nfh {

auto PreconditionViolation::print() const -> void
{
    fmt::println(stderr, "{}", fmt::styled(headline(), fmt::fg(fmt::color::orange_red)));
    fmt::println(
        stderr,
        "    {} {}:{}",
        fmt::styled("source:", fmt::fg(fmt::color::spring_green)),
        m_location.file_name(),
        m_location.line()
    );
    fmt::println(
        stderr,
        "    {} {}",
        fmt::styled("function:", fmt::fg(fmt::color::yellow_green)),
        m_location.function_name()
    );
    fmt::println(
        stderr,
        "    {} {}, {}",
        fmt::styled("message:", fmt::fg(fmt::color::cornflower_blue)),
        fmt::styled(m_condition_as_string, fmt::emphasis::bold),
        fmt::styled(m_message, fmt::emphasis::bold)
    );
}

}   // namespace nfh
