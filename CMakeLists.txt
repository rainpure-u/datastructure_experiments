cmake_minimum_required(VERSION 3.16)
project(Data_structure_experiments VERSION 1.0.0 LANGUAGES C CXX)

# C 标准统一
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 默认构建类型，防漏配
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

# 统一的警告
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# Windows 中文控制台默认代码页为 GBK(936)，让 MinGW 把字符串字面量按 GBK 输出，避免中文乱码
if(MINGW)
    add_compile_options(-fexec-charset=GBK)
    # 静态链接 GCC C++ 运行时（libgcc / libstdc++），避免分发 DLL；
    # 不做全量 -static，否则会引入 MinGW crtexewin.o 导致 WinMain 链接错误
    add_link_options(-static-libgcc -static-libstdc++)
endif()

# 逐个挂载实验子目录（路径带引号，防空格）

# 实验一：链表版学生信息管理系统
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Exp1/Linked_list_version")
    add_subdirectory("Exp1/Linked_list_version")
else()
    message(WARNING "Skipping missing subdirectory: Exp1/Linked_list_version")
endif()

# 实验二：计算器（栈的应用）
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Exp2/Calculator")
    add_subdirectory("Exp2/Calculator")
else()
    message(WARNING "Skipping missing subdirectory: Exp2/Calculator")
endif()

# 实验四：二叉树
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Exp4")
    add_subdirectory("Exp4")
else()
    message(WARNING "Skipping missing subdirectory: Exp4")
endif()

# 实验七：图（最小生成树算法）
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Exp7")
    add_subdirectory("Exp7")
else()
    message(WARNING "Skipping missing subdirectory: Exp7")
endif()


# 实验八：图（拓扑排序算法）
