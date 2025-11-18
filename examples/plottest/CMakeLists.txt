# CMakeLists.txt for plottest
set(HEADER_FILES_PLOTTEST
	# None for this example
)

set(SOURCE_FILES_PLOTTEST
	code/main.cpp
)

# Add library target
add_library(plottest_lib ${SOURCE_FILES_PLOTTEST} ${HEADER_FILES_PLOTTEST})

# Link matplot to the library
target_link_libraries(plottest_lib matplot)

# Create executable
add_executable(plottest code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(plottest plottest_lib)
