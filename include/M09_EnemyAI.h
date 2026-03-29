/* #ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "Common.h"

struct Enemy : public Entity {
    // AI状态
};

void UpdateEnemies(float dt);

#endif */
#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "Common.h"

// 敌人AI状态枚举
enum class EnemyAIState {
    PATROL,      // 巡逻状态
    CHASE,       // 追逐玩家状态
    DISTRACTED   // 被影子吸引状态
};

// 敌人结构体（继承Entity，补全所有成员）
struct Enemy : public Entity {
    // AI核心状态
    EnemyAIState ai_state;
    
    // 巡逻属性
    Vector2 patrol_start;   // 巡逻起点
    Vector2 patrol_end;     // 巡逻终点
    Vector2 current_patrol_target; // 当前巡逻目标
    float patrol_speed;     // 巡逻移动速度
    
    // 追逐属性
    float chase_speed;      // 追逐移动速度
    float chase_range;      // 追逐触发范围
    float distract_range;   // 影子吸引触发范围
    float distract_cooldown;// 被吸引后的冷却时间
    float cooldown_timer;   // 冷却计时器
};

// 函数声明
void UpdateEnemies(float dt);

#endif