#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <third_party/controlcan.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include "unistd.h"
#include <cstdint>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <atomic>

namespace robot_toolbox
{
class ZlgCan
{
public:
    ZlgCan(int baudrate1, int baudrate2);
    ~ZlgCan();
    int can1_send(uint32_t can_id, const std::vector<uint8_t> &data);
    int can2_send(uint32_t can_id, const std::vector<uint8_t> &data);
    bool can1_receive(uint32_t can_id, std::vector<uint8_t> &value) const;
    bool can2_receive(uint32_t can_id, std::vector<uint8_t> &value) const;
private:
    VCI_BOARD_INFO pInfo_;
    VCI_BOARD_INFO pInfo1_[50];
    // 波特率对应字典
    std::unordered_map<int, std::pair<uint8_t, uint8_t>> baudrate_dict_ = {
        {10, {0x31, 0x1C}},
        {20, {0x18, 0x1C}},
        {40, {0x87, 0xFF}},
        {50, {0x09, 0x1C}},
        {80, {0x83, 0xFF}},
        {100, {0x04, 0x1C}},
        {125, {0x03, 0x1C}},
        {200, {0x81, 0xFA}},
        {250, {0x01, 0x1C}},
        {400, {0x80, 0xFA}},
        {500, {0x00, 0x1C}},
        {666, {0x80, 0xB6}},
        {800, {0x00, 0x16}},
        {1000, {0x00, 0x14}},
        {33.33f, {0x09, 0x6F}},
        {66.66f, {0x04, 0x6F}},
        {83.33f, {0x03, 0x6F}}};
    std::thread receiver_thread_;
    std::unordered_map<uint32_t, std::vector<uint8_t>> can1_received_map_;
    std::unordered_map<uint32_t, std::vector<uint8_t>> can2_received_map_;
    
    // CAN通道互斥锁，防止接收和发送同时调用
    mutable std::mutex can1_mutex_;
    mutable std::mutex can2_mutex_;
    
    // 线程控制标志
    std::atomic<bool> receiver_running_;
    
    // 辅助函数：日志输出
    void log_info(const char* format, ...) const;
    void log_error(const char* format, ...) const;
    void log_hex_data(const char* prefix, uint32_t can_id, const std::vector<uint8_t>& data) const;
};
}