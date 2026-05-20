cmake_minimum_required(VERSION 3.22.1)

project(nullzone_android LANGUAGES C CXX)

set(PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../../..")
set(RAYLIB_PATH "F:/Android/raylib/raylib-4.2.0" CACHE PATH "raylib 4.2.0 path")

add_library(main SHARED
    "${PROJECT_ROOT}/main.cpp"
)

target_compile_features(main PRIVATE cxx_std_17)
target_compile_options(main PRIVATE
    -Wno-c++11-narrowing
)
target_compile_definitions(main PRIVATE
    PLATFORM_ANDROID
    GRAPHICS_API_OPENGL_ES2
)

target_include_directories(main PRIVATE
    "${PROJECT_ROOT}"
    "${PROJECT_ROOT}/src"
    "${RAYLIB_PATH}/src"
    "${RAYLIB_PATH}/src/external"
    "${ANDROID_NDK}/sources/android/native_app_glue"
)

add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
    IMPORTED_LOCATION "${RAYLIB_PATH}/src/lib/${ANDROID_ABI}/libraylib.a"
)

target_link_options(main PRIVATE
    "-u" "ANativeActivity_onCreate"
    "-Wl,--whole-archive" "${RAYLIB_PATH}/src/lib/${ANDROID_ABI}/libraylib.a" "-Wl,--no-whole-archive"
)

target_link_libraries(main PRIVATE
    raylib
    android
    log
    EGL
    GLESv2
    OpenSLES
    dl
    m
)
