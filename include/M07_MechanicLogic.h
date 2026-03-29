/* #ifndef MECHANIC_LOGIC_H
#define MECHANIC_LOGIC_H

#include "Common.h"

// 更新所有机关的逻辑（压力板检测、门状态等）
void UpdateMechanics(float dt);

#endif */
#ifndef MECHANIC_LOGIC_H
#define MECHANIC_LOGIC_H

#include "Common.h"

/**
 * @brief 更新所有机关的逻辑（压力板检测、门状态同步）
 * @param dt 帧时间（秒），保证帧率无关
 * @note 核心逻辑：
 * 1. 检测所有压力板是否被玩家/影子碰撞，更新触发状态；
 * 2. 根据压力板状态，更新关联门的开关状态；
 */
void UpdateMechanics(float dt);

/**
 * @brief 检测单个压力板是否被玩家/影子触发（辅助函数）
 * @param plate 压力板实体引用
 * @return true=触发，false=未触发
 */
bool CheckPressurePlateTrigger(const PressurePlate& plate);

/**
 * @brief 更新所有门的状态（根据关联压力板）（辅助函数）
 * @param any_plate_triggered 是否有任意压力板被触发
 */
void UpdateDoorsState(bool any_plate_triggered);

#endif
