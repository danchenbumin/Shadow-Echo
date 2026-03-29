/* #ifndef PLAYER_STATE_H
#define PLAYER_STATE_H

#include "Common.h"

struct Player : public Entity {
    bool onGround;
    bool canJump;
    float jumpCooldown;
    // 影子能量等
};

void InitPlayer(Player& player);
void UpdatePlayer(Player& player, Action action, float dt);

#endif */
//上面是原始代码
#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H

#include "Common.h"

// 玩家实体结构（继承自Entity，符合大驼峰类名规范）
struct Player : public Entity {
    bool onGround;          // 是否在地面（小写下划线）
    bool canJump;           // 是否可跳跃
    float jump_cooldown;    // 跳跃冷却时间（秒），修正命名规范
    float jump_cooldown_timer; // 跳跃冷却计时器（秒）
    
    // 新增：影子冷却相关（M04职责要求）
    float shadow_cooldown;  // 影子生成冷却时间（秒）
    float shadow_cooldown_timer; // 影子冷却计时器（秒）
};

/**
 * @brief 初始化玩家状态
 * @param player 玩家实体引用（需确保非空）
 */
void InitPlayer(Player& player);

/**
 * @brief 更新玩家状态（输入处理、状态切换、调用物理模块）
 * @param player 玩家实体引用
 * @param action 输入动作（M02返回的枚举）
 * @param dt 帧时间（秒，保证帧率无关）
 */
void UpdatePlayer(Player& player, Action action, float dt);

/**
 * @brief 判断玩家是否可生成影子（冷却是否结束）
 * @param player 玩家实体引用
 * @return true=可生成，false=冷却中
 */
bool CanSpawnShadow(Player& player);

#endif
