add_library(utils STATIC)
target_sources(utils PUBLIC FILE_SET CXX_MODULES FILES aoc.cppm io.cppm parse.cppm math.cppm hash.cppm)