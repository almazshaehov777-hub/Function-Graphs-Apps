#include "pch.h"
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
    bool isGraphValidG = false;
    bool isGraphValidK = false;
    bool isF = false;
    bool isG = false;
    bool isK = false;
    int createBtnYPos = 330;
    int moreGraphBtnYPos = 180;
    int frameCounter = 0;
    int animationSpeed = 5;
    int pointsDrawn = 0;
    int count = 0;

    Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(24);
    inputText.setFillColor(Color::White);
    inputText.setPosition(WINDOW_SIZE + 210, 110);
    std::string inputString = "1";
    inputText.setString(inputString);

    Text inputTextG;
    inputTextG.setFont(font);
    inputTextG.setCharacterSize(24);
    inputTextG.setFillColor(Color::White);
    inputTextG.setPosition(WINDOW_SIZE + 210, 180);
    std::string inputStringG = "1";
    inputTextG.setString(inputStringG);

    Text inputTextK;
    inputTextK.setFont(font);
    inputTextK.setCharacterSize(24);
    inputTextK.setFillColor(Color::White);
    inputTextK.setPosition(WINDOW_SIZE + 210, 250);
    std::string inputStringK = "1";
    inputTextK.setString(inputStringK);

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

    RectangleShape textAreaG(Vector2f(400.0f, 50.0f));
    textAreaG.setFillColor(Color(115, 115, 115));
    textAreaG.setPosition(WINDOW_SIZE + 200, 170);
    textAreaG.setOutlineThickness(3.0f);
    textAreaG.setOutlineColor(Color(186, 186, 186));

    RectangleShape textAreaK(Vector2f(400.0f, 50.0f));
    textAreaK.setFillColor(Color(115, 115, 115));
    textAreaK.setPosition(WINDOW_SIZE + 200, 240);
    textAreaK.setOutlineThickness(3.0f);
    textAreaK.setOutlineColor(Color(186, 186, 186));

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
    
    //--------Для f(x)--------
    expression<double> exprF;
    exprF.register_symbol_table(symbol_table);

    parser<double> parserF;

    //--------Для g(x)--------
    expression<double> exprG;
    exprG.register_symbol_table(symbol_table);

    parser<double> parserG;

    //--------Для k(x)--------
    expression<double> exprK;
    exprK.register_symbol_table(symbol_table);

    parser<double> parserK;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8) {
                    if (!inputString.empty() && isF) {
                        inputString.pop_back();
                    }
                    else if (!inputStringG.empty() && isG) {
                        inputStringG.pop_back();
                    }
                else if (!inputStringK.empty() && isK) {
                        inputStringK.pop_back();
                    }
                }
                else if (event.text.unicode < 128 && event.text.unicode > 31 && isF) {
                    inputString += static_cast<char>(event.text.unicode);
                }
                else if (event.text.unicode < 128 && event.text.unicode > 31 && isG) {
                    inputStringG += static_cast<char>(event.text.unicode);
                }
                else if (event.text.unicode < 128 && event.text.unicode > 31 && isK) {
                    inputStringK += static_cast<char>(event.text.unicode);
                }
                inputText.setString(inputString);
                inputTextG.setString(inputStringG);
                inputTextK.setString(inputStringK);
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mouseX = event.mouseButton.x;
                    float mouseY = event.mouseButton.y;

                    if (btn.getGlobalBounds().contains(mouseX, mouseY)) {
                        //Парсер f(x)
                        if (parserF.compile(inputString, exprF)) {
                            isGraphValid = true;
                            pointsDrawn = 0;
                            frameCounter = 0;
                            std::cout << "График f(x) построен: " << inputString << std::endl;
                        }
                        else {
                            isGraphValid = false;
                            std::cout << "Ошибка в графике f(x): " << inputString << std::endl;
                        }
                        //Парсер g(x)
                        if (parserG.compile(inputStringG, exprG)) {
                            isGraphValidG = true;
                            std::cout << "График g(x) построен: " << inputStringG << std::endl;
                        }
                        else {
                            isGraphValidG = false;
                            std::cout << "Ошибка в графике g(x): " << inputStringG << std::endl;
                        }
                        //Парсер k(x)
                        if (parserK.compile(inputStringK, exprK)) {
                            isGraphValidK = true;
                            std::cout << "График k(x) построен: " << inputStringK << std::endl;
                        }
                        else {
                            isGraphValidK = false;
                            std::cout << "Ошибка в графике k(x): " << inputStringK << std::endl;
                        }
                    }
                    else if(moreGraphBtn.getGlobalBounds().contains(mouseX, mouseY) && count < 2){
                        createBtnYPos += 70;
                        moreGraphBtnYPos += 70;
                        btn.setPosition(WINDOW_SIZE + 275, createBtnYPos);
                        moreGraphBtn.setPosition(WINDOW_SIZE + 200, moreGraphBtnYPos);

                        textRect = btnText.getLocalBounds();
                        btnText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
                        btnText.setPosition(WINDOW_SIZE + 275 + 125, createBtnYPos + 17.5f);

                        moreGraphRect = moreGraph.getLocalBounds();
                        moreGraph.setOrigin(moreGraphRect.left + moreGraphRect.width / 2.0f, moreGraphRect.top + moreGraphRect.height / 2.0f);
                        moreGraph.setPosition(WINDOW_SIZE + 235, moreGraphBtnYPos + 35);

                        ++count;
                    }
                    else if (textArea.getGlobalBounds().contains(mouseX, mouseY)) {
                        isF = true;
                        isG = false;
                        isK = false;
                    }
                    else if (textAreaG.getGlobalBounds().contains(mouseX, mouseY)) {
                        isF = false;
                        isG = true;
                        isK = false;
                    }
                    else if (textAreaK.getGlobalBounds().contains(mouseX, mouseY)) {
                        isF = false;
                        isG = false;
                        isK = true;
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

        //Анимация графика
        ++frameCounter;
        if (frameCounter >= animationSpeed) {
            frameCounter = 0;
            if (pointsDrawn < 2000) {
                pointsDrawn += 10;
            }
        }

        //Парсер. График
        VertexArray graph(LineStrip);
        VertexArray graphG(LineStrip);
        VertexArray graphK(LineStrip);
        int currentPoint = 0;
        for (double i = -10; i < 10; i += 0.01) {
            if (currentPoint >= pointsDrawn) break;

            x = i;

            double px = i * SCALE + WINDOW_SIZE_2;

            //Отрисовка f(x)
            if (isGraphValid) {
                double yF = exprF.value() * SCALE;
                double pyF = WINDOW_SIZE_2 - yF;
                graph.append(Vertex(Vector2f(px, pyF), Color::Red));
            }

            //Отрисовка g(x)
            if (isGraphValidG) {
                double yG = exprG.value() * SCALE;
                double pyG = WINDOW_SIZE_2 - yG;
                graphG.append(Vertex(Vector2f(px, pyG), Color::Blue));
            }

            //Отрисовка k(x)
            if (isGraphValidK) {
                double yK = exprK.value() * SCALE;
                double pyK = WINDOW_SIZE_2 - yK;
                graphK.append(Vertex(Vector2f(px, pyK), Color::Green));
            }

            ++currentPoint;
        }
//--------------------------------------------------Отображение-----------------------------------------------------------------------
        window.draw(axisX);
        window.draw(axisY);
        window.draw(arrowX);
        window.draw(arrowY);
        window.draw(zone);
        if (count == 0) {
            window.draw(textArea);
            window.draw(inputText);
            window.draw(graph);
        }
        else if (count == 1) {
            window.draw(textArea);
            window.draw(textAreaG);
            window.draw(inputText);
            window.draw(inputTextG);
            window.draw(graph);
            window.draw(graphG);
        }
        else {
            window.draw(textArea);
            window.draw(textAreaG);
            window.draw(textAreaK);
            window.draw(inputText);
            window.draw(inputTextG);
            window.draw(inputTextK);
            window.draw(graph);
            window.draw(graphG);
            window.draw(graphK);
        }
        window.draw(btn);
        window.draw(btnText);
        window.draw(moreGraphBtn);
        window.draw(moreGraph);
        window.display();
    }
    return 0;
}