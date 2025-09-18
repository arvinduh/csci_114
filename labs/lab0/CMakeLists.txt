# CMakeLists.txt for lab0
set(HEADER_FILES_L0
	# None for this lab
)

set(SOURCE_FILES_L0
	code/main.cpp
)

# Add library target
add_library(lab0_lib ${SOURCE_FILES_L0} ${HEADER_FILES_L0})

# Create executable
add_executable(lab0 code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(lab0 lab0_lib)
