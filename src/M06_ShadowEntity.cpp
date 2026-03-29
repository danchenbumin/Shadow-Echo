/* #include "M06_ShadowEntity.h"
#include "M05_ShadowRecorder.h"
#include "raylib.h"
#include <vector>
#include <algorithm>
#include <cstdio>   // 新增

static std::vector<Shadow> shadows;

void SpawnShadow(Vector2 pos) {
    printf("Spawn shadow at (%f, %f)\n", pos.x, pos.y); // 调试输出
    Shadow s;
    s.type = EntityType::SHADOW;
    s.position = pos;
    s.size = {30, 30};
    s.lifetime = 3.0f;
    s.active = true;
    shadows.push_back(s);
}

void UpdateShadows(float dt) {
    for (auto& s : shadows) {
        s.lifetime -= dt;
        if (s.lifetime <= 0) {
            s.active = false;
            continue;
        }
        s.position = GetPastPosition(3.0f - s.lifetime);
    }
    shadows.erase(std::remove_if(shadows.begin(), shadows.end(),
        [](const Shadow& s){ return !s.active; }), shadows.end());
}

void DrawShadows() {
    for (auto& s : shadows) {
        if (s.active) {
            DrawRectangleV(s.position, s.size, GREEN); // 纯绿色，不透明
        }
    }
} */
//上面是源代码
#include "../include/M06_ShadowEntity.h"
#include "../include/M05_ShadowRecorder.h"
#include "../include/Common.h"
#include "raylib.h"
#include <vector>
#include <algorithm>
#include <memory>

// 全局实体列表声明（和main.cpp里的一致）
extern std::vector<std::unique_ptr<Entity>> g_entities;

void SpawnShadow(Vector2 pos) {
    // 创建影子实体
    std::unique_ptr<Shadow> shadow = std::make_unique<Shadow>();
    shadow->type = EntityType::SHADOW;
    shadow->position = pos;
    shadow->size = {30.0f, 30.0f};
    shadow->active = true;

    // 初始化影子属性
    shadow->lifetime = 3.0f;
    shadow->elapsed_time = 0.0f;

    // 加入全局实体列表
    g_entities.push_back(std::move(shadow));
}

void UpdateShadows(float dt) {
    // 遍历全局实体列表，找到所有影子
    std::vector<Shadow*> shadow_list;
    for (auto& e : g_entities) {
        if (e->type == EntityType::SHADOW && e->active) {
            shadow_list.push_back(static_cast<Shadow*>(e.get()));
        }
    }

    for (Shadow* s : shadow_list) {
        // 1. 更新生命周期
        s->lifetime -= dt;
        s->elapsed_time += dt;

        // 2. 清理过期影子
        if (s->lifetime <= 0.0f) {
            s->active = false;
            continue;
        }

        // 3. 从记录器获取对应时间点的玩家位置
        float time_ratio = s->elapsed_time / 3.0f;
        int frame_index = static_cast<int>(time_ratio * GetRecorderMaxFrames());
        frame_index = std::clamp(frame_index, 0, GetRecorderMaxFrames() - 1);

        // 更新影子位置为玩家历史位置
        Vector2 past_pos = GetPastPositionByFrame(frame_index);
        if (past_pos.x != -1.0f && past_pos.y != -1.0f) {
            s->position = past_pos;
        }
    }

    // 从全局实体列表中移除过期影子（active=false）
    g_entities.erase(
        std::remove_if(g_entities.begin(), g_entities.end(),
            [](const std::unique_ptr<Entity>& e) {
                return e->type == EntityType::SHADOW && !e->active;
            }
        ),
        g_entities.end()
    );
}