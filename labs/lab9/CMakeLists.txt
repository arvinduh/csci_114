# CMakeLists.txt for lab9
set(HEADER_FILES_L9
	code/hashtable.hpp
)

set(SOURCE_FILES_L9
	code/main.cpp
)

# Add library target
add_library(lab9_lib ${SOURCE_FILES_L9} ${HEADER_FILES_L9}) 

# Create executable
add_executable(lab9 code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(lab9 lab9_lib)
