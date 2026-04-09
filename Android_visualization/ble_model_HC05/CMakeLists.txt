cmake_minimum_required(VERSION 3.8)

project(ble_model_HC05 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# QtCreator supports the following variables for Android, which are identical to qmake Android variables.
# Check http://doc.qt.io/qt-5/deployment-android.html for more information.
# They need to be set before the find_package(Qt5 ...) call.

#if(ANDROID)
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
#    if (ANDROID_ABI STREQUAL "armeabi-v7a")
#        set(ANDROID_EXTRA_LIBS
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libcrypto.so
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libssl.so)
#    endif()
#endif()

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Bluetooth) #寻找Bluetooth模块
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Bluetooth) #寻找Bluetooth模块

find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS PrintSupport)
include_directories(./) #这个文件夹是qcustomplot.h的位置

#配置libtorch
set(Torch_DIR "./libtorch/share/cmake/Torch")
find_package(Torch REQUIRED)
include_directories(${TORCH_INCLUDE_DIRS})

if(ANDROID)
  add_library(ble_model_HC05 SHARED
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    globalData.cpp
    qcustomplot.cpp
    globalData.h
    qcustomplot.h
    torch_utils.h
    model.h
    sleep_stage.cpp
    sleep_stage.h
    sleep_stage.ui
    image.qrc
    模拟数据.txt
  )
else()
  add_executable(ble_model_HC05
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    globalData.cpp
    qcustomplot.cpp
    globalData.h
    qcustomplot.h
    torch_utils.h
    model.h
    sleep_stage.cpp
    sleep_stage.h
    sleep_stage.ui
    image.qrc
    模拟数据.txt
  )
endif()

target_link_libraries(ble_model_HC05 PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt5::Widgets
    Qt${QT_VERSION_MAJOR}::Bluetooth #添加蓝牙
    Qt${QT_VERSION_MAJOR}::PrintSupport
    ${TORCH_LIBRARIES}
    )

# 定义资源文件路径
set(RESOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/logo.rc")
target_sources(ble_model_HC05 PRIVATE ${RESOURCE_FILE})
