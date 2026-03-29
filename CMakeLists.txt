cmake_minimum_required(VERSION 3.10)
project(shadow_echo)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 完美适配你的文件夹结构：raylib和Game_rewrite在同一级目录
set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../raylib")

# 添加头文件路径
include_directories(${RAYLIB_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 告诉系统库文件的位置
link_directories(${RAYLIB_DIR}/lib)

# 编译src目录下的所有源文件
file(GLOB SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})

# 链接raylib库和系统依赖
target_link_libraries(${PROJECT_NAME} raylib dl pthread m X11 GL)

# 自动配置运行时库路径，不用每次都export
set_target_properties(${PROJECT_NAME} PROPERTIES
    BUILD_RPATH "${RAYLIB_DIR}/lib"
    INSTALL_RPATH "${RAYLIB_DIR}/lib"
)