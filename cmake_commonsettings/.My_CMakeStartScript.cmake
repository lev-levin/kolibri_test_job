# Common module for include to all CMakeLists.txt
# Strings for include this module are
#   set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" "<full path to directory with .My_CMakeStartScript.cmake>")
#   include(.My_CMakeStartScript)
# ******************************************************************************************************************

#**************************************************************************************
#**************************************************************************************
#**************************************************************************************

macro(call_package _pkg)
  set(${_pkg}_DIR ${my_cmake_utils_dir})
  find_package(${_pkg} REQUIRED)
endmacro()

# ***** Adjusting build type
# This is an important value even for Visual Studio because is a part of output directory name
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# ***** Adjusting common root for all projects (${my_home})
set(cmake_utils_dir "cmake_commonsettings")
get_filename_component(my_home "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
set(old_my_home "")
while((NOT EXISTS "${my_home}/${cmake_utils_dir}") AND (NOT "${my_home}" STREQUAL "${old_my_home}"))
  set(old_my_home "${my_home}")
  get_filename_component(my_home "${my_home}" DIRECTORY)
endwhile()
if(NOT EXISTS "${my_home}/${cmake_utils_dir}")
  message(FATAL_ERROR "***** SUBDIRECTORY 'cmake_commonsettings' NOT FOUND IN APPLICATION SOURCE DIR OR IT'S PARENT DIRS")
endif()

# ***** Adjusting special directories for all projects
cmake_host_system_information(RESULT mcmss_os_name QUERY OS_NAME)
string(TOUPPER ${mcmss_os_name} mcmss_os_name)
if(${UserName} STREQUAL "levin")                                   # adjusting for user "levin"
  if(${mcmss_os_name} STREQUAL "WINDOWS")
    set(my_projects "${my_home}")
    set(my_shared "${my_projects}/shared")
    set(my_common "${my_shared}/vn_common")
  elseif(${mcmss_os_name} STREQUAL "MACOS")
    set(my_projects "${my_home}/MyProjects")
    set(my_shared "${my_projects}/shared")
    set(my_common "${my_shared}/vn_common")
  endif()
# info about other users place here, otherwise you will go to FATAL_ERROR below
else()
  message(FATAL_ERROR "***** YOU MUST USE CMAKE SCRIPT, CALLING .My_CMakeStartScript.cmake, WITH PARAMETER -D<registered_user_name>")
endif()

# ***** Adjusting cmake-utils directory
set(my_cmake_utils_dir "${my_home}/${cmake_utils_dir}")

# ***** Adjusting target platform variable (${cpp_platform_suffix}) and target architecture variable (${cpp_arch_id})
call_package(.CommonDirs)

# ***** Adjusting path's suffix for all standard binaries
if("${cpp_output_suffix}" STREQUAL "")
  if(${MSVC})
    set(cpp_out_suffix "msvc-v${MSVC_TOOLSET_VERSION}")
  else()
    set(cpp_out_suffix "${CMAKE_CXX_COMPILER_ID}-ver${CMAKE_CXX_COMPILER_VERSION}")
  endif()
else()
  set(cpp_out_suffix ${cpp_output_suffix})
endif()
if("${cpp_out_suffix}" STREQUAL "")
  set(cpp_include_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}/include")
  set(cpp_lib_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}/lib")
  set(cpp_bin_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}/bin")
else()
  set(cpp_include_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}-${cpp_out_suffix}/include")
  set(cpp_lib_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}-${cpp_out_suffix}/lib")
  set(cpp_bin_suffix "bin-${cpp_platform_suffix}/${cpp_arch_id}/${CMAKE_BUILD_TYPE}-${cpp_out_suffix}/bin")
endif()

# ***** Adjusting output directories
set(my_output_root_bin "${CMAKE_SOURCE_DIR}/${cpp_bin_suffix}")
set(my_output_root_lib "${CMAKE_SOURCE_DIR}/${cpp_lib_suffix}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${my_output_root_bin})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${my_output_root_bin})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${my_output_root_lib})

foreach(output_config ${CMAKE_CONFIGURATION_TYPES})
  string(TOUPPER ${output_config} output_config_upper)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${output_config_upper} ${my_output_root_bin})
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${output_config_upper} ${my_output_root_bin})
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${output_config_upper} ${my_output_root_lib})
endforeach(output_config)
