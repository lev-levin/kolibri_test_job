cmake_minimum_required(VERSION 3.5)

project(Kolibri_Server VERSION 0.1 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" "${CMAKE_SOURCE_DIR}/../cmake_commonsettings")
include(.My_CMakeStartScript)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(CommonDir ${CMAKE_SOURCE_DIR}/../Common)
set(FormatDir ${CommonDir}/pascal_format)

set(PROJECT_SOURCES
  main.cpp
  mainwindow.h mainwindow.cpp
  workspace.h workspace.cpp
  workspace_events.h workspace_events.cpp
  workspace_messages.h workspace_messages.cpp
  workspace_log.h workspace_log.cpp
  workspace_settings.h workspace_settings.cpp
  delegate_button.h delegate_button.cpp
  delegate_events.h delegate_events.cpp
  delegate_messages.h delegate_messages.cpp
  communicator.h communicator.cpp
  tcplistener.h tcplistener.cpp
  tcpclient.h tcpclient.cpp
  ${CommonDir}/supportedrequests.h ${CommonDir}/supportedrequests.cpp
  ${CommonDir}/supportedsettings.h ${CommonDir}/supportedsettings.cpp
  ${CommonDir}/dialogabstractclass.h ${CommonDir}/dialogabstractclass.cpp
  ${CommonDir}/dialogemptyclass.h ${CommonDir}/dialogemptyclass.cpp
  ${CommonDir}/dialogauthclass.h ${CommonDir}/dialogauthclass.cpp
  ${CommonDir}/dialogactivityclass.h ${CommonDir}/dialogactivityclass.cpp
  ${CommonDir}/dialognetmetricsclass.h ${CommonDir}/dialognetmetricsclass.cpp
  ${CommonDir}/dialogdevstatusclass.h ${CommonDir}/dialogdevstatusclass.cpp
  ${CommonDir}/dialoglogclass.h ${CommonDir}/dialoglogclass.cpp
  ${CommonDir}/dialogsettingsclass.h ${CommonDir}/dialogsettingsclass.cpp
  ${CommonDir}/dialogokclass.h ${CommonDir}/dialogokclass.cpp
  ${FormatDir}/cpp_unicode.h ${FormatDir}/cpp_unicode.cpp ${FormatDir}/cpp_unicode_windows.cpp
  ${FormatDir}/dwmutex.h ${FormatDir}/dwmutex_windows.cpp
  ${FormatDir}/pascal_format.h ${FormatDir}/pascal_format.cpp
  ${FormatDir}/pasfmt_thread_support.h ${FormatDir}/pasfmt_thread_support.cpp
)

include_directories(
  ${CommonDir}
  ${FormatDir}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Kolibri_Server
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Kolibri_Server APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Kolibri_Server SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Kolibri_Server
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Kolibri_Server PRIVATE
  Qt${QT_VERSION_MAJOR}::Widgets
  Qt${QT_VERSION_MAJOR}::Network
)

set_target_properties(Kolibri_Server PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Kolibri_Server)
endif()
