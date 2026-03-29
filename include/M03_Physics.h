/* #ifndef PHYSICS_H
#define PHYSICS_H

#include "Common.h"

// 重力常数（外部可配置）
extern float GRAVITY;

// 更新所有实体的物理（重力、移动），并处理与静态实体的碰撞
void UpdatePhysics(float dt);

// 检查两个AABB是否相交
bool CheckCollision(Vector2 pos1, Vector2 size1, Vector2 pos2, Vector2 size2);

// 移动实体并处理碰撞（由角色状态机调用）
void MoveEntity(Entity& e, Vector2 delta, const std::vector<Entity*>& statics);

#endif */
//上面是原代码

#ifndef PHYSICS_H
#define PHYSICS_H

#include "Common.h"

// 重力常量
#define GRAVITY 1600.0f

/**
 * @brief 基础AABB矩形碰撞检测
 * @param pos1 第一个实体的位置
 * @param size1 第一个实体的尺寸
 * @param pos2 第二个实体的位置
 * @param size2 第二个实体的尺寸
 * @return true=碰撞，false=不碰撞
 */
bool CheckCollision(Vector2 pos1, Vector2 size1, Vector2 pos2, Vector2 size2);

/**
 * @brief 检测实体与指定类型的所有实体是否碰撞
 * @param entity 待检测的实体
 * @param target_type 目标实体类型
 * @return true=有碰撞，false=无碰撞
 */
bool CheckCollisionWithType(const Entity& entity, EntityType target_type);

/**
 * @brief 移动实体并处理碰撞
 * @param entity 待移动的实体
 * @param delta 移动的位移（x/y方向）
 * @note 直接修改实体的position，处理碰撞后停止移动
 */
void MoveEntity(Entity& entity, Vector2 delta);

#endif