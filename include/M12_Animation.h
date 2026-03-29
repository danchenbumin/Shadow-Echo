/* #ifndef ANIMATION_H
#define ANIMATION_H

#include "Common.h"

void UpdateAnimations(float dt);         // 更新动画状态
void DrawAnimated(const Entity& e);      // 绘制带动画的实体（优先于基础绘制）

#endif */


#ifndef ANIMATION_H
#define ANIMATION_H

#include "Common.h"

// ========== 新增：精灵动画结构体（基础版本用简单视觉效果） ==========
struct SpriteAnimation {
    bool is_active;         // 动画是否激活
    float frame_timer;      // 帧计时器
    float frame_interval;   // 帧间隔（秒）
    int current_frame;      // 当前帧索引
    int total_frames;       // 总帧数
    // 基础版本：用颜色/大小变化代替图片帧
    Color base_color;       // 基础颜色
    Color anim_color;       // 动画颜色
    float base_scale;       // 基础缩放
    float anim_scale;       // 动画缩放
};

/**
 * @brief 更新所有实体的动画状态
 * @param dt 帧时间（秒），保证帧率无关
 * @note 基础版本：给玩家、敌人、影子做简单的颜色/大小变化动画
 */
void UpdateAnimations(float dt);

/**
 * @brief 绘制带动画的实体（优先于基础绘制）
 * @param e 待绘制的实体引用
 * @param camera_offset 摄像机偏移（从M13获取）
 * @return true=用了动画绘制，false=未用动画（需调用M11基础绘制）
 */
bool DrawAnimated(const Entity& e, Vector2 camera_offset);

#endif