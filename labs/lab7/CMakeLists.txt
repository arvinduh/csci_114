# CMakeLists.txt for lab7
set(HEADER_FILES_L7
  # None for this lab
)

set(SOURCE_FILES_L7
  code/main.cpp
)

# Add library target
add_library(lab7_lib ${SOURCE_FILES_L7} ${HEADER_FILES_L7}) 

# Create executable
add_executable(lab7 code/main.cpp)

# Link the library to the executable if needed
target_link_libraries(lab7 lab7_lib)
