cmake_minimum_required(VERSION 3.10)
project(robot_toolbox VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成 compile_commands.json 用于 IDE 代码补全
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 设置输出目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 包含目录
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/third_party/include)

# 查找第三方库
find_library(CONTROLCAN_LIB 
    NAMES controlcan libcontrolcan
    PATHS ${PROJECT_SOURCE_DIR}/third_party/lib
    NO_DEFAULT_PATH
)

if(NOT CONTROLCAN_LIB)
    message(FATAL_ERROR "Cannot find libcontrolcan.a in ${PROJECT_SOURCE_DIR}/third_party/lib")
endif()

message(STATUS "Found controlcan library: ${CONTROLCAN_LIB}")

# libcontrolcan 依赖 libusb-0.1
find_library(USB_LIB usb)
if(NOT USB_LIB)
    message(WARNING "libusb not found. You may need to install libusb-dev: sudo apt install libusb-dev")
endif()


# 收集所有源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/robot_toolbox/*.h" "include/robot_toolbox/*.hpp")

# 创建静态库（仅生成静态库，因为 ZLG CAN 不支持动态库）
add_library(${PROJECT_NAME} STATIC ${SOURCES})

# 设置头文件为PUBLIC，以便其他项目可以使用
target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/third_party/include>
    $<INSTALL_INTERFACE:include>
)

# 链接第三方库
target_link_libraries(${PROJECT_NAME} PUBLIC ${CONTROLCAN_LIB} ${USB_LIB} pthread)


# 编译选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# 安装规则
install(TARGETS ${PROJECT_NAME}
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)

# 可选：构建示例
option(BUILD_EXAMPLES "Build examples" ON)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# 可选：构建测试
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
