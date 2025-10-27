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
set(HEADER_FILES_WORDLE
  wordle/code/src/constants.h
  wordle/code/src/utils.h
  wordle/code/src/word_selector.h
  wordle/code/src/wordle_game.h
  wordle/code/src/wordle_ui.h
  )

set(SOURCE_FILES_WORDLE
	wordle/code/wordle.cpp
  wordle/code/src/utils.cpp
  wordle/code/src/word_selector.cpp
  wordle/code/src/wordle_game.cpp
  wordle/code/src/wordle_ui.cpp
)

add_executable(a1_wordle ${HEADER_FILES_WORDLE} ${SOURCE_FILES_WORDLE})

# Add include directory for header files
target_include_directories(a1_wordle PRIVATE wordle/code/src)

# Link to libraries for Wordle
target_link_libraries(a1_wordle PRIVATE 
  absl::flags 
  absl::flags_parse
  absl::status
  absl::statusor
  absl::log
  absl::log_internal_message
)
target_link_libraries(a1_wordle PRIVATE ftxui::screen ftxui::dom ftxui::component)