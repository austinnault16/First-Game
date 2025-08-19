cmake_minimum_required(VERSION 3.20)
project(DeadRural LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.3.9
)
FetchContent_MakeAvailable(glfw)

find_package(Vulkan QUIET)

if (NOT Vulkan_FOUND)
  message(STATUS "Vulkan not found via CMake. Falling back to VULKAN_SDK env.")
  if (NOT DEFINED ENV{VULKAN_SDK})
    message(FATAL_ERROR "VULKAN_SDK is not set. Install Vulkan SDK and reopen PowerShell.")
  endif()
  set(VULKAN_INCLUDE_DIR "$ENV{VULKAN_SDK}/Include")
  if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(VULKAN_LIB "$ENV{VULKAN_SDK}/Lib/vulkan-1.lib")
  else()
    set(VULKAN_LIB "$ENV{VULKAN_SDK}/Lib32/vulkan-1.lib")
  endif()
  add_library(Vulkan::Vulkan INTERFACE IMPORTED)
  set_target_properties(Vulkan::Vulkan PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${VULKAN_INCLUDE_DIR}"
    INTERFACE_LINK_LIBRARIES "${VULKAN_LIB}"
  )
endif()

add_executable(DeadRural
  src/main.cpp
)

target_link_libraries(DeadRural PRIVATE glfw Vulkan::Vulkan)

if (MSVC)
  target_link_libraries(DeadRural PRIVATE
    user32
    gdi32
    shell32
    ole32
    comctl32
    winmm
    imm32
    version
    dinput8
    dxguid
    ws2_32
    bcrypt
  )
endif()

target_compile_definitions(DeadRural PRIVATE GLFW_INCLUDE_NONE NOMINMAX WIN32_LEAN_AND_MEAN)
