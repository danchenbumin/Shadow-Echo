/* #include "M15_Audio.h"

void InitAudio() {
    // 基础版本无音频
}

void PlayMusic(const char* path) {}

void PlaySound(const char* name) {}

void StopAllAudio() {} */

#include "M15_Audio.h"
#include "raylib.h"
#include <cstdio>
#include <unordered_map>
#include <string>

// 音频路径常量（全大写下划线，符合命名规范）
#define AUDIO_BASE_PATHS_COUNT 3
static const char* AUDIO_BASE_PATHS[AUDIO_BASE_PATHS_COUNT] = {
    "../assets/audio/",
    "./assets/audio/",
    "assets/audio/"
};

// 静态变量：音频资源管理（全初始化，避免未定义警告）
static Music bg_music = {0};
static bool bg_music_loaded = false;
static std::unordered_map<std::string, Sound> sound_cache;

void InitAudio() {
    // 初始化Raylib音频设备
    if (!IsAudioDeviceReady()) {
        InitAudioDevice();
        if (IsAudioDeviceReady()) {
            printf("[音频] 设备初始化成功！\n");
        } else {
            printf("[音频] 警告：音频设备初始化失败，游戏将无声音\n");
        }
    }
}

// 辅助函数：尝试多个路径加载文件
static const char* FindAudioFile(const char* filename) {
    static char full_path[512] = {0};
    for (int i = 0; i < AUDIO_BASE_PATHS_COUNT; i++) {
        snprintf(full_path, sizeof(full_path), "%s%s", AUDIO_BASE_PATHS[i], filename);
        if (FileExists(full_path)) {
            return full_path;
        }
    }
    return nullptr; // 所有路径都找不到
}

void PlayMusic(const char* path) {
    if (!IsAudioDeviceReady()) return;

    // 先停止并卸载之前的音乐
    if (bg_music_loaded) {
        StopMusicStream(bg_music);
        UnloadMusicStream(bg_music);
        bg_music_loaded = false;
    }

    // 尝试加载新音乐
    const char* full_path = FindAudioFile(path);
    if (full_path) {
        bg_music = LoadMusicStream(full_path);
        // 全Raylib版本通用的加载成功判断
        if (bg_music.frameCount > 0) {
            PlayMusicStream(bg_music);
            SetMusicVolume(bg_music, 0.5f); // 默认音量50%
            bg_music_loaded = true;
            printf("[音频] 背景音乐加载成功！路径：%s\n", full_path);
        } else {
            printf("[音频] 警告：背景音乐加载失败！路径：%s\n", full_path);
        }
    } else {
        printf("[音频] 警告：找不到背景音乐文件！文件名：%s\n", path);
    }
}

void PlaySound(const char* name) {
    if (!IsAudioDeviceReady()) return;

    // 先检查缓存（用std::string作为key，彻底解决指针key的问题）
    std::string sound_name = name;
    if (sound_cache.find(sound_name) != sound_cache.end()) {
        PlaySound(sound_cache[sound_name]); // 全版本通用的音效播放
        return;
    }

    // 尝试加载新音效
    const char* full_path = FindAudioFile(name);
    if (full_path) {
        Sound sound = LoadSound(full_path);
        if (sound.frameCount > 0) {
            sound_cache[sound_name] = sound;
            PlaySound(sound);
            printf("[音频] 音效加载成功！路径：%s\n", full_path);
        } else {
            printf("[音频] 警告：音效加载失败！路径：%s\n", full_path);
        }
    } else {
        printf("[音频] 警告：找不到音效文件！文件名：%s\n", name);
    }
}

// 必须每帧调用：更新音乐流，否则音乐不会播放
void UpdateAudio() {
    if (bg_music_loaded && IsAudioDeviceReady()) {
        UpdateMusicStream(bg_music);
    }
}

void StopAllAudio() {
    if (!IsAudioDeviceReady()) return;

    // 停止并卸载背景音乐
    if (bg_music_loaded) {
        StopMusicStream(bg_music);
        UnloadMusicStream(bg_music);
        bg_music_loaded = false;
    }

    // 停止并卸载所有音效（全Raylib版本通用，无兼容性问题）
    for (auto& pair : sound_cache) {
        StopSound(pair.second);  // 先停止正在播放的音效
        UnloadSound(pair.second); // 再卸载音效资源
    }
    sound_cache.clear();

    // 关闭音频设备
    CloseAudioDevice();
    printf("[音频] 所有资源已释放，音频设备已关闭\n");
}
