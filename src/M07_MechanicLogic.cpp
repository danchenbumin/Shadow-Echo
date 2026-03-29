/* #include "M07_MechanicLogic.h"

void UpdateMechanics(float dt) {
    // 基础版本无机关
} */
#include "../include/M07_MechanicLogic.h"
#include "../include/M03_Physics.h"  // 引入碰撞检测函数
#include <vector>
#include <algorithm>

// 全局实体列表声明（与main.cpp匹配）
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 检测单个压力板是否被玩家/影子触发
bool CheckPressurePlateTrigger(const PressurePlate& plate) {
    // 遍历所有玩家/影子，检测是否与压力板碰撞
    for (const auto& entity : g_entities) {
        if (entity->type == EntityType::PLAYER || entity->type == EntityType::SHADOW) {
            if (CheckCollision(
                entity->position, entity->size,
                plate.position, plate.size
            )) {
                return true; // 有玩家/影子踩中，触发
            }
        }
    }
    return false;
}

// 更新所有门的状态
void UpdateDoorsState(bool any_plate_triggered) {
    for (auto& entity : g_entities) {
        if (entity->type == EntityType::DOOR) {
            // 类型转换为Door结构体
            Door* door = static_cast<Door*>(entity.get());
            // 更新门的开启状态：有任意压力板触发则开门
            door->is_open = any_plate_triggered;
            // 门开启时设为active=false（可穿过），关闭时active=true（不可穿过）
            // （配合M03物理碰撞：active=true的门会阻挡玩家）
            door->active = !door->is_open;
        }
    }
}

// 核心：更新所有机关逻辑
void UpdateMechanics(float dt) {
    bool any_plate_triggered = false; // 是否有任意压力板被触发

    // 第一步：遍历所有压力板，更新触发状态
    for (auto& entity : g_entities) {
        if (entity->type == EntityType::PRESSURE_PLATE) {
            PressurePlate* plate = static_cast<PressurePlate*>(entity.get());
            
            // 冷却计时更新
            if (plate->cooldown_timer > 0.0f) {
                plate->cooldown_timer -= dt;
            } else {
                plate->cooldown_timer = 0.0f;
            }

            // 检测触发状态（冷却结束后才更新）
            if (plate->cooldown_timer <= 0.0f) {
                plate->is_triggered = CheckPressurePlateTrigger(*plate);
                // 触发后启动冷却（避免帧级频繁切换）
                if (plate->is_triggered) {
                    plate->cooldown_timer = plate->trigger_cooldown;
                    any_plate_triggered = true; // 标记有压力板触发
                }
            }
        }
    }

    // 第二步：根据压力板状态更新门
    UpdateDoorsState(any_plate_triggered);
}