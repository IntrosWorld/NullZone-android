#pragma once

#if defined(PLATFORM_ANDROID)
extern InputManager input;
#endif

class HUD {
private:
    float gunScale = 1;
    int selectedGunType = 0;
    float health = 0;
    int bullets = 0;
    int clips = 0;
    float bulletScale = 1.0f;
    float chargeScale = 0.0f;
    float healthScale = 1.0f;
    int charges = 0;
    Rectangle GunRect = { 0 };
    float t = 0;
public:
    void update(gunType _selectedGunType, float health, int bullets, int clips, int _charges);
    void draw();
    void drawReloadingEffect(float progress);
};

inline void HUD::update(gunType _selectedGunType, float healthRatio, int _bullets, int _clips, int _charges) {
    if (selectedGunType != (int)_selectedGunType) gunScale = 2;
    selectedGunType = (int)_selectedGunType;
    if (health != healthRatio) healthScale = 1.35f;
    health = healthRatio;
    if (bullets != _bullets) bulletScale = 2;
    bullets = _bullets;
    clips = _clips;
    bulletScale = lerp(bulletScale, 1, 10);
    gunScale = lerp(gunScale, 1, 10);
    chargeScale = lerp(chargeScale, 0, 5);
    healthScale = lerp(healthScale, 1.0f, 5);
    if (charges < _charges) chargeScale = 3.0f;
    charges = _charges;
}

inline void HUD::draw() {
    t += GetFrameTime();
    if (t >= 2 * PI) t -= 2 * PI;

#if defined(PLATFORM_ANDROID)
    Rectangle srcTexture = gunSizes[selectedGunType - 1];
    float uiScale = std::min(SCREENWIDTH, SCREENHEIGHT) / 720.0f;
    if (uiScale < 0.82f) uiScale = 0.82f;
    if (uiScale > 1.15f) uiScale = 1.15f;

    float panelX = 18.0f;
    float panelY = 18.0f;
    float panelW = 230.0f * uiScale;
    float panelH = 64.0f * uiScale;
    GunRect = {panelX, panelY, panelW, panelH};
    DrawRectangleRec(GunRect, Fade(WHITE, 0.16f));
    DrawRectangleLinesEx(GunRect, 1, Fade(WHITE, 0.75f));

    float gunScaleDraw = 7.5f * uiScale * gunScale;
    Rectangle dst = {panelX + 12.0f * uiScale, panelY + 18.0f * uiScale, srcTexture.width * gunScaleDraw, srcTexture.height * gunScaleDraw};
    BeginShaderMode(shaderManager[SHADER::FLASH]);
    DrawTexturePro(spriteManager.sprite(SPRITES::GUNS), srcTexture, dst, Vector2Zero(), 0, WHITE);
    EndShaderMode();

    int bulletSize = (int)(28 * uiScale * bulletScale);
    int clipSize = (int)(16 * uiScale);
    DrawText(TextFormat("%d", bullets), (int)(panelX + panelW - 78.0f * uiScale), (int)(panelY + 11.0f * uiScale), bulletSize, WHITE);
    DrawText(TextFormat("/%d", clips), (int)(panelX + panelW - 42.0f * uiScale), (int)(panelY + 25.0f * uiScale), clipSize, Fade(WHITE, 0.82f));
    if (selectedGunType > 0) {
        drawBar({panelX + 10.0f * uiScale, panelY + panelH - 11.0f * uiScale, panelW - 20.0f * uiScale, 7.0f * uiScale}, (float)bullets / (float)GunData[selectedGunType - 1].numbullets);
    }

    float healthW = 260.0f * uiScale * healthScale;
    float healthH = 24.0f * uiScale;
    float healthX = SCREENWIDTH * 0.5f - healthW * 0.5f;
    float healthY = 18.0f;
    DrawRectangle(healthX, healthY, healthW, healthH, Fade(WHITE, 0.22f));
    DrawRectangleLinesEx({healthX, healthY, healthW, healthH}, 1, WHITE);
    DrawRectangle(healthX + 4.0f, healthY + 4.0f, (healthW - 8.0f) * health, healthH - 8.0f, Fade(foregroundColour, 0.85f));

    Rectangle chargesRect = {healthX + healthW + 12.0f * uiScale, healthY, 34.0f * uiScale, healthH};
    DrawRectangleRec(chargesRect, Fade(foregroundColour, 0.18f));
    DrawRectangleLinesEx(chargesRect, 1, foregroundColour);
    int chargeFont = (int)(16 * uiScale);
    DrawText(TextFormat("%d", charges), (int)(chargesRect.x + chargesRect.width * 0.5f - MeasureText(TextFormat("%d", charges), chargeFont) * 0.5f), (int)(chargesRect.y + chargesRect.height * 0.5f - chargeFont * 0.5f), chargeFont, foregroundColour);

    Vector2 aim = input.getAimDirection();
    if (Vector2LengthSqr(aim) < 0.01f) aim = {1, 0};
    Vector2 crosshair = Vector2Add({SCREENWIDTH / 2.0f, SCREENHEIGHT / 2.0f}, Vector2Scale(Vector2Normalize(aim), std::min(SCREENWIDTH, SCREENHEIGHT) * 0.18f));
    DrawTextureEx(spriteManager.sprite(SPRITES::CROSSHAIR), Vector2Subtract(crosshair, {7, 7}), 0, 2, WHITE);
    DrawRectangleGradientV(0, SCREENHEIGHT - 40 * chargeScale, SCREENWIDTH, 40 * chargeScale, (Color){0, 0, 0, 0}, Fade(foregroundColour, 0.5));
    return;
#else

    Rectangle srcTexture = gunSizes[selectedGunType - 1];
    float scale = 5.4 * 2 * gunScale + 0.5 * sin(1.2f * PI * t);
    Vector2 org = Vector2Zero();//{srcTexture.width * scale / 2, srcTexture.height * scale / 2};
    float yOffset = 10;
    float drawWidth = srcTexture.width * scale;
    float drawHeight = srcTexture.height * scale;
    int clipsWidth = MeasureText(TextFormat("%d", clips), 20);
    int bulletsWidth = MeasureText(TextFormat("%d", bullets), 40*bulletScale);
    GunRect.x = SCREENWIDTH - clipsWidth - 20 - bulletsWidth - drawWidth - 20;
    GunRect.width = clipsWidth + bulletsWidth + drawWidth + 30;
    GunRect.height = drawHeight + 20;
    GunRect.y = SCREENHEIGHT - GunRect.height - 10;
    DrawRectangle(GunRect.x, GunRect.y, GunRect.width, GunRect.height, Fade(WHITE, 0.2));
    DrawRectangleLinesEx({GunRect.x, GunRect.y, GunRect.width, GunRect.height}, 1, WHITE);
    Rectangle dst = {SCREENWIDTH - clipsWidth - bulletsWidth - 30 - drawWidth, SCREENHEIGHT - 10 - drawHeight - yOffset, drawWidth, drawHeight};//{SCREENWIDTH - 15.0f, SCREENHEIGHT - 55.0f, srcTexture.width*scale, srcTexture.height*scale};
    BeginShaderMode(shaderManager[SHADER::FLASH]);
    DrawTexturePro(spriteManager.sprite(SPRITES::GUNS), srcTexture, dst, org, 0, WHITE);
    EndShaderMode();
#if defined(PLATFORM_ANDROID)
    Vector2 aim = input.getAimDirection();
    if (Vector2LengthSqr(aim) < 0.01f) aim = {1, 0};
    Vector2 mousePos = Vector2Add({SCREENWIDTH / 2.0f, SCREENHEIGHT / 2.0f}, Vector2Scale(Vector2Normalize(aim), std::min(SCREENWIDTH, SCREENHEIGHT) * 0.18f));
#else
    Vector2 mousePos = GetMousePosition();
#endif
    mousePos = Vector2Subtract(mousePos, {7, 7});
    DrawTextureEx(spriteManager.sprite(SPRITES::CROSSHAIR), mousePos, 0, 2, WHITE);
    DrawText(TextFormat("%d", clips), SCREENWIDTH - clipsWidth - 15, SCREENHEIGHT - 48, 20, WHITE);
    DrawText(TextFormat("%d", bullets), SCREENWIDTH - clipsWidth - 20 - bulletsWidth, SCREENHEIGHT - 10 - 40*bulletScale, 40*bulletScale, WHITE);

    float delta = 100 - GunRect.height;
    if (selectedGunType > 0) drawBar({GunRect.x, GunRect.y - delta, GunRect.width, delta - 5}, (float)bullets / (float)GunData[selectedGunType - 1].numbullets);

    clipsWidth = 300*healthScale;
    int height = 30;
    DrawRectangle(SCREENWIDTH / 2 - clipsWidth / 2, SCREENHEIGHT - height - 10, clipsWidth, height, Fade(WHITE, 0.3));
    DrawRectangleLinesEx({SCREENWIDTH / 2 - clipsWidth / 2, SCREENHEIGHT - height - 10, clipsWidth, height}, 2, WHITE);
    DrawRectangle(SCREENWIDTH / 2 - clipsWidth / 2 + 5, SCREENHEIGHT - height - 10 + 5, (clipsWidth - 10) * health, height - 10, Fade(foregroundColour, 0.8));
    
    Rectangle rect2 = {SCREENWIDTH/2 - 20, SCREENHEIGHT - height - 55, 40, 40};
    DrawRectangleLinesEx(rect2, 1, foregroundColour);
    DrawRectangleRec(rect2, Fade(foregroundColour, 0.2));
    float textDrawX = rect2.x + rect2.width/2 - MeasureText(TextFormat("%d", charges), 20)/2;
    float textDrawY = rect2.y + rect2.height/2 - 20/2;
    DrawText(TextFormat("%d", charges), textDrawX, textDrawY, 20, foregroundColour);

    DrawRectangleGradientV(0, SCREENHEIGHT - 40 * chargeScale, SCREENWIDTH, 40 * chargeScale, (Color){0, 0, 0, 0}, Fade(foregroundColour, 0.5));
#endif
}

inline void HUD::drawReloadingEffect(float progress) {
    if (progress < 0.8)
        DrawRectangle(GunRect.x + 2, GunRect.y + 2, (GunRect.width - 4) * progress / 0.8, GunRect.height - 4, Fade(WHITE, 0.9));
    else 
        DrawRectangle(GunRect.x + 2, GunRect.y + 2, (GunRect.width - 4), GunRect.height - 4, Fade(WHITE, 0.9 - 0.9 * (progress - 0.8) / 0.2));
}
