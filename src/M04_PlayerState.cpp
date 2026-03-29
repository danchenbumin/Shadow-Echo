/* #include "M04_PlayerState.h"
#include "M03_Physics.h"
#include <cstdio>  
#include "raylib.h"

void InitPlayer(Player& player) {
    player.type = EntityType::PLAYER;
    player.size = {30, 30};
    player.position = {100, 500};
    player.onGround = false;
    player.canJump = true;
}

void UpdatePlayer(Player& player, Action action, float dt) {
    // 简单的重力
    float vy = 0;
    if (!player.onGround) {
        vy = GRAVITY * dt;
    }

    // 水平移动
    float vx = 0;
    if (action == Action::LEFT) vx = -200 * dt;
    if (action == Action::RIGHT) vx = 200 * dt;

    // 跳跃
    if (action == Action::JUMP && player.onGround) {
        vy = -400;  // 瞬时速度
        player.onGround = false;
    }

    // 更新位置
    player.position.x += vx;
    player.position.y += vy;

    // 简单的平台碰撞检测（假设有一个静态平台在 y=550 处，宽 200，高 20）
    float groundY = 550;
    if (player.position.y + player.size.y >= groundY && 
        player.position.y + player.size.y - vy <= groundY + 5 &&
        player.position.x < 400 && player.position.x + player.size.x > 200) {
        player.position.y = groundY - player.size.y;
        player.onGround = true;
        vy = 0;
    } else {
        player.onGround = false;
    }

    if (action == Action::LEFT) printf("LEFT\n");
} */
//上面是原来的代码





// #include "M04_PlayerState.h"
// #include "M03_Physics.h"
// #include <cstdio>  
// #include "raylib.h"

// void InitPlayer(Player& player) {
//     player.type = EntityType::PLAYER;
//     player.size = {30, 30};
//     player.position = {100, 500};
//     player.onGround = false;
//     player.canJump = true;
// }

// void UpdatePlayer(Player& player, Action action, float dt) {
//     // 简单的重力
//     float vy = 0;
//     if (!player.onGround) {
//         vy = GRAVITY * dt;
//     }

//     // 水平移动
//     float vx = 0;
//     if (action == Action::LEFT) vx = -200 * dt;
//     if (action == Action::RIGHT) vx = 200 * dt;

//     // 跳跃
//     if (action == Action::JUMP && player.onGround) {
//         vy = -400;  // 瞬时速度
//         player.onGround = false;
//     }

//     // 更新位置
//     player.position.x += vx;
//     player.position.y += vy;

//     // 简单的平台碰撞检测（假设有一个静态平台在 y=550 处，宽 200，高 20）
//     float groundY = 550;
//     if (player.position.y + player.size.y >= groundY && 
//         player.position.y + player.size.y - vy <= groundY + 5 &&
//         player.position.x < 400 && player.position.x + player.size.x > 200) {
//         player.position.y = groundY - player.size.y;
//         player.onGround = true;
//         vy = 0;
//     } else {
//         player.onGround = false;
//     }

//     if (action == Action::LEFT) printf("LEFT\n");
// }
#include "../include/M04_PlayerState.h"
#include "../include/M03_Physics.h"
#include "raylib.h"

// 常量定义（全大写下划线，符合命名规范）
// 注意：GRAVITY已在M03_Physics.h中定义，避免重复定义
#define PLAYER_SPEED 200.0f     // 玩家水平移动速度
#define JUMP_FORCE -400.0f      // 跳跃初速度
#define JUMP_COOLDOWN 0.2f      // 跳跃冷却时间（秒）
#define SHADOW_COOLDOWN 0.5f    // 影子生成冷却时间（秒）

void InitPlayer(Player& player) {
    // 初始化玩家基础属性
    player.type = EntityType::PLAYER;
    player.size = {30.0f, 30.0f};
    player.position = {100.0f, 500.0f};
    player.onGround = false;
    player.canJump = true;
    
    // 初始化冷却相关
    player.jump_cooldown = JUMP_COOLDOWN;
    player.jump_cooldown_timer = 0.0f;
    player.shadow_cooldown = SHADOW_COOLDOWN;
    player.shadow_cooldown_timer = 0.0f;
}

void UpdatePlayer(Player& player, Action action, float dt) {
    // 1. 更新冷却计时器（跳跃+影子）
    // 跳跃冷却：非冷却状态则重置，否则递减
    if (player.jump_cooldown_timer > 0.0f) {
        player.jump_cooldown_timer -= dt;
        player.canJump = false;
    } else {
        player.jump_cooldown_timer = 0.0f;
        player.canJump = true;
    }

    // 影子冷却：非冷却状态则重置，否则递减
    if (player.shadow_cooldown_timer > 0.0f) {
        player.shadow_cooldown_timer -= dt;
    } else {
        player.shadow_cooldown_timer = 0.0f;
    }

    // 2. 初始化速度（基于输入）
    Vector2 velocity = {0.0f, 0.0f};

    // 水平移动（LEFT/RIGHT动作）
    if (action == Action::LEFT) {
        velocity.x = -PLAYER_SPEED * dt;
    }
    if (action == Action::RIGHT) {
        velocity.x = PLAYER_SPEED * dt;
    }

    // 重力（直接在速度里预计算）
    if (!player.onGround) {
        velocity.y += GRAVITY * dt;
    }

    // 跳跃（满足：可跳跃+在地面+JUMP动作）
    if (action == Action::JUMP && player.canJump && player.onGround) {
        velocity.y = JUMP_FORCE;          // 跳跃初速度
        player.onGround = false;          // 离开地面
        player.jump_cooldown_timer = player.jump_cooldown; // 启动跳跃冷却
    }

    // 3. 调用M03物理模块更新位置（模块依赖：M04调用M03）
    // MoveEntity：处理移动+碰撞，直接修改实体的position
    MoveEntity(player, velocity);

    // 4. 更新onGround状态（基于M03的地面碰撞检测）
    // CheckCollisionWithType：检测玩家是否与地面/平台碰撞
    player.onGround = CheckCollisionWithType(player, EntityType::PLATFORM);
}

bool CanSpawnShadow(Player& player) {
    // 影子冷却结束且玩家在有效状态（可扩展：影子能量、生命值等）
    return player.shadow_cooldown_timer <= 0.0f;
}