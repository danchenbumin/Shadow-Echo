/* #ifndef MECHANIC_RENDER_H
#define MECHANIC_RENDER_H

void DrawMechanics();       // 绘制所有机关

#endif */
#ifndef MECHANIC_RENDER_H
#define MECHANIC_RENDER_H

#include "Common.h"

/**
 * @brief 绘制所有机关（压力板、门）
 * @param camera_offset 摄像机偏移（从M13获取，用于跟随玩家视角）
 * @note 核心逻辑：
 * 1. 遍历全局g_entities，筛选压力板/门实体；
 * 2. 根据机关状态（触发/未触发、开/关）用不同颜色绘制；
 * 3. 所有绘制坐标加上camera_offset，适配摄像机跟随。
 */
void DrawMechanics(Vector2 camera_offset);

#endif