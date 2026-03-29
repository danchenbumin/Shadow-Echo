/* #ifndef UI_H
#define UI_H

void InitUI();          // 中文字体
void DrawUI();          // 绘制HUD、菜单等
void HandleMenuInput(); // 处理菜单输入（开始、暂停等）

#endif */

#ifndef UI_H
#define UI_H

/**
 * @brief 初始化UI（加载中文字体）
 * @note 尝试加载NotoSansSC中文字体，失败则使用默认字体
 */
void InitUI();

/**
 * @brief 绘制UI（HUD、菜单等）
 * @param is_paused 当前游戏是否暂停（用于切换UI显示）
 * @note 核心逻辑：
 * 1. 非暂停时：绘制底部标题、左上角操作提示；
 * 2. 暂停时：绘制暂停菜单（继续/退出提示）。
 */
void DrawUI(bool is_paused);

/**
 * @brief 处理菜单输入（暂停菜单导航、确认等）
 * @param is_paused 当前游戏是否暂停
 * @return true=需要退出游戏，false=继续游戏
 */
bool HandleMenuInput(bool is_paused);

#endif