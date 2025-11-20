cmake_minimum_required(VERSION 3.16)

project(BeautifulDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 Qt6 库
find_package(Qt6 REQUIRED COMPONENTS Quick)

# 标准 Qt 设置
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 添加可执行文件
qt_add_executable(appBeautifulDemo
    main.cpp
)

# 使用 Qt6 的新模块系统添加 QML 文件
qt_add_qml_module(appBeautifulDemo
    URI Main
    VERSION 1.0
    QML_FILES Main.qml
)

# 链接库
target_link_libraries(appBeautifulDemo
    PRIVATE Qt6::Quick
)

# 针对 Windows：设置子系统为 Windows，避免弹出黑色命令行窗口 (DOS)
if(WIN32)
    set_target_properties(appBeautifulDemo PROPERTIES WIN32_EXECUTABLE ON)
endif()
