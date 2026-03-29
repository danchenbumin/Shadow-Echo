/* #include "M14_UI.h"
#include "raylib.h"
#include <cstdio>

static Font chineseFont;
static const char* UI_TEXT = "Shadow Echo:影子回音2026 - 基础版本";

void InitUI() {
    int codepointCount = 0;
    int *codepoints = LoadCodepoints(UI_TEXT, &codepointCount);
    
    printf("提取到 %d 个唯一字符\n", codepointCount);

    // 加载更大的字体尺寸（64 代替 32）
    chineseFont = LoadFontEx("../fonts/NotoSansSC.otf", 64, codepoints, codepointCount);
    
    if (chineseFont.texture.id == 0) {
        printf("警告：字体加载失败，使用默认字体\n");
        chineseFont = GetFontDefault();
    } else {
        printf("字体加载成功！包含 %d 个字符\n", chineseFont.glyphCount);
    }
    
    UnloadCodepoints(codepoints);
}

void DrawUI() {
    // 字体大小：40（原来的两倍）
    float fontSize = 40.0f;
    float spacing = 2.0f;
    
    // 测量文字宽度
    Vector2 textSize = MeasureTextEx(chineseFont, UI_TEXT, fontSize, spacing);
    
    // 获取屏幕尺寸
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    // 计算底部居中位置
    Vector2 textPos = {
        (screenWidth - textSize.x) / 2,      // 水平居中
        screenHeight - textSize.y - 20       // 底部，留 20 像素边距
    };
    
    // 绘制文字
    DrawTextEx(chineseFont, UI_TEXT, textPos, fontSize, spacing, WHITE);
}

void HandleMenuInput() {} */


// #include "M14_UI.h"
// #include "raylib.h"
// #include <cstdio>

// static Font chineseFont;
// static const char* UI_TEXT = "Shadow Echo:影子回音201 - 基础版本";

// void InitUI() {
//     int codepointCount = 0;
//     int *codepoints = LoadCodepoints(UI_TEXT, &codepointCount);
    
//     printf("提取到 %d 个唯一字符\n", codepointCount);

//     // 从 build 目录出发的相对路径
//     chineseFont = LoadFontEx("../fonts/NotoSansSC.otf", 32, codepoints, codepointCount);
    
//     if (chineseFont.texture.id == 0) {
//         printf("警告：字体加载失败，使用默认字体\n");
//         chineseFont = GetFontDefault();
//     } else {
//         printf("字体加载成功！包含 %d 个字符\n", chineseFont.glyphCount);
//     }
    
//     UnloadCodepoints(codepoints);
// }

// void DrawUI() {
//     DrawTextEx(chineseFont, UI_TEXT, (Vector2){10, 10}, 20, 1, WHITE);
// }

// void HandleMenuInput() {}


#include "M14_UI.h"
#include "raylib.h"
#include <cstdio>

// UI常量（全大写下划线，符合命名规范）
#define UI_FONT_SIZE_TITLE 40.0f    // 标题字体大小
#define UI_FONT_SIZE_HUD 20.0f      // HUD字体大小
#define UI_FONT_SIZE_MENU 30.0f     // 菜单字体大小
#define UI_SPACING 2.0f              // 文字间距
#define UI_MARGIN 20.0f              // UI边距
#define UI_BG_COLOR Color{0, 0, 0, 150} // UI背景色（半透明黑）

// 静态变量
static Font chineseFont;
static const char* GAME_TITLE = "Shadow Echo: 影子回音 2026 - 基础版本";
static const char* HUD_HINT = "操作：←→移动 | 空格生成影子 | P暂停";
static const char* PAUSE_TITLE = "游戏暂停";
static const char* PAUSE_HINT = "按 P 继续游戏 | 按 ESC 退出";

void InitUI() {
    int codepointCount = 0;
    // 合并所有需要的UI文字，提取完整字符集
    const char* allText = TextFormat("%s%s%s%s", GAME_TITLE, HUD_HINT, PAUSE_TITLE, PAUSE_HINT);
    int *codepoints = LoadCodepoints(allText, &codepointCount);
    
    printf("提取到 %d 个唯一字符\n", codepointCount);

    // 加载中文字体（尝试不同路径，提高兼容性）
    const char* fontPaths[] = {
        "../fonts/NotoSansSC.otf",
        "./fonts/NotoSansSC.otf",
        "assets/fonts/NotoSansSC.otf"
    };
    bool fontLoaded = false;
    for (const char* path : fontPaths) {
        chineseFont = LoadFontEx(path, 64, codepoints, codepointCount);
        if (chineseFont.texture.id != 0) {
            fontLoaded = true;
            printf("字体加载成功！路径：%s，包含 %d 个字符\n", path, chineseFont.glyphCount);
            break;
        }
    }

    // 字体加载失败，使用默认字体
    if (!fontLoaded) {
        printf("警告：所有字体路径加载失败，使用默认字体\n");
        chineseFont = GetFontDefault();
    }
    
    UnloadCodepoints(codepoints);
}

void DrawUI(bool is_paused) {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // ========== 1. 非暂停时：绘制HUD ==========
    if (!is_paused) {
        // 绘制底部标题
        Vector2 titleSize = MeasureTextEx(chineseFont, GAME_TITLE, UI_FONT_SIZE_TITLE, UI_SPACING);
        Vector2 titlePos = {
            (screenWidth - titleSize.x) / 2,
            screenHeight - titleSize.y - UI_MARGIN
        };
        DrawTextEx(chineseFont, GAME_TITLE, titlePos, UI_FONT_SIZE_TITLE, UI_SPACING, WHITE);

        // 绘制左上角操作提示（带半透明背景）
        Vector2 hintSize = MeasureTextEx(chineseFont, HUD_HINT, UI_FONT_SIZE_HUD, UI_SPACING);
        Vector2 hintPos = {UI_MARGIN, UI_MARGIN};
        // 绘制背景框
        DrawRectangleV(
            {hintPos.x - 5, hintPos.y - 5},
            {hintSize.x + 10, hintSize.y + 10},
            UI_BG_COLOR
        );
        // 绘制提示文字
        DrawTextEx(chineseFont, HUD_HINT, hintPos, UI_FONT_SIZE_HUD, UI_SPACING, YELLOW);
    }

    // ========== 2. 暂停时：绘制暂停菜单 ==========
    else {
        // 绘制全屏半透明背景（遮罩游戏画面）
        DrawRectangle(0, 0, screenWidth, screenHeight, UI_BG_COLOR);

        // 绘制暂停标题
        Vector2 titleSize = MeasureTextEx(chineseFont, PAUSE_TITLE, UI_FONT_SIZE_MENU, UI_SPACING);
        Vector2 titlePos = {
            (screenWidth - titleSize.x) / 2,
            screenHeight / 2 - titleSize.y - UI_MARGIN
        };
        DrawTextEx(chineseFont, PAUSE_TITLE, titlePos, UI_FONT_SIZE_MENU, UI_SPACING, WHITE);

        // 绘制暂停提示
        Vector2 hintSize = MeasureTextEx(chineseFont, PAUSE_HINT, UI_FONT_SIZE_HUD, UI_SPACING);
        Vector2 hintPos = {
            (screenWidth - hintSize.x) / 2,
            screenHeight / 2 + UI_MARGIN
        };
        DrawTextEx(chineseFont, PAUSE_HINT, hintPos, UI_FONT_SIZE_HUD, UI_SPACING, GRAY);
    }
}

bool HandleMenuInput(bool is_paused) {
    // 暂停时处理退出输入
    if (is_paused && IsKeyPressed(KEY_ESCAPE)) {
        return true; // 返回true，通知main.cpp退出游戏
    }
    return false; // 继续游戏
}