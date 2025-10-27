/**
 * @file main.cpp
 * @brief 示例：在外部项目中使用 robot_toolbox
 */

#include "robot_toolbox/math_utils.h"
#include "robot_toolbox/zlg_can.hpp"

#include <iostream>
#include <vector>

using namespace robot_toolbox;

// 示例1: 使用数学工具
void example_math_utils() {
    std::cout << "\n=== 数学工具示例 ===" << std::endl;
    
    // 角度弧度转换
    double deg = 45.0;
    double rad = MathUtils::degToRad(deg);
    std::cout << deg << " degrees = " << rad << " radians" << std::endl;
    
    // 数值限制
    double value = 15.0;
    double clamped = MathUtils::clamp(value, 0.0, 10.0);
    std::cout << "Clamp " << value << " to [0, 10]: " << clamped << std::endl;
    
    // 线性插值
    double lerp_result = MathUtils::lerp(0.0, 100.0, 0.5);
    std::cout << "Lerp from 0 to 100 at t=0.5: " << lerp_result << std::endl;
    
    // 向量模
    std::vector<double> vec = {3.0, 4.0};
    double norm = MathUtils::vectorNorm(vec);
    std::cout << "Norm of [3, 4]: " << norm << std::endl;
}

// 示例2: 使用 ZLG CAN（需要硬件）
void example_zlg_can() {
    std::cout << "\n=== ZLG CAN 示例 ===" << std::endl;
    
    try {
        // 注意：这需要实际的 ZLG CAN 硬件
        std::cout << "尝试初始化 ZLG CAN (500kbps)..." << std::endl;
        
        ZlgCan can(500, 500);
        std::cout << "✅ ZLG CAN 初始化成功" << std::endl;
        
        // 发送测试数据
        std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
        int ret = can.can1_send(0x123, data);
        
        if (ret == 0) {
            std::cout << "✅ CAN1 发送成功" << std::endl;
        } else {
            std::cout << "⚠️ CAN1 发送失败: " << ret << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cout << "❌ ZLG CAN 错误 (可能没有硬件连接): " << e.what() << std::endl;
        std::cout << "   这是正常的，如果没有 CAN 设备的话。" << std::endl;
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  robot_toolbox 外部项目使用示例" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // 运行各个示例
    example_math_utils();
    example_zlg_can();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "  所有示例运行完成！" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
