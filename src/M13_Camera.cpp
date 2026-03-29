/* #include "M13_Camera.h"
#include "raylib.h"

static Vector2 offset = {0, 0};

void InitCamera(Vector2 target) {
    offset = { GetScreenWidth()/2 - target.x, GetScreenHeight()/2 - target.y };
}

void UpdateCamera(Vector2 target) {
    // 简单的跟随：保持玩家在屏幕中心
    offset = { GetScreenWidth()/2 - target.x, GetScreenHeight()/2 - target.y };
}

Vector2 GetCameraOffset() {
    return offset;
} */
//上面是修改前的代码

#include "../include/M13_Camera.h"
#include "raylib.h"

// 新增：自己实现线性插值函数，彻底解决Lerp未定义的兼容问题
static float Lerp(float start, float end, float t) {
    return start + t * (end - start);
}

// 模块内私有状态（静态变量，仅本文件可见）
static Vector2 current_offset = {0, 0};  // 当前摄像机偏移
static Vector2 target_offset = {0, 0};   // 目标偏移（玩家中心）
static float smooth_factor = CAMERA_SMOOTH_FACTOR;
static float map_min_x = MAP_MIN_X;
static float map_min_y = MAP_MIN_Y;
static float map_max_x = MAP_MAX_X;
static float map_max_y = MAP_MAX_Y;

// 初始化摄像机（重置状态）
void InitCamera(Vector2 target) {
    // 初始目标偏移：玩家在屏幕中心
    target_offset = { 
        GetScreenWidth()/2 - target.x, 
        GetScreenHeight()/2 - target.y 
    };
    // 初始当前偏移与目标一致，避免开局瞬移
    current_offset = target_offset;
}

// 动态设置地图边界（扩展接口）
void SetCameraBounds(float min_x, float min_y, float max_x, float max_y) {
    map_min_x = min_x;
    map_min_y = min_y;
    map_max_x = max_x;
    map_max_y = max_y;
}

// 每帧更新：平滑跟随 + 边界限制
void UpdateCamera(Vector2 target) {
    // 1. 计算目标偏移（玩家在屏幕中心的理想偏移）
    target_offset.x = GetScreenWidth()/2 - target.x;
    target_offset.y = GetScreenHeight()/2 - target.y;

    // 2. 边界限制：确保摄像机不超出地图范围
    // 计算摄像机的左/右/上/下边界（屏幕边缘对应的地图坐标）
    float cam_left = -current_offset.x;          // 摄像机左边界的地图X
    float cam_right = cam_left + GetScreenWidth();// 摄像机右边界的地图X
    float cam_top = -current_offset.y;           // 摄像机上边界的地图Y
    float cam_bottom = cam_top + GetScreenHeight();// 摄像机下边界的地图Y

    // 修正目标偏移：如果超出地图边界，强制拉回
    // 左边界限制
    if (cam_left < map_min_x) {
        target_offset.x = -map_min_x;
    }
    // 右边界限制
    if (cam_right > map_max_x) {
        target_offset.x = -(map_max_x - GetScreenWidth());
    }
    // 上边界限制
    if (cam_top < map_min_y) {
        target_offset.y = -map_min_y;
    }
    // 下边界限制
    if (cam_bottom > map_max_y) {
        target_offset.y = -(map_max_y - GetScreenHeight());
    }

    // 3. 平滑插值：当前偏移向目标偏移靠近（基于帧时间，保证帧率无关）
    float dt = GetFrameTime();
    current_offset.x = Lerp(current_offset.x, target_offset.x, smooth_factor * dt);
    current_offset.y = Lerp(current_offset.y, target_offset.y, smooth_factor * dt);
}

// 获取最终的摄像机偏移（供绘制时使用）
Vector2 GetCameraOffset() {
    return current_offset;
}