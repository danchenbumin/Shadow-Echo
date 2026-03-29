/* #ifndef RENDER_BASIC_H
#define RENDER_BASIC_H

#include "Common.h"

void DrawEntity(const Entity& e);        // 根据类型绘制基本形状（玩家红色、影子半透明蓝等）

#endif */
#ifndef RENDER_BASIC_H
#define RENDER_BASIC_H

#include "Common.h"

/**
 * @brief 根据实体类型绘制基本形状（兜底渲染）
 * @param e 待绘制的实体引用
 * @param camera_offset 摄像机偏移（从M13获取，用于跟随玩家视角）
 * @note 核心逻辑：
 * 1. 所有实体类型都有对应的颜色；
 * 2. 绘制坐标加上camera_offset，适配摄像机跟随；
 * 3. 作为兜底渲染：机关（压力板/门）优先用M08绘制，其他实体用此函数。
 */
void DrawEntity(const Entity& e, Vector2 camera_offset);

#endif