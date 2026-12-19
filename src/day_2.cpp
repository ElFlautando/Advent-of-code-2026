#include <CLI/CLI.hpp>
#include <algorithm>
#include <array>
#include <cstdlib>
#include <filesystem>
#include <flat_map>
#include <fstream>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

constexpr auto file_name = std::string_view{"day_2.txt"};

auto main(int argc, char **argv) -> int {

  auto input_folder = std::filesystem::path{};
  CLI::App app("Day 2");
  app.add_option("-i,--input", input_folder,
                 "Set the folder path where the input files are located.");
  CLI11_PARSE(app, argc, argv);

  const auto input_path = input_folder / file_name;

  auto infile = std::ifstream{input_path};

  if (not infile.is_open()) {
    std::println("Failed to open file:  {}", std::filesystem::current_path());
    std::exit(EXIT_FAILURE);
  }

  auto line = std::string{};
  std::getline(infile, line);

  auto lookup_table = std::flat_map<std::pair<char, char>, int>{};

  constexpr auto waypoints = std::array<char, 6>{'r', 'o', 'y', 'g', 'b', 'v'};

  for (const auto &pair :
       std::ranges::views::cartesian_product(waypoints, waypoints)) {

    const auto start_pos = std::get<0>(pair);
    const auto end_pos = std::get<1>(pair);

    const auto start_idx =
        std::ranges::find(waypoints, start_pos) - waypoints.begin();
    const auto end_idx =
        std::ranges::find(waypoints, end_pos) - waypoints.begin();
    const auto pos_dif = (end_idx - start_idx + 6) % 6;

    lookup_table.insert({pair, pos_dif});
  }

  std::println("{}", lookup_table);
  return 0;
}
