# CMakeLists.txt for lab0
set(HEADER_FILES_L1
	# None for this lab
)

set(SOURCE_FILES_L1
	code/lab1.cpp
)

# Add library target
add_library(lab1_lib ${SOURCE_FILES_L1} ${HEADER_FILES_L1})

# Create executable
add_executable(lab1 code/lab1.cpp)

# Link the library to the executable if needed
target_link_libraries(lab1 lab1_lib)
