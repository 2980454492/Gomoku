cmake_minimum_required(VERSION 3.10) 

# 获取当前目录路径并作为项目名
get_filename_component(CURRENT_DIR_PATH "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
get_filename_component(CURRENT_DIR_NAME "${CURRENT_DIR_PATH}" NAME)
project(${CURRENT_DIR_NAME})

# 设置C++标准（强制生效）
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # 禁用编译器扩展

# Qt自动处理配置（MOC/UIC/RCC）
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt依赖
find_package(Qt5 COMPONENTS Core Widgets Gui Network REQUIRED)

# 添加头文件目录（匹配include文件夹）
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 匹配实际文件结构的路径配置
file(GLOB UI_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.ui")
file(GLOB RCC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.qrc")
file(GLOB HEADER_FILES 
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h" 
    "${CMAKE_CURRENT_BINARY_DIR}/*.h"
)
file(GLOB CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp") 

qt5_wrap_ui(UI_HEADERS ${UI_FILES})

# 源文件分组
source_group("Form Files" FILES ${UI_FILES})
source_group("Resource Files" FILES ${RCC_FILES})
source_group("Header Files" FILES ${HEADER_FILES})
source_group("Source Files" FILES ${CPP_FILES})

# 定义目标可执行文件
add_executable(${PROJECT_NAME}
    ${HEADER_FILES} 
    ${CPP_FILES} 
    ${UI_FILES} 
    ${RCC_FILES} 
    ${UI_HEADERS}
)

# 解决MSVC运行时库冲突（关键修正）
if(MSVC)
    # 强制使用动态运行时库（与Qt保持一致）
    set_property(TARGET ${PROJECT_NAME} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    
    # 明确排除冲突的运行时库（彻底消除LNK4098警告）
    target_link_options(${PROJECT_NAME} PRIVATE 
        $<$<CONFIG:Debug>:
            /NODEFAULTLIB:libcmtd.lib  # 排除Debug静态库
            /NODEFAULTLIB:msvcrt.lib   # 排除Release动态库（避免Debug模式下冲突）
        >
        $<$<CONFIG:Release>:
            /NODEFAULTLIB:libcmt.lib   # 排除Release静态库
            /NODEFAULTLIB:msvcrtd.lib  # 排除Debug动态库（避免Release模式下冲突）
        >
    )
    # 确保编译器识别正确的C++标准版本
    target_compile_options(${PROJECT_NAME} PRIVATE /Zc:__cplusplus)
endif()

# 不生成控制台窗口
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE ON)
endif()

# 链接Qt库
target_link_libraries(${PROJECT_NAME} 
    Qt5::Widgets
    Qt5::Core
    Qt5::Gui
    Qt5::Network
)