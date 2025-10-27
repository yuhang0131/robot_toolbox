#include "robot_toolbox/zlg_can.hpp"
#include <iostream>

int main() {
    try {
        // 创建 ZlgCan 对象，波特率设置为 500kbps
        robot_toolbox::ZlgCan can(500, 500);
        
        std::cout << "ZlgCan 初始化成功" << std::endl;
        
        // 测试发送数据
        std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
        int ret = can.can1_send(0x123, data);
        
        if (ret == 0) {
            std::cout << "CAN1 发送成功" << std::endl;
        } else {
            std::cout << "CAN1 发送失败: " << ret << std::endl;
        }
        
        // 测试接收数据
        std::vector<uint8_t> recv_data;
        if (can.can1_receive(0x123, recv_data)) {
            std::cout << "CAN1 接收到数据，长度: " << recv_data.size() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
