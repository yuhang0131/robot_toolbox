# 测试程序
# 如果需要使用Google Test等测试框架，可以在这里添加

# 简单测试示例
add_executable(test_math_utils test_math_utils.cpp)
target_link_libraries(test_math_utils ${PROJECT_NAME})
add_test(NAME MathUtilsTest COMMAND test_math_utils)

# BitConverter 测试
add_executable(test_bit_converter test_bit_converter.cpp)
target_link_libraries(test_bit_converter ${PROJECT_NAME})
add_test(NAME BitConverterTest COMMAND test_bit_converter)
