set(cpp_arch_64bit ON CACHE BOOL "Destination architecture is 64-bits (32-bits if OFF)")
set(cpp_output_suffix "" CACHE STRING "Suffix for path where placing output files")

# ***** Destination platform suffix
if(WIN32)
  set(cpp_platform_suffix "windows")
elseif(ANDROID)
  set(cpp_platform_suffix "android")
elseif(APPLE)
  set(cpp_platform_suffix "apple")
else()
  set(cpp_platform_suffix "linux")
endif()
# ***** Destination architecture definition
set(cpp_arch_id "")
if(ANDROID)
  string(REGEX REPLACE "[ -]" "_" cpp_arch_id "${ANDROID_ABI}")
else()
  string(FIND "${CMAKE_BINARY_DIR}" "x86" x86place)
  string(FIND "${CMAKE_BINARY_DIR}" "x64" x64place)
  if(${x64place} GREATER_EQUAL "0")
    set(cpp_arch_id "x64")
  elseif(${x86place} GREATER_EQUAL "0")
    set(cpp_arch_id "x86")
  elseif(${cpp_arch_64bit})
    set(cpp_arch_id "x64")
  else()
    set(cpp_arch_id "x86")
  endif()
endif()
add_compile_definitions(
  ${cpp_arch_id}        
  ${cpp_platform_suffix}
  ${cpp_platform_suffix}_${cpp_arch_id}
)
