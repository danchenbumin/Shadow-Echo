/* #include "M12_Animation.h"
#include "M11_RenderBasic.h"

void UpdateAnimations(float dt) {
    // 基础版本无动画
}

void DrawAnimated(const Entity& e) {
    // 基础版本调用基础绘制
    DrawEntity(e);
} */

#include "M12_Animation.h"
#include "M11_RenderBasic.h"
#include "raylib.h"
#include <unordered_map>

// 全局动画状态管理（基础版本：用实体地址作为key，简化实现）
static std::unordered_map<const Entity*, SpriteAnimation> g_animations;

// 动画常量（全大写下划线，符合命名规范）
#define PLAYER_ANIM_INTERVAL 0.3f  // 玩家动画帧间隔
#define ENEMY_ANIM_INTERVAL 0.5f   // 敌人动画帧间隔
#define SHADOW_ANIM_INTERVAL 0.2f  // 影子动画帧间隔

// 初始化实体的动画状态（辅助函数）
static void InitEntityAnimation(const Entity& e) {
    if (g_animations.find(&e) != g_animations.end()) {
        return; // 已初始化，跳过
    }

    SpriteAnimation anim;
    anim.is_active = true;
    anim.frame_timer = 0.0f;
    anim.current_frame = 0;
    anim.total_frames = 2; // 基础版本：2帧动画（基础→动画→基础...）

    // 根据实体类型设置动画参数
    switch (e.type) {
        case EntityType::PLAYER:
            anim.frame_interval = PLAYER_ANIM_INTERVAL;
            anim.base_color = RED;
            anim.anim_color = ORANGE;
            anim.base_scale = 1.0f;
            anim.anim_scale = 1.05f;
            break;
        case EntityType::ENEMY:
            anim.frame_interval = ENEMY_ANIM_INTERVAL;
            anim.base_color = PURPLE;
            anim.anim_color = PINK;
            anim.base_scale = 1.0f;
            anim.anim_scale = 0.95f;
            break;
        case EntityType::SHADOW:
            anim.frame_interval = SHADOW_ANIM_INTERVAL;
            anim.base_color = Color{0, 255, 255, 128};
            anim.anim_color = Color{0, 200, 255, 180};
            anim.base_scale = 1.0f;
            anim.anim_scale = 1.02f;
            break;
        default:
            anim.is_active = false; // 其他实体无动画
            break;
    }

    g_animations[&e] = anim;
}

void UpdateAnimations(float dt) {
    // 遍历所有实体，更新动画状态
    for (const auto& entity : g_entities) {
        InitEntityAnimation(*entity); // 确保动画已初始化
        SpriteAnimation& anim = g_animations[entity.get()];

        if (!anim.is_active) {
            continue;
        }

        // 更新帧计时器
        anim.frame_timer += dt;
        if (anim.frame_timer >= anim.frame_interval) {
            anim.frame_timer = 0.0f;
            // 切换帧（0→1→0→1...）
            anim.current_frame = (anim.current_frame + 1) % anim.total_frames;
        }
    }
}

bool DrawAnimated(const Entity& e, Vector2 camera_offset) {
    InitEntityAnimation(e); // 确保动画已初始化
    const SpriteAnimation& anim = g_animations[&e];

    if (!anim.is_active) {
        return false; // 无动画，返回false
    }

    // 1. 计算绘制坐标（加上摄像机偏移）
    Vector2 draw_pos = {
        e.position.x + camera_offset.x,
        e.position.y + camera_offset.y
    };

    // 2. 根据当前帧选择颜色和缩放
    Color draw_color = (anim.current_frame == 0) ? anim.base_color : anim.anim_color;
    float draw_scale = (anim.current_frame == 0) ? anim.base_scale : anim.anim_scale;

    // 3. 计算缩放后的尺寸和位置（居中缩放）
    Vector2 scaled_size = {
        e.size.x * draw_scale,
        e.size.y * draw_scale
    };
    Vector2 scaled_pos = {
        draw_pos.x + (e.size.x - scaled_size.x) / 2.0f,
        draw_pos.y + (e.size.y - scaled_size.y) / 2.0f
    };

    // 4. 绘制带动画的实体
    DrawRectangleV(scaled_pos, scaled_size, draw_color);

    // 5. 可选：绘制边框（增强立体感）
    Color border_color = DARKGRAY;
    if (e.type == EntityType::PLAYER) border_color = MAROON;
    if (e.type == EntityType::ENEMY) border_color = DARKPURPLE;
    DrawRectangleLinesEx(
        Rectangle{scaled_pos.x, scaled_pos.y, scaled_size.x, scaled_size.y},
        2.0f,
        border_color
    );

    return true; // 用了动画，返回true
}
