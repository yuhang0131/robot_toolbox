# 示例程序

# 数学工具示例
add_executable(math_utils_example math_utils_example.cpp)
target_link_libraries(math_utils_example ${PROJECT_NAME})

# BitConverter 示例
add_executable(bit_converter_example bit_converter_example.cpp)
target_link_libraries(bit_converter_example ${PROJECT_NAME})

# ZLG CAN 示例
add_executable(zlg_can_example zlg_can_example.cpp)
target_link_libraries(zlg_can_example ${PROJECT_NAME})
# 禁用 PIE，因为 libcontrolcan.a 不支持 PIE
set_target_properties(zlg_can_example PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
