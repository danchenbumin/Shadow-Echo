/* #ifndef COMMON_H
#define COMMON_H

#include "raylib.h"
#include <vector>
#include <memory>

// 实体类型枚举
enum class EntityType {
    PLAYER,
    SHADOW,
    PLATFORM,
    PRESSURE_PLATE,
    DOOR,
    ENEMY,
    MOVING_PLATFORM,
    // ... 其他
};

// 基础实体结构（所有游戏对象的基础）
struct Entity {
    EntityType type;
    Vector2 position;
    Vector2 size;       // 宽高，用于碰撞
    bool active;
    // 可根据需要扩展
};

// 全局实体列表（由核心引擎维护）
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 动作枚举（输入）
enum class Action {
    NONE,
    LEFT,
    RIGHT,
    JUMP,
    SHADOW,
    PAUSE
};

#endif */
#ifndef COMMON_H
#define COMMON_H

#include "raylib.h"
#include <vector>
#include <memory>

// 实体类型枚举（已存在，补充注释）
enum class EntityType {
    PLAYER,
    SHADOW,
    PLATFORM,
    PRESSURE_PLATE,  // 压力板
    DOOR,            // 门
    ENEMY,
    MOVING_PLATFORM
};

// 基础实体结构（已存在）
struct Entity {
    EntityType type;
    Vector2 position;
    Vector2 size;       // 宽高，用于碰撞
    bool active;
};

// ========== 新增：压力板结构体（继承Entity） ==========
struct PressurePlate : public Entity {
    bool is_triggered;  // 是否被触发（玩家/影子踩中）
    float trigger_cooldown; // 触发冷却（避免频繁切换）
    float cooldown_timer;
};

// ========== 新增：门结构体（继承Entity） ==========
struct Door : public Entity {
    bool is_open;       // 是否开启
    // 关联的压力板ID（简化版：只要有任意压力板触发，门就开）
    // 进阶版可改为std::vector<int>关联多个压力板ID，此处简化
    bool linked_plate_triggered;
};

// 全局实体列表（已存在）
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 移动方向枚举（已存在）
enum class Direction {
    NONE,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

// 动作枚举（已存在）
enum class Action {
    NONE,
    LEFT,
    RIGHT,
    JUMP,
    SHADOW,
    PAUSE
};

#endif
