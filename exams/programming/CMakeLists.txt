# CMakeLists.txt for programming exam tasks

# Task 1
set(HEADER_FILES_TASK1
	# None for this task
)

set(SOURCE_FILES_TASK1
	task1/code/main.cpp
)

add_library(task1_lib ${SOURCE_FILES_TASK1} ${HEADER_FILES_TASK1})
add_executable(exam1_t1 task1/code/main.cpp)
target_link_libraries(exam1_t1 task1_lib)

# Task 2
set(HEADER_FILES_TASK2
	# None for this task
)

set(SOURCE_FILES_TASK2
	task2/code/main.cpp
)

add_library(task2_lib ${SOURCE_FILES_TASK2} ${HEADER_FILES_TASK2})
target_link_libraries(task2_lib matplot)
add_executable(exam1_t2 task2/code/main.cpp)
target_link_libraries(exam1_t2 task2_lib)

# Task 3
set(HEADER_FILES_TASK3
	# None for this task
)

set(SOURCE_FILES_TASK3
	task3/code/main.cpp
)

add_library(task3_lib ${SOURCE_FILES_TASK3} ${HEADER_FILES_TASK3})
target_link_libraries(task3_lib matplot)
add_executable(exam1_t3 task3/code/main.cpp)
target_link_libraries(exam1_t3 task3_lib)

