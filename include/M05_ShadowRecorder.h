/* #ifndef SHADOW_RECORDER_H
#define SHADOW_RECORDER_H

#include "Common.h"
#include "M04_PlayerState.h"

void InitRecorder(int maxFrames);                   // 初始化记录器，maxFrames对应3秒（60fps = 180帧）
void RecordFrame(const Player& player);             // 每帧调用，记录当前玩家状态
Vector2 GetPastPosition(float secondsAgo);          // 获取过去secondsAgo时的玩家位置（用于影子）
bool GetPastOnGround(float secondsAgo);             // 获取过去是否在地面（可选）

#endif */
#ifndef SHADOW_RECORDER_H
#define SHADOW_RECORDER_H

#include "Common.h"
#include "M04_PlayerState.h"

// 玩家单帧状态结构体
struct PlayerFrame {
    Vector2 position;
    bool onGround;
};

/**
 * @brief 初始化影子记录器
 * @param max 最大记录帧数
 */
void InitRecorder(int max);

/**
 * @brief 记录玩家当前帧的状态
 * @param player 玩家实体引用
 */
void RecordFrame(const Player& player);

/**
 * @brief 获取过去指定时间的玩家位置
 * @param secondsAgo 过去的秒数
 * @return 对应时间的玩家位置
 */
Vector2 GetPastPosition(float secondsAgo);

/**
 * @brief 按帧索引获取历史位置（M06需要）
 * @param frame_index 帧索引（从0开始，0是最旧的帧）
 * @return 对应帧的玩家位置
 */
Vector2 GetPastPositionByFrame(int frame_index);

/**
 * @brief 获取记录器的最大帧数（M06需要）
 * @return 最大记录帧数
 */
int GetRecorderMaxFrames();

#endif