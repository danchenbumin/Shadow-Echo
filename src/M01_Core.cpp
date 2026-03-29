#include "../include/M01_Core.h"
#include "raylib.h"
#include "../include/Common.h"  // 只改这一行！
#include <vector>
#include <memory>
// 定义全局实体列表（必须有且仅有这一个定义）
std::vector<std::unique_ptr<Entity>> g_entities;
//这句话，是在代码无错误时，解决编译运行错误

void InitCore() {
    InitWindow(800, 600, "Shadow Echo - 基础框架");
    SetTargetFPS(60);
}

void ShutdownCore() {
    CloseWindow();
}

void RunGameLoop() {
    // 主循环已在 main.cpp 中实现，此处留空
}