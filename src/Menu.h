#pragma once

void drawMenuBackground(std::string menuName, bool clear = true) {
    if (clear) ClearBackground(backgroundColour);
    DrawTextPro(GetFontDefault(), menuName.c_str(), {20, SCREENHEIGHT - 20}, {0,0}, -90, 80, 10, foregroundColour2);
}

bool drawButton(Rectangle rect, std::string text, int textSize, Color colour) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    bool tapped = false;
#if defined(PLATFORM_ANDROID)
    Vector2 mouse = GetMousePosition();
    if (mouse.x >= 0.0f && mouse.x <= 1.5f && mouse.y >= 0.0f && mouse.y <= 1.5f) {
        mouse = {mouse.x * GetScreenWidth(), mouse.y * GetScreenHeight()};
    }
    if (CheckCollisionPointRec(mouse, rect)) hovered = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, rect)) {
        hovered = true;
        tapped = true;
    }
    if (IsGestureDetected(GESTURE_TAP)) {
        Vector2 touch = GetTouchPosition(0);
        if (touch.x >= 0.0f && touch.x <= 1.5f && touch.y >= 0.0f && touch.y <= 1.5f) {
            touch = {touch.x * GetScreenWidth(), touch.y * GetScreenHeight()};
        }
        tapped = CheckCollisionPointRec(touch, rect);
        hovered = hovered || tapped;
    }
#endif
    DrawRectangleLinesEx(rect, 1, colour);
    DrawRectangleRec(rect, hovered ? Fade(colour, 0.3) : Fade(colour, 0.2));
    float textDrawX = rect.x + rect.width/2 - MeasureText(text.c_str(), textSize)/2;
    float textDrawY = rect.y + rect.height/2 - textSize/2;
    DrawText(text.c_str(), textDrawX, textDrawY, textSize, colour);
    bool released = IsMouseButtonReleased(0);
#if defined(PLATFORM_ANDROID)
    return tapped;
#endif
    return hovered && released;
}

int drawLevelButtons(Rectangle rect, int numButtons, int columns) {
    Vector2 mouse = GetMousePosition();

    int rows = (numButtons + columns - 1) / columns;
    float cellW = rect.width / (float)columns;
    float cellH = rect.height / (float)rows;
    float spacing = (cellW < cellH ? cellW : cellH) * 0.95f;
    float baseSize = spacing * 0.72f;

    float gridWidth = columns * spacing;
    float gridHeight = rows * spacing;

    float startX = rect.x + (rect.width - gridWidth) / 2.0f;
    float startY = rect.y + (rect.height - gridHeight) / 2.0f;

    for (int i = 0; i < numButtons; i++)
    {
        float delX = (i % columns) * spacing;
        float delY = (i / columns) * spacing;

        Vector2 center = {
            startX + delX + baseSize / 2,
            startY + delY + baseSize / 2
        };

        float dx = mouse.x - center.x;
        float dy = mouse.y - center.y;
        float distance = sqrt(dx*dx + dy*dy);

        float maxDist = 300.0f;
        float minScale = 0.7f;
        float maxScale = 1.4f;

        float t = distance / maxDist;
        if (t > 1.0f) t = 1.0f;

        float scale = maxScale - t * (maxScale - minScale);

        float size = baseSize * scale;

        Rectangle btnRect = {
            center.x - size / 2,
            center.y - size / 2,
            size,
            size
        };

        int x = drawButton(btnRect, std::to_string(i+1), 30 * scale, Fade(foregroundColour2, 1 - t));
        if (x == 1) return i;
    }
    return -1;
}

void drawSlider(Rectangle rect, int* val, int del, int textSize) {
    float sensitivity = 0.8f;
    DrawRectangleRec(rect, backgroundColour2);
    if (drawButton({rect.x, rect.y, rect.height, rect.height}, "<", textSize, foregroundColour2)) *val -= del;
    if (drawButton({rect.x + rect.width - rect.height, rect.y, rect.height, rect.height}, ">", textSize, foregroundColour2)) *val += del;
    drawButton(rect, std::to_string(*val), textSize, foregroundColour2);
    if (IsMouseButtonDown(0) && CheckCollisionPointRec(GetMousePosition(), rect)) *val += GetMouseDelta().x * sensitivity;
} 
