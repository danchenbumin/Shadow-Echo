/* #include "M08_MechanicRender.h"

void DrawMechanics() {
    // 基础版本无机关绘制
} */
#include "M08_MechanicRender.h"
#include "Common.h"
#include "raylib.h"
#include "M13_Camera.h"  // 引入摄像机偏移接口

// 全局实体列表声明（与main.cpp匹配）
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 机关颜色常量（全大写下划线，符合命名规范）
#define PLATE_COLOR_UNTRIGGERED GRAY    // 压力板未触发颜色
#define PLATE_COLOR_TRIGGERED GREEN     // 压力板触发颜色
#define DOOR_COLOR_CLOSED BROWN          // 门关闭颜色
#define DOOR_COLOR_OPEN Color{139, 69, 19, 100} // 门开启颜色（半透明棕色）

void DrawMechanics(Vector2 camera_offset) {
    // 遍历所有实体，筛选并绘制机关
    for (const auto& entity : g_entities) {
        // 跳过非机关实体
        if (entity->type != EntityType::PRESSURE_PLATE && 
            entity->type != EntityType::DOOR) {
            continue;
        }

        // 计算绘制坐标（加上摄像机偏移）
        Vector2 draw_pos = {
            entity->position.x + camera_offset.x,
            entity->position.y + camera_offset.y
        };

        // ========== 绘制压力板 ==========
        if (entity->type == EntityType::PRESSURE_PLATE) {
            const PressurePlate* plate = static_cast<const PressurePlate*>(entity.get());
            // 根据触发状态选颜色
            Color plate_color = plate->is_triggered ? PLATE_COLOR_TRIGGERED : PLATE_COLOR_UNTRIGGERED;
            // 绘制压力板（矩形）
            DrawRectangleV(draw_pos, plate->size, plate_color);
            // 可选：绘制压力板边框（增强视觉效果）
            DrawRectangleLinesEx(
                Rectangle{draw_pos.x, draw_pos.y, plate->size.x, plate->size.y},
                2.0f, DARKGRAY
            );
        }

        // ========== 绘制门 ==========
        else if (entity->type == EntityType::DOOR) {
            const Door* door = static_cast<const Door*>(entity.get());
            // 根据开关状态选颜色
            Color door_color = door->is_open ? DOOR_COLOR_OPEN : DOOR_COLOR_CLOSED;
            // 绘制门（矩形）
            DrawRectangleV(draw_pos, door->size, door_color);
            // 可选：绘制门的把手（增强视觉效果）
            if (!door->is_open) {
                Vector2 handle_pos = {
                    draw_pos.x + door->size.x - 10.0f,
                    draw_pos.y + door->size.y / 2.0f
                };
                DrawCircleV(handle_pos, 3.0f, GOLD);
            }
        }
    }
}