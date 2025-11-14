# CMakeLists.txt for lab5

# Part 1
set(HEADER_FILES_L5_P1
	src/timer.hpp
  src/constants.h
)

set(SOURCE_FILES_L5_P1
	part1/code/part1.cpp
)

add_library(lab5_part1_lib ${SOURCE_FILES_L5_P1} ${HEADER_FILES_L5_P1})
add_executable(lab5_pt1 part1/code/part1.cpp)
target_link_libraries(lab5_pt1 lab5_part1_lib)

# Part 2
set(HEADER_FILES_L5_P2
	src/timer.hpp
  src/constants.h
  
)

set(SOURCE_FILES_L5_P2
	part2/code/part2.cpp
)

add_library(lab5_part2_lib ${SOURCE_FILES_L5_P2} ${HEADER_FILES_L5_P2})
add_executable(lab5_pt2 part2/code/part2.cpp)
target_link_libraries(lab5_pt2 lab5_part2_lib)

# Part 3
set(HEADER_FILES_L5_P3
	src/timer.hpp
  src/constants.h
)

set(SOURCE_FILES_L5_P3
	part3/code/part3.cpp
)

add_library(lab5_part3_lib ${SOURCE_FILES_L5_P3} ${HEADER_FILES_L5_P3})
add_executable(lab5_pt3 part3/code/part3.cpp)
target_link_libraries(lab5_pt3 lab5_part3_lib)

# Part 4
set(HEADER_FILES_L5_P4
	src/timer.hpp
  src/constants.h
)

set(SOURCE_FILES_L5_P4
	part4/code/part4.cpp
)

add_library(lab5_part4_lib ${SOURCE_FILES_L5_P4} ${HEADER_FILES_L5_P4})
add_executable(lab5_pt4 part4/code/part4.cpp)
target_link_libraries(lab5_pt4 lab5_part4_lib)
