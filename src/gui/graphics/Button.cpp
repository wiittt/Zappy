/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Button.cpp
*/

#include "Button.hpp"

namespace zappy::gui::graphics {

bool Button::isClicked() const
{
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, rect_) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        return true;
    }
    return false;
}

void Button::draw() const
{
        Vector2 mousePoint = GetMousePosition();
        bool isHovered = CheckCollisionPointRec(mousePoint, rect_);

        Color bgColor = isHovered ? LIGHTGRAY : DARKGRAY;
        Color textColor = isHovered ? BLACK : RAYWHITE;

        DrawRectangleRec(rect_, bgColor);
        DrawRectangleLinesEx(rect_, 2, BLACK);

        int fontSize = 20;
        int textWidth = MeasureText(text_.c_str(), fontSize);
        DrawText(text_.c_str(), rect_.x + (rect_.width - textWidth) / 2, rect_.y + (rect_.height - fontSize) / 2, fontSize, textColor);
}

void Button::setPosition(float x, float y)
{
    rect_.x = x;
    rect_.y = y;
}

}
