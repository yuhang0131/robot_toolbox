#ifndef ROBOT_TOOLBOX_MATH_UTILS_H
#define ROBOT_TOOLBOX_MATH_UTILS_H

#include <cmath>
#include <vector>

namespace robot_toolbox {

/**
 * @brief 数学工具类
 * 提供常用的数学运算功能
 */
class MathUtils {
public:
    /**
     * @brief 角度转弧度
     * @param degrees 角度值
     * @return 弧度值
     */
    static double degToRad(double degrees);

    /**
     * @brief 弧度转角度
     * @param radians 弧度值
     * @return 角度值
     */
    static double radToDeg(double radians);

    /**
     * @brief 限制值在指定范围内
     * @param value 待限制的值
     * @param min 最小值
     * @param max 最大值
     * @return 限制后的值
     */
    static double clamp(double value, double min, double max);

    /**
     * @brief 线性插值
     * @param start 起始值
     * @param end 结束值
     * @param t 插值系数 [0, 1]
     * @return 插值结果
     */
    static double lerp(double start, double end, double t);

    /**
     * @brief 计算向量的模
     * @param vec 向量
     * @return 向量的模
     */
    static double vectorNorm(const std::vector<double>& vec);
};

} // namespace robot_toolbox

#endif // ROBOT_TOOLBOX_MATH_UTILS_H
