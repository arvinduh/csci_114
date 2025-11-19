# Require CMAKE 3.20 or higher
cmake_minimum_required(VERSION 3.20)

# Project name
project(csci114_fa2025)

# Set C++ standard before fetching dependencies
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Libraries --------------------------------------------------
# FTXUI dependency
include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
  GIT_TAG        v6.1.9
)
FetchContent_MakeAvailable(ftxui)

# Abseil dependency
FetchContent_Declare(
  abseil-cpp
  GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
  GIT_TAG        20250814.1
)
FetchContent_MakeAvailable(abseil-cpp)

# Matplot++ dependency
FetchContent_Declare(
  matplotplusplus
  GIT_REPOSITORY https://github.com/alandefreitas/matplotplusplus.git
  GIT_TAG        v1.2.2
)
FetchContent_MakeAvailable(matplotplusplus)

# Compiler settings ------------------------------------------
# Turn on any compiler-specific flags
if (WIN32)
	# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /WX")
else()
	# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror")
	if ("$ENV{RELEASE}" STREQUAL "ON")
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
	endif()

	if ("$ENV{SANITIZE}" STREQUAL "ON")
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")
	endif()
	
	if(APPLE)
		set(CMAKE_XCODE_ATTRIBUTE_GCC_GENERATE_DEBUGGING_SYMBOLS[variant=Debug] "YES")
		set(CMAKE_XCODE_ATTRIBUTE_GCC_GENERATE_DEBUGGING_SYMBOLS[variant=MinSizeRel] "NO")
		set(CMAKE_XCODE_ATTRIBUTE_GCC_GENERATE_DEBUGGING_SYMBOLS[variant=RelWithDebInfo] "YES")
		set(CMAKE_XCODE_ATTRIBUTE_GCC_GENERATE_DEBUGGING_SYMBOLS[variant=Release] "NO")
	endif()
endif()

# Auto-discover and build lab subdirectories
file(GLOB LAB_DIRS "labs/lab*")

foreach(LAB_DIR ${LAB_DIRS})
    get_filename_component(LAB_NAME ${LAB_DIR} NAME)
    
    # Check if the lab directory has a CMakeLists.txt file
    if(EXISTS "${LAB_DIR}/CMakeLists.txt")
        message(STATUS "Adding lab subdirectory: ${LAB_NAME}")
        add_subdirectory(${LAB_DIR})
    endif()
endforeach()

# Auto-discover and build assignment subdirectories
file(GLOB ASSIGNMENT_DIRS "assignments/assignment*")

foreach(ASSIGNMENT_DIR ${ASSIGNMENT_DIRS})
    get_filename_component(ASSIGNMENT_NAME ${ASSIGNMENT_DIR} NAME)

    # Check if the assignment directory has a CMakeLists.txt file
    if(EXISTS "${ASSIGNMENT_DIR}/CMakeLists.txt")
        message(STATUS "Adding assignment subdirectory: ${ASSIGNMENT_NAME}")
        add_subdirectory(${ASSIGNMENT_DIR})
    endif()
endforeach()

# Auto-discover and build example subdirectories
file(GLOB EXAMPLE_DIRS "examples/*")

foreach(EXAMPLE_DIR ${EXAMPLE_DIRS})
    get_filename_component(EXAMPLE_NAME ${EXAMPLE_DIR} NAME)

    # Check if the example directory has a CMakeLists.txt file
    if(EXISTS "${EXAMPLE_DIR}/CMakeLists.txt")
        message(STATUS "Adding example subdirectory: ${EXAMPLE_NAME}")
        add_subdirectory(${EXAMPLE_DIR})
    endif()
endforeach()

# Add programming exam tasks
file(GLOB EXAM_DIRS "exams/*")

foreach(EXAM_DIR ${EXAM_DIRS})
    get_filename_component(EXAM_NAME ${EXAM_DIR} NAME)

    # Check if the exam directory has a CMakeLists.txt file
    if(EXISTS "${EXAM_DIR}/CMakeLists.txt")
        message(STATUS "Adding exam subdirectory: ${EXAM_NAME}")
        add_subdirectory(${EXAM_DIR})
    endif()
endforeach()