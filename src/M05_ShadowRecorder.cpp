/* #include "M05_ShadowRecorder.h"
#include <deque>

static std::deque<Vector2> positionHistory;
static int maxFrames = 180;

void InitRecorder(int max) {
    maxFrames = max;
    positionHistory.clear();
}

void RecordFrame(const Player& player) {
    positionHistory.push_back(player.position);
    if (positionHistory.size() > maxFrames) {
        positionHistory.pop_front();
    }
}

Vector2 GetPastPosition(float secondsAgo) {
    if (positionHistory.empty()) return {0,0};
    int index = (int)(secondsAgo * 60);
    if (index >= (int)positionHistory.size()) index = positionHistory.size() - 1;
    return positionHistory[positionHistory.size() - 1 - index];
}

bool GetPastOnGround(float secondsAgo) { return false; } */
#include "../include/M05_ShadowRecorder.h"
#include <deque>
#include <algorithm>

// 存储玩家历史状态的队列
static std::deque<PlayerFrame> frame_history;
// 记录器最大存储帧数（默认180帧=3秒@60fps）
static int max_frames = 180;

void InitRecorder(int max) {
    max_frames = max;
    frame_history.clear();
}

void RecordFrame(const Player& player) {
    PlayerFrame current_frame;
    current_frame.position = player.position;
    current_frame.onGround = player.onGround;

    frame_history.push_back(current_frame);

    if (frame_history.size() > static_cast<size_t>(max_frames)) {
        frame_history.pop_front();
    }
}

Vector2 GetPastPosition(float secondsAgo) {
    if (frame_history.empty()) {
        return {0.0f, 0.0f};
    }

    int frame_offset = static_cast<int>(secondsAgo * 60.0f);
    frame_offset = std::clamp(frame_offset, 0, max_frames - 1);

    int target_index = static_cast<int>(frame_history.size()) - 1 - frame_offset;
    if (target_index < 0) {
        target_index = 0;
    }

    return frame_history[target_index].position;
}

// 新增：按帧索引获取历史位置（M06专用）
Vector2 GetPastPositionByFrame(int frame_index) {
    if (frame_history.empty() || frame_index < 0 || frame_index >= static_cast<int>(frame_history.size())) {
        return {-1.0f, -1.0f}; // 无效帧返回-1，和M06的判断匹配
    }
    return frame_history[frame_index].position;
}

// 新增：获取最大帧数（M06专用）
int GetRecorderMaxFrames() {
    return max_frames;
}