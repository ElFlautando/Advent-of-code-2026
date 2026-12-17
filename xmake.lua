add_rules("mode.releasedbg", "mode.debug", "mode.release")

set_languages("c++26")

add_requires("magic_enum 0.10.0")
add_rules("plugin.compile_commands.autoupdate")

target("day_1")
do
  set_kind("binary")
  add_files("src/day_1.cpp")
end
