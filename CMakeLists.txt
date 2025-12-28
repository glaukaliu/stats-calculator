cmake_minimum_required(VERSION 3.20)

project("stats_calc")

set(CMAKE_CXX_STANDARD 23)

set(SRC
    src/main.cpp
    src/dataset.cpp
	src/csv_reader.cpp  
	src/freq_table.cpp
	src/regression.cpp
	src/z_test.cpp 
	src/t_test.cpp
	src/z_test2.cpp
	src/t_test2.cpp
)

add_executable(stats_calc ${SRC})
target_include_directories(stats_calc PUBLIC include)

add_executable(all_tests
	tests/catch_amalgamated.cpp
	tests/test_dataset.cpp
	tests/test_statistics.cpp
	tests/test_frequency.cpp
	tests/test_regression.cpp
	tests/test_hypothesis.cpp
	tests/test_csv_reader.cpp
	src/dataset.cpp  
	src/csv_reader.cpp
	src/freq_table.cpp
	src/regression.cpp
	src/t_test.cpp
	src/t_test2.cpp
	src/z_test.cpp
	src/z_test2.cpp
)
target_include_directories(all_tests PUBLIC include tests)

enable_testing()
add_test(NAME AllTests COMMAND all_tests)
