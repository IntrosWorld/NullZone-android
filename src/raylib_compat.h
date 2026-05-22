#pragma once

#include "raylib.h"

#if defined(PLATFORM_ANDROID)
inline Sound LoadSoundAlias(Sound sound) {
    return sound;
}

inline void UnloadSoundAlias(Sound sound) {
    (void)sound;
}

inline bool IsRenderTextureValid(RenderTexture2D target) {
    return target.id > 0 && target.texture.id > 0;
}
#endif
