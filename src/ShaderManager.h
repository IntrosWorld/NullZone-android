#pragma once

#include <thread>
#include <mutex>
#include <atomic>
#include <string>

#include "raylib.h"

enum class SHADER { 
    FLASH,
    VIGNETTE,
    BRIGHT_EXTRACTOR,
    BLUR,
    SHOCKWAVE
};

namespace SHADER_LOCS {
    int BLUR_STRENGTH;
    int SHOCKWAVE_TIME;
    int SHOCKWAVE_CENTRE;
}


class ShaderManager {
private:
    static const int numShaders = 5;
    std::thread loadingThread;
    std::string paths[numShaders];
    Shader shaders[numShaders];
    int i = 0;
public:
    void loadData();
    std::atomic<bool> isLoading = true;
    std::atomic<float> unitLoaded = 0;
    ShaderManager();
    ~ShaderManager();
    Shader shader(SHADER shader);
    void loadShader();
    void unload();
    void setup();
    void setResolution(int width, int height);
};

inline ShaderManager::ShaderManager() {
    paths[(int)SHADER::BLUR] = "shaders/blur.glsl";
    paths[(int)SHADER::VIGNETTE] = "shaders/vignette.glsl";
    paths[(int)SHADER::BRIGHT_EXTRACTOR] = "shaders/brightExtractor.glsl";
    paths[(int)SHADER::FLASH] = "shaders/flash.glsl";
    paths[(int)SHADER::SHOCKWAVE] = "shaders/shockwave.glsl";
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

inline Shader ShaderManager::shader(SHADER shader) {
    return shaders[(int)shader];
}

inline void ShaderManager::unload() {
    // loadingThread.join();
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
}

inline void ShaderManager::setResolution(int width, int height) {
    int resLoc = GetShaderLocation(shader(SHADER::BLUR), "resolution");
    Vector2 res = { (float)width, (float)height };
    SetShaderValue(shader(SHADER::BLUR), resLoc, &res, SHADER_UNIFORM_VEC2);
    resLoc = GetShaderLocation(shader(SHADER::SHOCKWAVE), "resolution");
    SetShaderValue(shader(SHADER::SHOCKWAVE), resLoc, &res, SHADER_UNIFORM_VEC2);
}