// main.cpp — Simple Calculator using SFML 3 (fixed for SFML 3)
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <cmath>

class Calculator {
public:
    std::string currentInput;
    char operation;
    double operand1;
    bool operationSet;

    Calculator() : operation(0), operand1(0), operationSet(false) {}

    void input(char c) {
        if ((c >= '0' && c <= '9') || c == '.') {
            currentInput += c;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (!currentInput.empty()) {
                operand1 = std::stod(currentInput);
                operation = c;
                currentInput.clear();
                operationSet = true;
            }
        }
        else if (c == '=') {
            if (operationSet && !currentInput.empty()) {
                double operand2 = std::stod(currentInput);
                double result = 0;
                switch (operation) {
                    case '+': result = operand1 + operand2; break;
                    case '-': result = operand1 - operand2; break;
                    case '*': result = operand1 * operand2; break;
                    case '/': 
                        if (operand2 != 0) result = operand1 / operand2;
                        else currentInput = "Error: Div by 0";
                        break;
                }
                if (currentInput != "Error: Div by 0") {
                    currentInput = std::to_string(result);
                }
                operationSet = false;
                operation = 0;
            }
        }
        else if (c == 'C') {
            currentInput.clear();
            operationSet = false;
            operation = 0;
            operand1 = 0;
        }
    }

    std::string getDisplay() {
        return currentInput.empty() ? "0" : currentInput;
    }
};

struct Button {
    sf::RectangleShape rect;
    sf::Text text;
    char value;

    Button(const sf::Font& font) : text(font) {}
};

int main() {
    sf::RenderWindow window(sf::VideoMode({400, 600}), "SFML 3 Calculator");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf") &&
        !font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") &&
        !font.openFromFile("C:\\Windows\\Fonts\\Arial.ttf")) {
        std::cerr << "Warning: Could not load fonts.\n";
    }

    // Display text
    sf::Text displayText(font);
    displayText.setString("");
    displayText.setCharacterSize(48);
    displayText.setFillColor(sf::Color::White);
    displayText.setPosition(sf::Vector2f(20.f, 20.f));

    Calculator calc;

    // Buttons layout - simple grid for digits and operators
    Button buttons[16] = {
        Button(font), Button(font), Button(font), Button(font),
        Button(font), Button(font), Button(font), Button(font),
        Button(font), Button(font), Button(font), Button(font),
        Button(font), Button(font), Button(font), Button(font)
    };
    const std::string labels = "789/456*123-0.=C+";
    int index = 0;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            buttons[index].rect.setSize({90.f, 90.f});
            buttons[index].rect.setFillColor(sf::Color(50, 50, 50));
            buttons[index].rect.setPosition(sf::Vector2f(20.f + col * 100.f, 100.f + row * 100.f));

            buttons[index].text.setString(labels[index]);
            buttons[index].text.setCharacterSize(36);
            buttons[index].text.setFillColor(sf::Color::White);
            buttons[index].text.setPosition(sf::Vector2f(
                buttons[index].rect.getPosition().x + 30.f,
                buttons[index].rect.getPosition().y + 20.f));

            buttons[index].value = labels[index];
            ++index;
        }
    }

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (auto* mp = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mp->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    for (auto& b : buttons) {
                        if (b.rect.getGlobalBounds().contains(mousePos)) {
                            calc.input(b.value);
                            break;
                        }
                    }
                }
            }
        }

        displayText.setString(calc.getDisplay());

        window.clear(sf::Color::Black);
        window.draw(displayText);
        for (auto& b : buttons) {
            window.draw(b.rect);
            window.draw(b.text);
        }
        window.display();
    }
    return 0;
}
