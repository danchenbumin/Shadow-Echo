/* #include "M03_Physics.h"
#include "Common.h"
#include <vector>

float GRAVITY = 800.0f;

bool CheckCollision(Vector2 pos1, Vector2 size1, Vector2 pos2, Vector2 size2) {
    return (pos1.x < pos2.x + size2.x &&
            pos1.x + size1.x > pos2.x &&
            pos1.y < pos2.y + size2.y &&
            pos1.y + size1.y > pos2.y);
}

void MoveEntity(Entity& e, Vector2 delta, const std::vector<Entity*>& statics) {
    // 简单的移动，不考虑连续碰撞
    e.position.x += delta.x;
    e.position.y += delta.y;
    // 这里可以加入与 statics 的碰撞解析，基础版本先省略
}

void UpdatePhysics(float dt) {
    // 基础版本中，物理由角色状态机直接处理，这里留空
} */

#include "../include/M03_Physics.h"
#include "../include/Common.h"
#include "raylib.h"

// 全局实体列表声明
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 基础AABB碰撞检测
bool CheckCollision(Vector2 pos1, Vector2 size1, Vector2 pos2, Vector2 size2) {
    return CheckCollisionRecs(
        Rectangle{pos1.x, pos1.y, size1.x, size1.y},
        Rectangle{pos2.x, pos2.y, size2.x, size2.y}
    );
}

// 检测实体与指定类型的所有实体是否碰撞
bool CheckCollisionWithType(const Entity& entity, EntityType target_type) {
    for (const auto& target : g_entities) {
        if (target->type == target_type && target->active) {
            if (CheckCollision(
                entity.position, entity.size,
                target->position, target->size
            )) {
                return true;
            }
        }
    }
    return false;
}

// 移动实体并处理碰撞
void MoveEntity(Entity& entity, Vector2 delta) {
    // 先计算新位置
    Vector2 new_pos = {
        entity.position.x + delta.x,
        entity.position.y + delta.y
    };

    // 检测新位置是否和平台碰撞
    bool has_collision = false;
    for (const auto& target : g_entities) {
        if (target->type == EntityType::PLATFORM && target->active) {
            if (CheckCollision(
                new_pos, entity.size,
                target->position, target->size
            )) {
                has_collision = true;
                break;
            }
        }
    }

    // 无碰撞才更新位置
    if (!has_collision) {
        entity.position = new_pos;
    }
}