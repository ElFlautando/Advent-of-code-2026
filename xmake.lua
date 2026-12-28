add_rules("mode.releasedbg", "mode.debug", "mode.release")

set_languages("c++26")

add_requires("magic_enum 0.10.0")
add_requires("cli11 2.7.2")
add_rules("plugin.compile_commands.autoupdate")

target("day_1")
do
  set_kind("binary")
  add_files("src/day_1.cpp")
end

target("day_2")
do
  set_kind("binary")
  add_files("src/day_2.cpp")
  add_packages("cli11")
end

target("day_3")
do
  set_kind("binary")
  add_files("src/day_3.cpp")
  add_packages("cli11")
end
