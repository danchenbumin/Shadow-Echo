/* #ifndef CAMERA_H
#define CAMERA_H

#include "Common.h"

void InitCamera(Vector2 target);         // 初始化摄像机
void UpdateCamera(Vector2 target);       // 每帧更新摄像机位置
Vector2 GetCameraOffset();               // 获取摄像机偏移（用于绘制时转换坐标）

#endif */
//上面为修改前的代码

#ifndef CAMERA_H
#define CAMERA_H

#include "Common.h"

// 摄像机配置常量（符合项目命名规范：宏全大写下划线）
#define CAMERA_SMOOTH_FACTOR 8.0f    // 平滑跟随系数（值越大，跟随越快）
#define MAP_MIN_X 0.0f               // 地图左边界
#define MAP_MIN_Y 0.0f               // 地图上边界
#define MAP_MAX_X 2000.0f            // 地图右边界（可根据关卡配置调整）
#define MAP_MAX_Y 1000.0f            // 地图下边界（可根据关卡配置调整）

// 原有接口（保持兼容，不修改）
void InitCamera(Vector2 target);         // 初始化摄像机
void UpdateCamera(Vector2 target);       // 每帧更新摄像机位置
Vector2 GetCameraOffset();               // 获取摄像机偏移（用于绘制时转换坐标）

// 扩展接口（可选，用于动态设置地图边界）
void SetCameraBounds(float min_x, float min_y, float max_x, float max_y);

#endif
