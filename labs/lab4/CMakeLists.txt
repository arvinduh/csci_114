# CMakeLists.txt for lab4
set(HEADER_FILES_L4
)

set(SOURCE_FILES_L4
	code/lab4.cpp
)

# Add library target
add_library(lab4_lib ${SOURCE_FILES_L4} ${HEADER_FILES_L4}) 

# Create executable
add_executable(lab4 code/lab4.cpp)

# Link the library to the executable if needed
target_link_libraries(lab4 lab4_lib)
