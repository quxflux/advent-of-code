#include <map>
#include <ranges>
#include <util.hpp>
#include <vector>

namespace aoc {
namespace {

    auto load_data()
    {
        return load_input_by_line() | std::views::transform(&to_int<size_t>);
    }

    constexpr auto swap_pair = [](const auto& p) { return std::pair { p.first, p.second }; };

    auto solve(const bool invert)
    {
        std::map<size_t, size_t> histogram;

        for (const auto& num : load_data())
            histogram[num]++;

        auto data = histogram | std::views::transform(swap_pair) | std::ranges::to<std::vector>();

        std::ranges::sort(data, [=](const auto& a, const auto& b) {
            return invert ? a.second < b.second : a.second == b.second;
        });

        return std::ranges::fold_left_first(data | std::views::keys | std::views::take(3), std::multiplies<> {}).value();
    }
}

size_t first_task()
{
    return solve(false);
}

size_t second_task()
{
    return solve(true);
}
}
