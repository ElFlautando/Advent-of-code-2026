#include <CLI/CLI.hpp>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

constexpr auto file_name = std::string_view{"day_3.txt"};
constexpr auto expected_field_y_size = 150;
constexpr auto EMPTY_SYMBOL = '.';
constexpr auto TREE_SYMBOL = '#';

[[nodiscard]] auto get_distances(std::string_view line)
    -> std::vector<std::tuple<int, int>>;

auto main(int argc, char **argv) -> int {

  auto input_folder = std::filesystem::path{};
  CLI::App app("Day 3");
  app.add_option("-i,--input", input_folder,
                 "Set the folder path where the input files are located.");
  CLI11_PARSE(app, argc, argv);

  const auto input_path = input_folder / file_name;

  auto infile = std::ifstream{input_path};

  if (not infile.is_open()) {
    std::println("Failed to open file:  {}", std::filesystem::current_path());
    std::exit(EXIT_FAILURE);
  }

  auto field = std::vector<std::string>{};
  field.reserve(expected_field_y_size);

  auto line = std::string{};
  while (std::getline(infile, line)) {
    field.push_back(line);
  }

  auto num_squares = 0;
  const auto max_y_len = field.size();

  for (const auto [y_pos, line] : std::ranges::views::enumerate(field)) {
    const auto distances = get_distances(line);
    for (const auto [x_pos, length] : distances) {

      if (length + y_pos >= max_y_len) {
        continue;
      }

      if (field[y_pos + length][x_pos] == '#' &&
          field[y_pos + length][x_pos + length] == '#') {
        num_squares++;
      }
    }
  }
  std::println(" Num squares: {}", num_squares);
}

auto get_distances(std::string_view line) -> std::vector<std::tuple<int, int>> {

  const auto positions =
      std::views::iota(0, static_cast<int>(line.size())) |
      std::views::filter([&](const auto i) { return line[i] == '#'; }) |
      std::ranges::to<std::vector>();

  auto distances =
      std::ranges::views::cartesian_product(positions, positions) |
      std::ranges::views::transform([](const auto &pair) {
        return std::make_tuple(std::get<0>(pair),
                               (std::get<1>(pair) - std::get<0>(pair)));
      }) |
      std::ranges::views::filter(
          [](const auto distance) { return std::get<1>(distance) > 0; }) |
      std::ranges::to<std::vector>();
  ;

  return distances;
}
