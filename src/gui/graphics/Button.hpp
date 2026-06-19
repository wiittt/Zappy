/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Button.hpp
*/

#ifndef BUTTON_HPP_
#define BUTTON_HPP_

#include <raylib.h>
#include <string>

namespace zappy::gui::graphics {
    class Button {
    public:
        Button(float x, float y, float width, float height, const std::string& text)
            : rect_{x, y, width, height}, text_{text} {}

        bool isClicked() const;
        void draw() const;
        void setPosition(float x, float y);

    private:
        Rectangle rect_;
        std::string text_;
    };
}

#endif /* !BUTTON_HPP_ */
