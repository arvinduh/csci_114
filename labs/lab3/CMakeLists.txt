# CMakeLists.txt for lab3
set(HEADER_FILES_L3
	code/bmplib.h
  code/shapes.h
)

set(SOURCE_FILES_L3
	code/bmplib.cpp
  code/shapes.cpp
  code/main.cpp
)

# Add library target
add_library(lab3_lib ${SOURCE_FILES_L3} ${HEADER_FILES_L3}) 

# Create executable
add_executable(lab3 code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(lab3 lab3_lib)
