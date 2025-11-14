# CMakeLists.txt for lab6

# Part 1a
set(HEADER_FILES_L6_P1A
	# None for this part
)

set(SOURCE_FILES_L6_P1A
	part1a/code/main.cpp
)

add_library(lab6_part1a_lib ${SOURCE_FILES_L6_P1A} ${HEADER_FILES_L6_P1A})
add_executable(lab6_pt1a part1a/code/main.cpp)
target_link_libraries(lab6_pt1a lab6_part1a_lib)

# Part 1b
set(HEADER_FILES_L6_P1B
	# None for this part
)

set(SOURCE_FILES_L6_P1B
	part1b/code/main.cpp
)

add_library(lab6_part1b_lib ${SOURCE_FILES_L6_P1B} ${HEADER_FILES_L6_P1B})
add_executable(lab6_pt1b part1b/code/main.cpp)
target_link_libraries(lab6_pt1b lab6_part1b_lib)

# Part 2
set(HEADER_FILES_L6_P2
  ../lab5/src/constants.h
  ../lab5/src/timer.hpp
)

set(SOURCE_FILES_L6_P2
	part2/code/main.cpp
)

add_library(lab6_part2_lib ${SOURCE_FILES_L6_P2} ${HEADER_FILES_L6_P2})
add_executable(lab6_pt2 part2/code/main.cpp)
target_link_libraries(lab6_pt2 lab6_part2_lib)