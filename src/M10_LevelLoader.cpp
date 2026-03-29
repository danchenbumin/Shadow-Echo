/* #include "M10_LevelLoader.h"
#include "M04_PlayerState.h"  
#include "Common.h"
#include <vector>
#include <memory>

bool LoadLevel(const char* filename) {
    // 基础版本手动创建几个实体
    g_entities.clear();

    // 创建玩家
    auto player = std::make_unique<Player>();
    InitPlayer(*player);
    player->position = {250, 520};   // 确保在平台上方
    g_entities.push_back(std::move(player));

    // 创建一个平台
    auto platform = std::make_unique<Entity>();
    platform->type = EntityType::PLATFORM;
    platform->position = {200, 550};
    platform->size = {200, 20};
    platform->active = true;
    g_entities.push_back(std::move(platform));

    return true;
} */
#include "M10_LevelLoader.h"
#include "M04_PlayerState.h"
#include "M07_MechanicLogic.h"  // 引入压力板/门结构体
#include "M09_EnemyAI.h"         // 引入敌人结构体
#include "Common.h"
#include <vector>
#include <memory>

// 关卡常量（全大写下划线，符合命名规范）
#define LEVEL1_PLAYER_START {250.0f, 520.0f}  // 玩家初始位置
#define LEVEL1_GROUND_Y 550.0f                  // 地面Y坐标
#define LEVEL1_GROUND_WIDTH 800.0f              // 地面宽度
#define LEVEL1_MIDDLE_PLATFORM_X 400.0f         // 中间平台X坐标
#define LEVEL1_MIDDLE_PLATFORM_Y 400.0f         // 中间平台Y坐标
#define LEVEL1_PLATE_X 300.0f                    // 压力板X坐标
#define LEVEL1_DOOR_X 550.0f                     // 门X坐标
#define LEVEL1_ENEMY_START_X 600.0f              // 敌人初始X坐标
#define LEVEL1_ENEMY_PATROL_START 500.0f         // 敌人巡逻起点X
#define LEVEL1_ENEMY_PATROL_END 700.0f           // 敌人巡逻终点X

bool LoadLevel(const char* filename) {
    // 1. 清除旧实体
    g_entities.clear();

    // ========== 2. 创建玩家 ==========
    auto player = std::make_unique<Player>();
    InitPlayer(*player);
    player->position = LEVEL1_PLAYER_START;  // 确保在平台上方
    g_entities.push_back(std::move(player));

    // ========== 3. 创建平台 ==========
    // 地面平台
    auto ground = std::make_unique<Entity>();
    ground->type = EntityType::PLATFORM;
    ground->position = {0.0f, LEVEL1_GROUND_Y};
    ground->size = {LEVEL1_GROUND_WIDTH, 20.0f};
    ground->active = true;
    g_entities.push_back(std::move(ground));

    // 中间平台
    auto middle_platform = std::make_unique<Entity>();
    middle_platform->type = EntityType::PLATFORM;
    middle_platform->position = {LEVEL1_MIDDLE_PLATFORM_X, LEVEL1_MIDDLE_PLATFORM_Y};
    middle_platform->size = {150.0f, 20.0f};
    middle_platform->active = true;
    g_entities.push_back(std::move(middle_platform));

    // ========== 4. 创建压力板 ==========
    auto plate = std::make_unique<PressurePlate>();
    plate->type = EntityType::PRESSURE_PLATE;
    plate->position = {LEVEL1_PLATE_X, LEVEL1_GROUND_Y - 10.0f}; // 地面上方
    plate->size = {50.0f, 10.0f};
    plate->active = true;
    plate->is_triggered = false;
    plate->trigger_cooldown = 0.1f;  // 0.1秒冷却
    plate->cooldown_timer = 0.0f;
    g_entities.push_back(std::move(plate));

    // ========== 5. 创建门 ==========
    auto door = std::make_unique<Door>();
    door->type = EntityType::DOOR;
    door->position = {LEVEL1_DOOR_X, LEVEL1_GROUND_Y - 60.0f}; // 地面上方
    door->size = {30.0f, 60.0f};
    door->active = true;  // 默认关闭（阻挡玩家）
    door->is_open = false;
    door->linked_plate_triggered = false;
    g_entities.push_back(std::move(door));

    // ========== 6. 创建敌人 ==========
    auto enemy = std::make_unique<Enemy>();
    enemy->type = EntityType::ENEMY;
    enemy->position = {LEVEL1_ENEMY_START_X, LEVEL1_GROUND_Y - 30.0f}; // 地面上方
    enemy->size = {30.0f, 30.0f};
    enemy->active = true;

    // 初始化敌人AI属性
    enemy->ai_state = EnemyAIState::PATROL;
    enemy->patrol_start = {LEVEL1_ENEMY_PATROL_START, LEVEL1_GROUND_Y - 30.0f};
    enemy->patrol_end = {LEVEL1_ENEMY_PATROL_END, LEVEL1_GROUND_Y - 30.0f};
    enemy->current_patrol_target = enemy->patrol_start;
    enemy->patrol_speed = 100.0f;
    enemy->chase_speed = 150.0f;
    enemy->chase_range = 200.0f;
    enemy->distract_range = 150.0f;
    enemy->distract_cooldown = 2.0f;
    enemy->cooldown_timer = 0.0f;

    g_entities.push_back(std::move(enemy));

    // 7. 加载成功
    return true;
}