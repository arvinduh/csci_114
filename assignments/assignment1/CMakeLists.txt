# CMakeLists.txt for assignment1

# Iris project
set(SOURCE_FILES_IRIS
	iris/code/iris.cpp
)

add_executable(a1_iris ${SOURCE_FILES_IRIS})

# Triangle project  
set(SOURCE_FILES_TRIANGLE
	triangle/code/triangle.cpp
)

add_executable(a1_triangle ${SOURCE_FILES_TRIANGLE})

# Wordle project
set(SOURCE_FILES_WORDLE
	wordle/code/wordle.cpp
)

add_executable(a1_wordle ${SOURCE_FILES_WORDLE})

# Link to libraries for Wordle
target_link_libraries(a1_wordle PRIVATE absl::flags absl::flags_parse)