#pragma once

#include <thread>
#include <mutex>
#include <atomic>
#include <string>

#include "raylib.h"

enum class SHADER : int { 
    FLASH,
    VIGNETTE,
    BRIGHT_EXTRACTOR,
    BLUR,
    SHOCKWAVE,
    GRID
};

namespace SHADER_LOCS {
    int BLUR_STRENGTH;
    int SHOCKWAVE_TIME;
    int SHOCKWAVE_CENTRE;
    int GRID_CENTRE;
    int GRID_TIME;
}


class ShaderManager {
private:
    static const int numShaders = 6;
    std::string paths[numShaders];
    Shader shaders[numShaders];
    int i = 0;
public:
    void loadData();
    bool isLoading = true;
    float unitLoaded = 0;
    ShaderManager();
    ~ShaderManager();
    Shader shader(SHADER shader) const;
    Shader operator[](SHADER shader) const;
    void loadShader();
    void unload();
    void setup();
    void setResolution(int width, int height);
};

inline ShaderManager::ShaderManager() {
#if defined(PLATFORM_ANDROID)
    paths[(int)SHADER::BLUR] = "shaders/android/blur.glsl";
    paths[(int)SHADER::VIGNETTE] = "shaders/android/vignette.glsl";
    paths[(int)SHADER::BRIGHT_EXTRACTOR] = "shaders/android/brightExtractor.glsl";
    paths[(int)SHADER::FLASH] = "shaders/android/flash.glsl";
    paths[(int)SHADER::SHOCKWAVE] = "shaders/android/shockwave.glsl";
    paths[(int)SHADER::GRID] = "shaders/android/grid.glsl";
#else
    paths[(int)SHADER::BLUR] = "shaders/blur.glsl";
    paths[(int)SHADER::VIGNETTE] = "shaders/vignette.glsl";
    paths[(int)SHADER::BRIGHT_EXTRACTOR] = "shaders/brightExtractor.glsl";
    paths[(int)SHADER::FLASH] = "shaders/flash.glsl";
    paths[(int)SHADER::SHOCKWAVE] = "shaders/shockwave.glsl";
    paths[(int)SHADER::GRID] = "shaders/grid.glsl";
#endif
    
    i = 0;
}

inline void ShaderManager::loadData() {
    isLoading = true;
    for (int i = 0; i < numShaders; i++) {
        shaders[i] = LoadShader(0, paths[i].c_str());
        unitLoaded = (float)(i+1)/numShaders;
    }
    isLoading = false;
}

inline void ShaderManager::loadShader() {
    shaders[i] = LoadShader(0, paths[i].c_str());
    unitLoaded = (float)(i+1)/numShaders;
    i++;
    if (i == numShaders) isLoading = false;
}

inline Shader ShaderManager::shader(SHADER shader) const {
    return shaders[(int)shader];
}

inline Shader ShaderManager::operator[](SHADER shader) const {
    return shaders[(int)shader];
}

inline void ShaderManager::unload() {
    for (int i = 0; i < numShaders; i++) {
        UnloadShader(shaders[i]);
    }
}

inline ShaderManager::~ShaderManager() {
    unload();
}

inline void ShaderManager::setup() {
    SHADER_LOCS::BLUR_STRENGTH = GetShaderLocation(shader(SHADER::BLUR), "strength");
    SHADER_LOCS::SHOCKWAVE_CENTRE = GetShaderLocation(shader(SHADER::SHOCKWAVE), "shockwaveCenter");
    SHADER_LOCS::SHOCKWAVE_TIME = GetShaderLocation(shader(SHADER::SHOCKWAVE), "time");
    SHADER_LOCS::GRID_CENTRE = GetShaderLocation(shader(SHADER::GRID), "centre");
    SHADER_LOCS::GRID_TIME = GetShaderLocation(shader(SHADER::GRID), "time");
}

inline void ShaderManager::setResolution(int width, int height) {
    int resLoc = GetShaderLocation(shader(SHADER::BLUR), "resolution");
    Vector2 res = { (float)width, (float)height };
    SetShaderValue(shader(SHADER::BLUR), resLoc, &res, SHADER_UNIFORM_VEC2);
    resLoc = GetShaderLocation(shader(SHADER::SHOCKWAVE), "resolution");
    SetShaderValue(shader(SHADER::SHOCKWAVE), resLoc, &res, SHADER_UNIFORM_VEC2);
    resLoc = GetShaderLocation(shader(SHADER::GRID), "resolution");
    SetShaderValue(shader(SHADER::GRID), resLoc, &res, SHADER_UNIFORM_VEC2);
    resLoc = GetShaderLocation(shader(SHADER::VIGNETTE), "resolution");
    SetShaderValue(shader(SHADER::VIGNETTE), resLoc, &res, SHADER_UNIFORM_VEC2);
    std::cout<<"Resolution set\n";
}
