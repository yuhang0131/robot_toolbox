cmake_minimum_required(VERSION 3.10)
project(my_robot_app VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 选项：是否使用已安装的库
option(USE_INSTALLED "Use installed robot_toolbox library" OFF)

if(USE_INSTALLED)
    # 方式1: 使用已安装的库
    message(STATUS "Using installed robot_toolbox library")
    
    # 查找已安装的库
    find_library(ROBOT_TOOLBOX 
        NAMES robot_toolbox
        PATHS /usr/local/lib
    )
    
    if(NOT ROBOT_TOOLBOX)
        message(FATAL_ERROR "Cannot find installed robot_toolbox. Please run 'sudo make install' first.")
    endif()
    
    # 包含已安装的头文件
    include_directories(/usr/local/include)
    
else()
    # 方式2: 直接引用源码目录（推荐开发时使用）
    message(STATUS "Using robot_toolbox from source directory")
    
    # ⚠️ 修改这里的路径为你的 robot_toolbox 实际路径
    set(ROBOT_TOOLBOX_ROOT "/home/yuhang/Code/robot_toolbox")
    
    # 检查路径是否存在
    if(NOT EXISTS ${ROBOT_TOOLBOX_ROOT})
        message(FATAL_ERROR "robot_toolbox not found at: ${ROBOT_TOOLBOX_ROOT}")
    endif()
    
    # 查找编译好的库
    find_library(ROBOT_TOOLBOX 
        NAMES robot_toolbox
        PATHS ${ROBOT_TOOLBOX_ROOT}/build/lib
        NO_DEFAULT_PATH
    )
    
    if(NOT ROBOT_TOOLBOX)
        message(FATAL_ERROR "robot_toolbox library not built. Please run './build.sh' in ${ROBOT_TOOLBOX_ROOT}")
    endif()
    
    # 包含头文件目录
    include_directories(${ROBOT_TOOLBOX_ROOT}/include)
    include_directories(${ROBOT_TOOLBOX_ROOT}/third_party/include)
    
    # 查找第三方库（ZLG CAN）
    find_library(CONTROLCAN_LIB 
        NAMES controlcan libcontrolcan
        PATHS ${ROBOT_TOOLBOX_ROOT}/third_party/lib
        NO_DEFAULT_PATH
    )
    
    if(NOT CONTROLCAN_LIB)
        message(WARNING "libcontrolcan.a not found. ZLG CAN functions may not work.")
    else()
        message(STATUS "Found controlcan library: ${CONTROLCAN_LIB}")
    endif()
endif()

message(STATUS "Found robot_toolbox library: ${ROBOT_TOOLBOX}")

# 创建可执行文件
add_executable(${PROJECT_NAME} main.cpp)

# 链接库
target_link_libraries(${PROJECT_NAME} 
    ${ROBOT_TOOLBOX}
)

# 如果找到了 controlcan 库，也需要链接
if(CONTROLCAN_LIB)
    target_link_libraries(${PROJECT_NAME} ${CONTROLCAN_LIB})
endif()

# 链接系统库
target_link_libraries(${PROJECT_NAME}
    usb      # ZLG CAN 依赖
    pthread
)

# 如果使用 ZLG CAN，必须禁用 PIE
# 如果不使用 ZLG CAN，可以注释掉下面这段
set_target_properties(${PROJECT_NAME} PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)

# 输出信息
message(STATUS "")
message(STATUS "===== Build Configuration =====")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "robot_toolbox library: ${ROBOT_TOOLBOX}")
message(STATUS "===============================")
message(STATUS "")
