#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <vector>
#include <locale>
#include "exprtk.hpp"

using namespace sf;
using namespace exprtk;

int main() {
    setlocale(LC_ALL, "ru");
    Font font;
    if (!font.loadFromFile("arialmt.ttf")) {
        return -1;
    }

    //---------------------------------------------Константы, текст и кнопки----------------------------------------------------------------------------
    const int WINDOW_SIZE = 1000;
    const float WINDOW_SIZE_2 = WINDOW_SIZE / 2.0f;
    const double maxGrid = 10.0;
    const double minGrid = -10.0;
    const float SCALE = 40.0f;
    const int startXY = 100;
    const int endXY = 925;
    bool isGraphValid = false;
    int createBtnYPos = 330;
    int moreGraphBtnYPos = 180;

    Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(24);
    inputText.setFillColor(Color::White);
    inputText.setPosition(WINDOW_SIZE + 210, 110);
    std::string inputString = "1";
    inputText.setString(inputString);

    Text btnText;
    btnText.setFont(font);
    btnText.setCharacterSize(20);
    btnText.setFillColor(Color::White);
    btnText.setString(L"Создать");

    Text moreGraph;
    moreGraph.setFont(font);
    moreGraph.setCharacterSize(45);
    moreGraph.setFillColor(Color::White);
    moreGraph.setString("+");

    RectangleShape moreGraphBtn(Vector2f(70.0f, 70.0f));
    moreGraphBtn.setFillColor(Color(115, 115, 115));
    moreGraphBtn.setOutlineThickness(1.0f);
    moreGraphBtn.setOutlineColor(Color(186, 186, 186));
    moreGraphBtn.setPosition(WINDOW_SIZE + 200, moreGraphBtnYPos);

    RectangleShape textArea(Vector2f(400.0f, 50.0f));
    textArea.setFillColor(Color(115, 115, 115));
    textArea.setPosition(WINDOW_SIZE + 200, 100);
    textArea.setOutlineThickness(3.0f);
    textArea.setOutlineColor(Color(186, 186, 186));

    RectangleShape btn(Vector2f(250.0f, 35.0f));
    btn.setFillColor(Color(191, 191, 191));
    btn.setPosition(WINDOW_SIZE + 275, createBtnYPos);
    btn.setOutlineThickness(2.0f);
    btn.setOutlineColor(Color(59, 59, 59));

    FloatRect textRect = btnText.getLocalBounds();
    btnText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    btnText.setPosition(WINDOW_SIZE + 275 + 125, createBtnYPos + 17.5f);

    FloatRect moreGraphRect = moreGraph.getLocalBounds();
    moreGraph.setOrigin(moreGraphRect.left + moreGraphRect.width / 2.0f, moreGraphRect.top + moreGraphRect.height / 2.0f);
    moreGraph.setPosition(WINDOW_SIZE + 235, moreGraphBtnYPos + 35);

    RenderWindow window(sf::VideoMode(1800, WINDOW_SIZE), "SFML");

    //--------------------------------------------------Парсер-------------------------------------------------------------------------------------

    double x = 0.0;

    symbol_table<double> symbol_table;
    symbol_table.add_variable("x", x);
    
    expression<double> expression;
    expression.register_symbol_table(symbol_table);

    parser<double> parser;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8) {
                    if (!inputString.empty())
                        inputString.pop_back();
                }
                else if (event.text.unicode < 128 && event.text.unicode > 31) {
                    inputString += static_cast<char>(event.text.unicode);
                }
                inputText.setString(inputString);
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mouseX = event.mouseButton.x;
                    float mouseY = event.mouseButton.y;

                    if (btn.getGlobalBounds().contains(mouseX, mouseY)) {
                        if (parser.compile(inputString, expression)) {
                            isGraphValid = true;
                            std::cout << "График построен: " << inputString << std::endl;
                        }
                        else {
                            isGraphValid = false;
                            std::cout << "Ошибка в графике: " << inputString << std::endl;
                        }
                    }
                }
            }
            if (event.type == Event::Closed)
                window.close();
        }
        window.clear(Color::White);
        //Ось X
        RectangleShape axisX(Vector2f(825.0f, 4.0f));
        axisX.setFillColor(Color::Black);
        axisX.setPosition(startXY, WINDOW_SIZE_2 - 2.0f);
        //Ось Y
        RectangleShape axisY(Vector2f(4.0f, 825.0f));
        axisY.setFillColor(Color::Black);
        axisY.setPosition(WINDOW_SIZE_2 - 2.0f, startXY - 25);
        //Стрелка X
        ConvexShape arrowX(3);
        arrowX.setPoint(0, Vector2f(endXY + 15, WINDOW_SIZE_2));
        arrowX.setPoint(1, Vector2f(endXY - 12, WINDOW_SIZE_2 - 12));
        arrowX.setPoint(2, Vector2f(endXY - 12, WINDOW_SIZE_2 + 12));
        arrowX.setFillColor(Color::Black);
        //Стрелка Y
        ConvexShape arrowY(3);
        arrowY.setPoint(0, Vector2f(WINDOW_SIZE_2, startXY - 40));
        arrowY.setPoint(1, Vector2f(WINDOW_SIZE_2 - 12, startXY - 15));
        arrowY.setPoint(2, Vector2f(WINDOW_SIZE_2 + 12, startXY - 15));
        arrowY.setFillColor(Color::Black);
        //Разметки осей
        RectangleShape px(Vector2f(2.0f, 30.0f));
        RectangleShape py(Vector2f(30.0f, 2.0f));
        px.setFillColor(Color::Black);
        py.setFillColor(Color::Black);
        for (int i = 0; i <= 20; ++i) {
            if (i == 10) {
                continue;
            }
            int x = i * SCALE + startXY;
            px.setPosition(x, WINDOW_SIZE_2 - 15.0f);
            window.draw(px);
        }
        for (int i = 0; i <= 20; ++i) {
            if (i == 10) {
                continue;
            }
            int y = i * SCALE + startXY;
            py.setPosition(WINDOW_SIZE_2 - 15.0f, y);
            window.draw(py);
        }
        //Разделение зон
        RectangleShape zone(Vector2f(7.0f, 1000.0f));
        zone.setFillColor(Color::Black);
        zone.setPosition(WINDOW_SIZE, 0.0f);

        //Парсер. График
        VertexArray graph(LineStrip);
        if (isGraphValid) {
            for (double i = -10; i < 10; i += 0.01) {
                x = i;

                double y = expression.value() * SCALE;

                double px = i * SCALE + WINDOW_SIZE_2;
                double py = WINDOW_SIZE_2 - y;
                graph.append(Vertex(Vector2f(px, py), Color::Red));
            }
        }
//--------------------------------------------------Отображение-----------------------------------------------------------------------
        window.draw(axisX);
        window.draw(axisY);
        window.draw(arrowX);
        window.draw(arrowY);
        window.draw(zone);
        window.draw(textArea);
        window.draw(btn);
        window.draw(inputText);
        window.draw(btnText);
        window.draw(moreGraphBtn);
        window.draw(moreGraph);
        window.draw(graph);
        window.display();
    }
    return 0;
}