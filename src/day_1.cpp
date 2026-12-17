#include <algorithm>
#include <array>
#include <cstdlib>
#include <flat_map>
#include <fstream>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <utility>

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

    constexpr auto top_count = 3;
    auto tops = std::array<std::pair<std::string, int>, top_count>{};
    tops.fill(std::pair{ "", 0 });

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

        for (auto& top_item : tops)
        {
            if (top_item.second < histogram[line])
            {
                top_item.first = line;
                top_item.second = histogram[line];
                break;
            }
        }
    }
    const auto top_x_mult = std::ranges::fold_left(
        std::ranges::views::transform(tops, [](const auto& top_item) -> int { return std::stoi(top_item.first); }),
        1,
        std::multiplies{});
    std::println("Top {}: {}, id's multiplied: {}", top_count, tops, top_x_mult);

    return 0;
}
