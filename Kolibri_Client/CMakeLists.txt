cmake_minimum_required(VERSION 3.14)

project(Kolibri_Client LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" "${CMAKE_SOURCE_DIR}/../cmake_commonsettings")
include(.My_CMakeStartScript)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS
  Core
  Network
)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
  Core
  Network
)

set(CommonDir ${CMAKE_SOURCE_DIR}/../Common)
set(FormatDir ${CommonDir}/pascal_format)

add_executable(Kolibri_Client
  main.cpp
  screenlogger.h screenlogger.cpp
  serverconnector.h serverconnector.cpp
  nexttimerandomizer.h nexttimerandomizer.cpp
  netmetricscalculator.h netmetricscalculator.cpp
  devstatuscalculator.h devstatuscalculator.cpp
  logmessagescalculator.h logmessagescalculator.cpp
  ${CommonDir}/supportedrequests.h ${CommonDir}/supportedrequests.cpp
  ${CommonDir}/supportedsettings.h ${CommonDir}/supportedsettings.cpp
  ${CommonDir}/jsonparser.h ${CommonDir}/jsonparser.cpp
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

target_link_libraries(Kolibri_Client
  Qt${QT_VERSION_MAJOR}::Core
  Qt${QT_VERSION_MAJOR}::Network
)
