/* #include "M11_RenderBasic.h"
#include "raylib.h"

void DrawEntity(const Entity& e) {
    Color color;
    switch (e.type) {
        case EntityType::PLAYER: color = RED; break;
        case EntityType::SHADOW: color = {0, 255, 255, 128}; break;
        case EntityType::PLATFORM: color = GRAY; break;
        default: color = WHITE; break;
    }
    DrawRectangleV(e.position, e.size, color);
} */
#include "M11_RenderBasic.h"
#include "raylib.h"

// 实体颜色常量（全大写下划线，符合命名规范）
#define PLAYER_COLOR RED                  // 玩家颜色
#define SHADOW_COLOR Color{0, 255, 255, 128} // 影子颜色（半透明蓝）
#define PLATFORM_COLOR GRAY               // 平台颜色
#define ENEMY_COLOR PURPLE                // 敌人颜色
#define PLATE_COLOR_BASIC GRAY            // 压力板兜底颜色
#define DOOR_COLOR_BASIC BROWN            // 门兜底颜色
#define DEFAULT_COLOR WHITE               // 默认颜色

void DrawEntity(const Entity& e, Vector2 camera_offset) {
    // 1. 计算绘制坐标（加上摄像机偏移）
    Vector2 draw_pos = {
        e.position.x + camera_offset.x,
        e.position.y + camera_offset.y
    };

    // 2. 根据实体类型选择颜色
    Color color;
    switch (e.type) {
        case EntityType::PLAYER:
            color = PLAYER_COLOR;
            break;
        case EntityType::SHADOW:
            color = SHADOW_COLOR;
            break;
        case EntityType::PLATFORM:
            color = PLATFORM_COLOR;
            break;
        case EntityType::ENEMY:
            color = ENEMY_COLOR;
            break;
        case EntityType::PRESSURE_PLATE:
            color = PLATE_COLOR_BASIC; // 兜底：优先用M08绘制
            break;
        case EntityType::DOOR:
            color = DOOR_COLOR_BASIC;   // 兜底：优先用M08绘制
            break;
        default:
            color = DEFAULT_COLOR;
            break;
    }

    // 3. 绘制实体（矩形）
    DrawRectangleV(draw_pos, e.size, color);

    // 4. 可选：绘制实体边框（增强立体感）
    Color border_color = DARKGRAY;
    if (e.type == EntityType::PLAYER) border_color = MAROON;
    if (e.type == EntityType::ENEMY) border_color = DARKPURPLE;
    DrawRectangleLinesEx(
        Rectangle{draw_pos.x, draw_pos.y, e.size.x, e.size.y},
        2.0f,
        border_color
    );
}
