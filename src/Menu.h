#pragma once

void drawMenuBackground(std::string menuName, bool clear = true) {
    if (clear) ClearBackground(backgroundColour);
    DrawTextPro(GetFontDefault(), menuName.c_str(), {20, SCREENHEIGHT - 20}, {0,0}, -90, 80, 10, foregroundColour2);
}

bool drawButton(Rectangle rect, std::string text, int textSize, Color colour) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleLinesEx(rect, 1, colour);
    DrawRectangleRec(rect, hovered ? Fade(colour, 0.3) : Fade(colour, 0.2));
    float textDrawX = rect.x + rect.width/2 - MeasureText(text.c_str(), textSize)/2;
    float textDrawY = rect.y + rect.height/2 - textSize/2;
    DrawText(text.c_str(), textDrawX, textDrawY, textSize, colour);
    return hovered && IsMouseButtonReleased(0);
}

int drawLevelButtons(Rectangle rect, int numButtons, int columns) {
    Vector2 mouse = GetMousePosition();

    float spacing = 80.0f;
    float baseSize = 60.0f;

    int rows = (numButtons + columns - 1) / columns;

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