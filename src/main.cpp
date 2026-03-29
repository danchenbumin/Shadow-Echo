/* #include "raylib.h"
#include "M01_Core.h"
#include "M02_Input.h"
#include "M03_Physics.h"
#include "M04_PlayerState.h"
#include "M05_ShadowRecorder.h"
#include "M06_ShadowEntity.h"
#include "M07_MechanicLogic.h"
#include "M08_MechanicRender.h"
#include "M09_EnemyAI.h"
#include "M10_LevelLoader.h"
#include "M11_RenderBasic.h"
#include "M12_Animation.h"
#include "M13_Camera.h"
#include "M14_UI.h"
#include "M15_Audio.h"

#include <vector>
#include <memory>

// 全局实体列表定义
std::vector<std::unique_ptr<Entity>> g_entities;

// 重力常数（可被模块修改）
// float GRAVITY = 800.0f;  // 像素/秒²

// 主函数
int main() {
    InitCore();                     // 初始化窗口等

    InitUI();                       // 中文字体

    // 初始化各模块（调用各自的Init函数，若存在）
    InitRecorder(180);              // 3秒 * 60帧
    // InitPlayer(*(Player*)nullptr);   // 这里需要实际获取玩家实体，稍后完善
    InitCamera({0,0});

    LoadLevel("assets/level1.json"); // 加载第一关

    // 游戏主循环（由RunGameLoop实现，这里直接写）
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();   // 获取帧时间

        // 输入
        Action action = GetAction();

        // 逻辑更新
        // 1. 更新玩家状态
        // 需要找到玩家实体
        Player* player = nullptr;
        for (auto& e : g_entities) {
            if (e->type == EntityType::PLAYER) {
                player = (Player*)e.get();
                break;
            }
        }
        if (player) {
            UpdatePlayer(*player, action, dt);
            RecordFrame(*player);
            if (action == Action::SHADOW) {
                SpawnShadow(player->position);
            }
        }

        if (action == Action::SHADOW) {
            SpawnShadow(player->position);
        }

        // 2. 记录影子状态
        if (player) RecordFrame(*player);

        // 3. 更新影子实体
        UpdateShadows(dt);

        // 4. 更新机关逻辑
        UpdateMechanics(dt);

        // 5. 更新敌人AI
        UpdateEnemies(dt);

        // 6. 物理更新（处理重力、移动后碰撞）
        UpdatePhysics(dt);

        // 7. 更新摄像机
        if (player) UpdateCamera(player->position);

        // 8. 更新动画
        UpdateAnimations(dt);

        // 绘制
        BeginDrawing();
        ClearBackground(BLACK);

        // 获取摄像机偏移，用于绘制时平移
        Vector2 offset = GetCameraOffset();
        // 简单实现：直接绘制所有实体（不做摄像机变换，留待以后）
        for (auto& e : g_entities) {
            // 优先使用动画绘制，否则用基础绘制
            DrawAnimated(*e);
        }

        DrawMechanics();   // 机关可能单独绘制（或已包含在实体中，根据设计）

        DrawShadows();   // 绘制影子

        DrawUI();

        EndDrawing();
    }

    ShutdownCore();
    return 0;
} */
#include "../include/Common.h"
#include "../include/M01_Core.h"
#include "../include/M02_Input.h"
#include "../include/M03_Physics.h"
#include "../include/M04_PlayerState.h"
#include "../include/M05_ShadowRecorder.h"
#include "../include/M06_ShadowEntity.h"
#include "../include/M07_MechanicLogic.h"
#include "../include/M08_MechanicRender.h"
#include "../include/M09_EnemyAI.h"
#include "../include/M10_LevelLoader.h"
#include "../include/M11_RenderBasic.h"
#include "../include/M12_Animation.h"
#include "../include/M13_Camera.h"
#include "../include/M14_UI.h"
#include "../include/M15_Audio.h"
#include "raylib.h"

int main() {
    // ========== 1. 初始化所有模块 ==========
    InitCore();                     // 初始化窗口
    InitUI();                       // 初始化中文字体
    InitAudio();                    // 初始化音频
    InitRecorder(180);              // 初始化影子记录器（3秒*60帧）
    LoadLevel("assets/level1.json"); // 加载关卡

    // 初始化摄像机（找到玩家后用玩家位置初始化）
    Player* player = nullptr;
    for (auto& e : g_entities) {
        if (e->type == EntityType::PLAYER) {
            player = static_cast<Player*>(e.get());
            break;
        }
    }
    if (player) {
        InitCamera(player->position);
    } else {
        InitCamera({0, 0});
    }

    // 播放背景音乐
    PlayMusic("bgm/main_theme.ogg");

    // ========== 2. 游戏状态标记 ==========
    bool is_paused = false;         // 暂停状态标记
    bool should_exit = false;        // 退出游戏标记

    // ========== 3. 主游戏循环 ==========
    while (!WindowShouldClose() && !should_exit) {
        float dt = GetFrameTime();   // 获取帧时间

        // ========== 3.1 每帧必须更新的内容（无论是否暂停） ==========
        UpdateAudio();                // 更新音频流（必须每帧调用）

        // ========== 3.2 输入处理 ==========
        Action action = GetAction();
        
        // 暂停/继续切换
        if (action == Action::PAUSE) {
            is_paused = !is_paused;
        }

        // 处理菜单输入（暂停时按ESC退出）
        should_exit = HandleMenuInput(is_paused);

        // ========== 3.3 游戏逻辑更新（仅非暂停时执行） ==========
        if (!is_paused) {
            // 重新找到玩家实体（每帧都找，防止实体列表变化）
            player = nullptr;
            for (auto& e : g_entities) {
                if (e->type == EntityType::PLAYER) {
                    player = static_cast<Player*>(e.get());
                    break;
                }
            }

            if (player) {
                // 更新玩家状态
                UpdatePlayer(*player, action, dt);
                // 记录影子帧
                RecordFrame(*player);
                // 生成影子（带冷却判断，只生成一次）
                if (action == Action::SHADOW && player->shadow_cooldown_timer <= 0.0f) {
                    SpawnShadow(player->position);
                    player->shadow_cooldown_timer = player->shadow_cooldown;
                    PlaySound("sfx/spawn_shadow.wav");
                }
            }

            // 更新其他模块
            UpdateShadows(dt);         // 更新影子实体
            UpdateMechanics(dt);       // 更新机关逻辑
            UpdateEnemies(dt);         // 更新敌人AI
            UpdateAnimations(dt);      // 更新动画

            // 更新摄像机
            if (player) {
                UpdateCamera(player->position);
            }
        }

        // ========== 3.4 绘制阶段（无论是否暂停都绘制） ==========
        BeginDrawing();
        ClearBackground(BLACK);

        // 获取摄像机偏移（用于所有绘制）
        Vector2 camera_offset = GetCameraOffset();

        // 绘制所有实体（优先动画，否则基础绘制）
        for (auto& e : g_entities) {
            // 机关（压力板/门）优先用M08绘制，跳过这里的通用绘制
            if (e->type == EntityType::PRESSURE_PLATE || e->type == EntityType::DOOR) {
                continue;
            }
            // 优先动画绘制，失败则基础绘制
            if (!DrawAnimated(*e, camera_offset)) {
                DrawEntity(*e, camera_offset);
            }
        }

        // 单独绘制机关（M08，带摄像机偏移）
        DrawMechanics(camera_offset);

        // 绘制UI（带暂停状态）
        DrawUI(is_paused);

        EndDrawing();
    }

    // ========== 4. 退出前释放所有资源 ==========
    StopAllAudio();                 // 释放音频资源
    ShutdownCore();                 // 关闭窗口
    return 0;
}