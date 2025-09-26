# CMakeLists.txt for lab2
set(HEADER_FILES_L2
	code/bmplib.h
  code/drawing.h
)

set(SOURCE_FILES_L2
	code/bmplib.cpp
  code/drawing.cpp
  code/main.cpp
)

# Add library target
add_library(lab2_lib ${SOURCE_FILES_L2} ${HEADER_FILES_L2})

# Create executable
add_executable(lab2 code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(lab2 lab2_lib)
