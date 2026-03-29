/* #ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#include "Common.h"

bool LoadLevel(const char* filename);   // 加载关卡，清除旧实体并创建新实体

#endif */
#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#include "Common.h"

/**
 * @brief 加载关卡（基础版本：手动创建测试实体）
 * @param filename 关卡文件名（当前版本暂未使用，预留JSON加载接口）
 * @return true=加载成功，false=加载失败
 * @note 当前版本：
 * 1. 清除旧实体，手动创建完整测试关卡（玩家、平台、压力板、门、敌人）；
 * 2. 后续扩展：从JSON文件读取关卡布局，自动生成实体。
 */
bool LoadLevel(const char* filename);

#endif
