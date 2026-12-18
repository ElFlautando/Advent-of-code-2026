#include <algorithm>
#include <array>
#include <cstdlib>
#include <flat_map>
#include <fstream>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

constexpr auto SORTING_ALGO = std::string_view{ "min" };

auto main(int argc, char** argv) -> int
{

    auto infile = std::ifstream{ "/home/lfsl/Code/cpp/advent_2026/input/day_1.txt" };

    if (not infile.is_open())
    {
        std::println("Failed to open file");
        std::exit(-1);
    }

    auto line = std::string{};

    auto histogram = std::flat_map<std::string, int>{};

    while (std::getline(infile, line))
    {
        if (not histogram.contains(line))
        {
            histogram.emplace(line, 1);
        }
        else
        {

            histogram[line] += 1;
        }
    }

    constexpr auto top_count = 3;
    auto tops = std::array<std::pair<std::string, int>, top_count>{};

    auto fill_val = 0;
    if (SORTING_ALGO == "min")
    {
        fill_val = 99999;
    }

    tops.fill(std::pair{ "", fill_val });

    for (const auto item : histogram)
    {

        if (item.second <= 2)
        {

            std::println("small {}", item.first);
        }

        auto idx = 0;
        for (auto&& [top_idx, top_item] : std::ranges::views::enumerate(tops))
        {

            // Need to switch this comparison > for min, and < for max
            if (top_item.second > item.second)
            {

                std::move_backward(tops.begin() + top_idx, tops.end() - 1, tops.end());

                top_item.first = item.first;
                top_item.second = item.second;
                break;
            }
        }
    }
    // std::println("{}", tops);

    const auto top_x_mult = std::ranges::fold_left(
        std::ranges::views::transform(tops, [](const auto& top_item) -> int { return std::stoi(top_item.first); }),
        1,
        std::multiplies{});
    std::println("Top {}: {}, id's multiplied: {}", top_count, tops, top_x_mult);

    return 0;
}
