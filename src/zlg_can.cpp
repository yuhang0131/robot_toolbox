#include "robot_toolbox/zlg_can.hpp"
#include <cstdarg>
#include <cstring>

namespace robot_toolbox
{

// 日志输出辅助函数
void ZlgCan::log_info(const char* format, ...) const
{
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    time_t now = time(nullptr);
    struct tm* timeinfo = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    printf("[ZLG_CAN INFO][%s] %s\n", time_str, buffer);
    fflush(stdout);
}

void ZlgCan::log_error(const char* format, ...) const
{
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    time_t now = time(nullptr);
    struct tm* timeinfo = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    fprintf(stderr, "[ZLG_CAN ERROR][%s] %s\n", time_str, buffer);
    fflush(stderr);
}

void ZlgCan::log_hex_data(const char* prefix, uint32_t can_id, const std::vector<uint8_t>& data) const
{
    std::ostringstream oss;
    oss << prefix << " ID=0x" << std::hex << std::setw(8) << std::setfill('0') << can_id 
        << " Data=[";
    for (size_t i = 0; i < data.size(); ++i)
    {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(data[i]);
        if (i < data.size() - 1) oss << " ";
    }
    oss << "]";
    log_info("%s", oss.str().c_str());
}

ZlgCan::ZlgCan(int baudrate1, int baudrate2) : receiver_running_(false)
{
    log_info("Initializing ZLG CAN driver (CAN1=%d kbps, CAN2=%d kbps)", baudrate1, baudrate2);
    
    try
    {
        // 检查波特率是否支持
        if (baudrate_dict_.find(baudrate1) == baudrate_dict_.end())
        {
            log_error("Unsupported baudrate for CAN1: %d", baudrate1);
            throw std::invalid_argument("Unsupported CAN1 baudrate");
        }
        if (baudrate_dict_.find(baudrate2) == baudrate_dict_.end())
        {
            log_error("Unsupported baudrate for CAN2: %d", baudrate2);
            throw std::invalid_argument("Unsupported CAN2 baudrate");
        }
        
        // 打开设备
        log_info("Opening VCI_USBCAN2 device...");
        int open_result = VCI_OpenDevice(VCI_USBCAN2, 0, 0);
        if (open_result != 1)
        {
            log_error("Failed to open VCI_USBCAN2 device (result=%d)", open_result);
            throw std::runtime_error("Failed to open CAN device");
        }
        log_info("Device opened successfully");
        
        // 初始化CAN1
        VCI_INIT_CONFIG config;
        config.AccCode = 0;
        config.AccMask = 0xFFFFFFFF;
        config.Filter = 0;
        config.Timing0 = baudrate_dict_[baudrate1].first;
        config.Timing1 = baudrate_dict_[baudrate1].second;
        config.Mode = 0;
        
        log_info("Initializing CAN1 (Timing0=0x%02X, Timing1=0x%02X)...", 
                 config.Timing0, config.Timing1);
        int init_result1 = VCI_InitCAN(VCI_USBCAN2, 0, 0, &config);
        if (init_result1 != 1)
        {
            log_error("Failed to initialize CAN1 (result=%d)", init_result1);
            VCI_CloseDevice(VCI_USBCAN2, 0);
            throw std::runtime_error("Failed to initialize CAN1");
        }
        
        // 初始化CAN2
        VCI_INIT_CONFIG config2;
        config2.AccCode = 0;
        config2.AccMask = 0xFFFFFFFF;
        config2.Filter = 0;
        config2.Timing0 = baudrate_dict_[baudrate2].first;
        config2.Timing1 = baudrate_dict_[baudrate2].second;
        config2.Mode = 0;
        
        log_info("Initializing CAN2 (Timing0=0x%02X, Timing1=0x%02X)...", 
                 config2.Timing0, config2.Timing1);
        int init_result2 = VCI_InitCAN(VCI_USBCAN2, 0, 1, &config2);
        if (init_result2 != 1)
        {
            log_error("Failed to initialize CAN2 (result=%d)", init_result2);
            VCI_CloseDevice(VCI_USBCAN2, 0);
            throw std::runtime_error("Failed to initialize CAN2");
        }
        
        // 启动CAN通道
        log_info("Starting CAN channels...");
        int start_result1 = VCI_StartCAN(VCI_USBCAN2, 0, 0);
        int start_result2 = VCI_StartCAN(VCI_USBCAN2, 0, 1);
        
        if (start_result1 != 1 || start_result2 != 1)
        {
            log_error("Failed to start CAN channels (CAN1=%d, CAN2=%d)", 
                     start_result1, start_result2);
            VCI_CloseDevice(VCI_USBCAN2, 0);
            throw std::runtime_error("Failed to start CAN channels");
        }
        log_info("CAN channels started successfully");
        
        // 启动接收线程
        receiver_running_ = true;
    
        // 开始接收线程
        log_info("Starting receiver thread...");
        receiver_thread_ = std::thread([this]() {
            log_info("Receiver thread started");
            VCI_CAN_OBJ rec[3000];
            int ind = 0;
            
            while (receiver_running_)
            {
                try
                {
                    // CAN1通道接收，使用互斥锁防止与发送同时调用
                    {
                        std::lock_guard<std::mutex> lock(can1_mutex_);
                        int reclen = VCI_Receive(VCI_USBCAN2, 0, ind, rec, 3000, 100);
                        if (reclen > 0)
                        {
                            // log_info("CAN1 received %d frames", reclen);
                            for (int j = 0; j < reclen; j++)
                            {
                                std::vector<uint8_t> data_vec;
                                for (int i = 0; i < rec[j].DataLen; i++)
                                {
                                    data_vec.push_back(rec[j].Data[i]);
                                }
                                can1_received_map_[rec[j].ID] = data_vec;
                                // log_hex_data("CAN1 RX", rec[j].ID, data_vec);
                            }
                        }
                        else if (reclen < 0)
                        {
                            log_error("CAN1 VCI_Receive error: %d", reclen);
                        }
                    }
                    
                    // CAN2通道接收，使用互斥锁防止与发送同时调用
                    {
                        std::lock_guard<std::mutex> lock(can2_mutex_);
                        int reclen2 = VCI_Receive(VCI_USBCAN2, 0, 1, rec, 3000, 100);
                        if (reclen2 > 0)
                        {
                            // log_info("CAN2 received %d frames", reclen2);
                            for (int j = 0; j < reclen2; j++)
                            {
                                std::vector<uint8_t> data_vec;
                                for (int i = 0; i < rec[j].DataLen; i++)
                                {
                                    data_vec.push_back(rec[j].Data[i]);
                                }
                                can2_received_map_[rec[j].ID] = data_vec;
                                // log_hex_data("CAN2 RX", rec[j].ID, data_vec);
                            }
                        }
                        else if (reclen2 < 0)
                        {
                            log_error("CAN2 VCI_Receive error: %d", reclen2);
                        }
                    }
                }
                catch (const std::exception& e)
                {
                    log_error("Exception in receiver thread: %s", e.what());
                }
                catch (...)
                {
                    log_error("Unknown exception in receiver thread");
                }
                
                std::this_thread::sleep_for(std::chrono::milliseconds(30));
            }
            
            log_info("Receiver thread stopped");
        });
        
        log_info("ZLG CAN driver initialized successfully");
    }
    catch (const std::exception& e)
    {
        log_error("Failed to initialize ZLG CAN driver: %s", e.what());
        throw;
    }
    catch (...)
    {
        log_error("Unknown error during ZLG CAN driver initialization");
        throw;
    }
}

ZlgCan::~ZlgCan()
{
    log_info("Destroying ZLG CAN driver...");
    
    try
    {
        // 停止接收线程
        receiver_running_ = false;
        
        if (receiver_thread_.joinable())
        {
            log_info("Waiting for receiver thread to stop...");
            receiver_thread_.join();
            log_info("Receiver thread stopped");
        }
        
        // 关闭设备
        log_info("Closing VCI_USBCAN2 device...");
        int close_result = VCI_CloseDevice(VCI_USBCAN2, 0);
        if (close_result == 1)
        {
            log_info("Device closed successfully");
        }
        else
        {
            log_error("Failed to close device (result=%d)", close_result);
        }
    }
    catch (const std::exception& e)
    {
        log_error("Exception during cleanup: %s", e.what());
    }
    catch (...)
    {
        log_error("Unknown exception during cleanup");
    }
}

int ZlgCan::can1_send(uint32_t can_id, const std::vector<uint8_t> &data)
{
    try
    {
        if (data.empty() || data.size() > 8)
        {
            log_error("CAN1 send failed: invalid data length %zu (must be 1-8)", data.size());
            return 0;
        }
        
        std::lock_guard<std::mutex> lock(can1_mutex_);
        
        VCI_CAN_OBJ send_obj;
        send_obj.ID = can_id;
        send_obj.SendType = 0;
        send_obj.RemoteFlag = 0;
        send_obj.ExternFlag = 1; // 扩展帧
        send_obj.DataLen = static_cast<uint8_t>(data.size());
        for (size_t i = 0; i < data.size() && i < 8; ++i)
        {
            send_obj.Data[i] = data[i];
        }
        
        // log_hex_data("CAN1 TX", can_id, data);
        
        int result = VCI_Transmit(VCI_USBCAN2, 0, 0, &send_obj, 1);
        if (result != 1)
        {
            log_error("CAN1 VCI_Transmit failed (result=%d)", result);
            return 0;
        }
        
        return 1;
    }
    catch (const std::exception& e)
    {
        log_error("Exception in CAN1 send: %s", e.what());
        return 0;
    }
    catch (...)
    {
        log_error("Unknown exception in CAN1 send");
        return 0;
    }
}

int ZlgCan::can2_send(uint32_t can_id, const std::vector<uint8_t> &data)
{
    try
    {
        if (data.empty() || data.size() > 8)
        {
            // log_error("CAN2 send failed: invalid data length %zu (must be 1-8)", data.size());
            return 0;
        }
        
        std::lock_guard<std::mutex> lock(can2_mutex_);
        
        VCI_CAN_OBJ send_obj;
        send_obj.ID = can_id;
        send_obj.SendType = 0;
        send_obj.RemoteFlag = 0;
        send_obj.ExternFlag = 1; // 扩展帧
        send_obj.DataLen = static_cast<uint8_t>(data.size());
        for (size_t i = 0; i < data.size() && i < 8; ++i)
        {
            send_obj.Data[i] = data[i];
        }
        
        // log_hex_data("CAN2 TX", can_id, data);
        
        int result = VCI_Transmit(VCI_USBCAN2, 0, 1, &send_obj, 1);
        if (result != 1)
        {
            log_error("CAN2 VCI_Transmit failed (result=%d)", result);
            return 0;
        }
        
        return 1;
    }
    catch (const std::exception& e)
    {
        log_error("Exception in CAN2 send: %s", e.what());
        return 0;
    }
    catch (...)
    {
        log_error("Unknown exception in CAN2 send");
        return 0;
    }
}

bool ZlgCan::can1_receive(uint32_t can_id, std::vector<uint8_t> &value) const
{
    try
    {
        std::lock_guard<std::mutex> lock(can1_mutex_);
        auto it = can1_received_map_.find(can_id);
        if (it != can1_received_map_.end())
        {
            value = it->second;
            return true;
        }
        return false;
    }
    catch (const std::exception& e)
    {
        log_error("Exception in CAN1 receive (ID=0x%08X): %s", can_id, e.what());
        return false;
    }
    catch (...)
    {
        log_error("Unknown exception in CAN1 receive (ID=0x%08X)", can_id);
        return false;
    }
}

bool ZlgCan::can2_receive(uint32_t can_id, std::vector<uint8_t> &value) const
{
    try
    {
        std::lock_guard<std::mutex> lock(can2_mutex_);
        auto it = can2_received_map_.find(can_id);
        if (it != can2_received_map_.end())
        {
            value = it->second;
            return true;
        }
        return false;
    }
    catch (const std::exception& e)
    {
        log_error("Exception in CAN2 receive (ID=0x%08X): %s", can_id, e.what());
        return false;
    }
    catch (...)
    {
        log_error("Unknown exception in CAN2 receive (ID=0x%08X)", can_id);
        return false;
    }
}

}  // namespace zlg_can