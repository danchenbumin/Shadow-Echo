/* #ifndef AUDIO_H
#define AUDIO_H

void InitAudio();
void PlayMusic(const char* path);
void PlaySound(const char* name);
void StopAllAudio();

#endif */
#ifndef AUDIO_H
#define AUDIO_H

/**
 * @brief 初始化音频模块
 * @note 调用Raylib的InitAudioDevice，失败则打印警告
 */
void InitAudio();

/**
 * @brief 播放背景音乐（循环播放）
 * @param path 音乐文件路径（支持.ogg/.mp3/.wav）
 * @note 尝试多个路径加载，失败则打印警告
 */
void PlayMusic(const char* path);

/**
 * @brief 播放音效（单次播放）
 * @param name 音效文件名（不含路径，基础版本简化）
 * @note 尝试多个路径加载，失败则打印警告
 */
void PlaySound(const char* name);

/**
 * @brief 每帧更新音频流（必须在主循环每帧调用，否则音乐不播放）
 */
void UpdateAudio();

/**
 * @brief 停止所有音频（音乐+音效）并卸载资源
 * @note 游戏退出前调用，释放音频资源
 */
void StopAllAudio();

#endif