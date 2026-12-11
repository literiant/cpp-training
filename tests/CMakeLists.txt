set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

ADD_SUBDIRECTORY(googletest EXCLUDE_FROM_ALL)
# 递归收录 tests 及子目录（common/、各车型 cpp）
FILE(GLOB_RECURSE SOURCE "*.cpp")
ADD_EXECUTABLE(training_main ${SOURCE})
# 让 "common/..." 前缀包含可从 tests 根解析
TARGET_INCLUDE_DIRECTORIES(training_main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
TARGET_LINK_LIBRARIES(training_main training gtest_main)

ADD_TEST(NAME training_main COMMAND training_main)
