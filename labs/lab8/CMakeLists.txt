# CMakeLists.txt for lab4
set(HEADER_FILES_L8
)

set(SOURCE_FILES_L8
	code/main.cpp
)

# Add library target
add_library(lab8_lib ${SOURCE_FILES_L8} ${HEADER_FILES_L8}) 
target_include_directories(lab8_lib PUBLIC code)

# Create executable
add_executable(lab8 code/main.cpp)
target_include_directories(lab8 PUBLIC code)

# Link the library to the executable if needed
target_link_libraries(lab8 lab8_lib)

# copy data files to build directory
# I honestly didn't know this existed before lol
configure_file(code/iris.tsv iris.tsv COPYONLY)