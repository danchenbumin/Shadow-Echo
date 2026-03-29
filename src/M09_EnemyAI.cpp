/* #include "M09_EnemyAI.h"

void UpdateEnemies(float dt) {
    // 基础版本无敌
} */
/* #ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "Common.h" */

// ========== 新增：敌人AI状态枚举 ==========
/* enum class EnemyAIState {
    PATROL,      // 巡逻状态
    CHASE,       // 追逐玩家状态
    DISTRACTED   // 被影子吸引状态
}; */

// ========== 完善：敌人结构体（继承Entity） ==========
/* struct Enemy : public Entity {
    // AI核心状态
    EnemyAIState ai_state;
    
    // 巡逻属性
    Vector2 patrol_start;   // 巡逻起点
    Vector2 patrol_end;     // 巡逻终点
    Vector2 current_patrol_target; // 当前巡逻目标（起点/终点）
    float patrol_speed;     // 巡逻移动速度
    
    // 追逐属性
    float chase_speed;      // 追逐移动速度
    float chase_range;      // 追逐触发范围（距离玩家的像素距离）
    
    // 影子吸引属性
    float distract_range;   // 影子吸引触发范围
    float distract_cooldown;// 被吸引后的冷却时间（秒）
    float cooldown_timer;   // 冷却计时器
}; */

/**
 * @brief 更新所有敌人的AI逻辑（巡逻、追逐、影子吸引）
 * @param dt 帧时间（秒），保证帧率无关
 * @note 核心逻辑：
 * 1. 遍历所有Enemy实体；
 * 2. 优先级检测：影子吸引 > 玩家追逐 > 巡逻；
 * 3. 调用M03的MoveEntity处理移动+碰撞。
 */
/* void UpdateEnemies(float dt); */

// ========== 新增：辅助函数声明 ==========
/**
 * @brief 检测是否有影子在敌人的吸引范围内
 * @param enemy 敌人实体引用
 * @return true=有影子在范围内，false=无
 */
/* bool CheckShadowInDistractRange(const Enemy& enemy); */

/**
 * @brief 检测玩家是否在敌人的追逐范围内
 * @param enemy 敌人实体引用
 * @return true=玩家在范围内，false=无
 */
/* bool CheckPlayerInChaseRange(const Enemy& enemy); */

/**
 * @brief 更新敌人的巡逻逻辑（在起点/终点间移动）
 * @param enemy 敌人实体引用
 * @param dt 帧时间
 */
/* void UpdateEnemyPatrol(Enemy& enemy, float dt); */

/**
 * @brief 更新敌人的追逐逻辑（朝玩家移动）
 * @param enemy 敌人实体引用
 * @param dt 帧时间
 */
/* void UpdateEnemyChase(Enemy& enemy, float dt); */

/**
 * @brief 更新敌人的被吸引逻辑（停止移动，冷却后恢复）
 * @param enemy 敌人实体引用
 * @param dt 帧时间
 */
/* void UpdateEnemyDistracted(Enemy& enemy, float dt);

#endif
 */
#include "M09_EnemyAI.h"
#include "M03_Physics.h"
#include "M04_PlayerState.h"  // 新增：引入Player结构体的定义
#include "raylib.h"
#include <vector>
#include <cmath>

// 全局实体列表声明（和main.cpp匹配）
extern std::vector<std::unique_ptr<Entity>> g_entities;

// 敌人AI常量
#define DEFAULT_PATROL_SPEED 100.0f
#define DEFAULT_CHASE_SPEED 150.0f
#define DEFAULT_CHASE_RANGE 200.0f
#define DEFAULT_DISTRACT_RANGE 150.0f
#define DEFAULT_DISTRACT_COOLDOWN 2.0f

// 后续代码保持不变...

// 计算两点距离的辅助函数
static float GetDistance(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrt(dx*dx + dy*dy);
}

// 检测影子是否在吸引范围内
bool CheckShadowInDistractRange(const Enemy& enemy) {
    for (const auto& entity : g_entities) {
        if (entity->type == EntityType::SHADOW) {
            float distance = GetDistance(enemy.position, entity->position);
            if (distance <= enemy.distract_range) {
                return true;
            }
        }
    }
    return false;
}

// 检测玩家是否在追逐范围内
bool CheckPlayerInChaseRange(const Enemy& enemy) {
    for (const auto& entity : g_entities) {
        if (entity->type == EntityType::PLAYER) {
            float distance = GetDistance(enemy.position, entity->position);
            if (distance <= enemy.chase_range) {
                return true;
            }
        }
    }
    return false;
}

// 更新巡逻逻辑
void UpdateEnemyPatrol(Enemy& enemy, float dt) {
    float distance_to_target = GetDistance(enemy.position, enemy.current_patrol_target);
    if (distance_to_target < 5.0f) {
        if (enemy.current_patrol_target.x == enemy.patrol_start.x && 
            enemy.current_patrol_target.y == enemy.patrol_start.y) {
            enemy.current_patrol_target = enemy.patrol_end;
        } else {
            enemy.current_patrol_target = enemy.patrol_start;
        }
    }

    Vector2 direction = {0.0f, 0.0f};
    if (enemy.current_patrol_target.x > enemy.position.x) {
        direction.x = 1.0f;
    } else if (enemy.current_patrol_target.x < enemy.position.x) {
        direction.x = -1.0f;
    }

    Vector2 delta = {
        direction.x * enemy.patrol_speed * dt,
        0.0f
    };

    MoveEntity(enemy, delta);
}

// 更新追逐逻辑
void UpdateEnemyChase(Enemy& enemy, float dt) {
    Player* player = nullptr;
    for (auto& entity : g_entities) {
        if (entity->type == EntityType::PLAYER) {
            player = static_cast<Player*>(entity.get());
            break;
        }
    }
    if (!player) return;

    Vector2 direction = {0.0f, 0.0f};
    if (player->position.x > enemy.position.x) {
        direction.x = 1.0f;
    } else if (player->position.x < enemy.position.x) {
        direction.x = -1.0f;
    }

    Vector2 delta = {
        direction.x * enemy.chase_speed * dt,
        0.0f
    };

    MoveEntity(enemy, delta);
}

// 更新被吸引逻辑
void UpdateEnemyDistracted(Enemy& enemy, float dt) {
    if (enemy.cooldown_timer > 0.0f) {
        enemy.cooldown_timer -= dt;
    } else {
        enemy.cooldown_timer = 0.0f;
        enemy.ai_state = EnemyAIState::PATROL;
        return;
    }
}

// 核心更新函数
void UpdateEnemies(float dt) {
    for (auto& entity : g_entities) {
        if (entity->type != EntityType::ENEMY) {
            continue;
        }

        Enemy* enemy = static_cast<Enemy*>(entity.get());

        // AI状态优先级：被吸引 > 追逐 > 巡逻
        if (CheckShadowInDistractRange(*enemy)) {
            enemy->ai_state = EnemyAIState::DISTRACTED;
            enemy->cooldown_timer = enemy->distract_cooldown;
        }
        else if (enemy->ai_state != EnemyAIState::DISTRACTED && CheckPlayerInChaseRange(*enemy)) {
            enemy->ai_state = EnemyAIState::CHASE;
        }
        else if (enemy->ai_state != EnemyAIState::DISTRACTED) {
            enemy->ai_state = EnemyAIState::PATROL;
        }

        // 执行对应状态的逻辑
        switch (enemy->ai_state) {
            case EnemyAIState::PATROL:
                UpdateEnemyPatrol(*enemy, dt);
                break;
            case EnemyAIState::CHASE:
                UpdateEnemyChase(*enemy, dt);
                break;
            case EnemyAIState::DISTRACTED:
                UpdateEnemyDistracted(*enemy, dt);
                break;
        }
    }
}