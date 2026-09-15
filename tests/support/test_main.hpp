/** @file test_main.hpp
 * @brief 单个测试分项入口；每个分项由 Python 在独立进程中执行并限时。
 */
#pragma once
#include "check.hpp"

/** @brief 按名称运行一个分项，输出可校验的成功标记。
 * @param argc 参数个数，必须为 4。
 * @param argv 程序名、分项名、种子、迭代数。
 * @return 0 为断言通过，1 为失败，2 为参数错误。
 */
int main(int argc, char** argv) {
    if (argc != 4) return 2;
    const std::string name = argv[1];
    try {
        lab::seed = std::stoull(argv[2]);
        lab::iterations = std::stoull(argv[3]);
        if (lab::iterations == 0) return 2;
        if (name == "basic")
            basic();
        else if (name == "edge")
            edge();
        else if (name == "model")
            model();
        else if (name == "stress")
            stress();
        else
            return 2;
        std::cout << "LAB_PASS " << name << "\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL " << name << ": " << error.what() << "\n";
    } catch (...) {
        std::cerr << "FAIL " << name << ": non-standard exception\n";
    }
    return 1;
}
