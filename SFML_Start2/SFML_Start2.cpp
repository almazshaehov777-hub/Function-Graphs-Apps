#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <vector>
#include <locale>

using namespace sf;

int main() {
    setlocale(LC_ALL, "ru");
    Font font;
    if (!font.loadFromFile("arialmt.ttf")) {
        return -1;
    }
    const int WINDOW_SIZE = 1000;
    const float WINDOW_SIZE_2 = WINDOW_SIZE / 2.0f;
    const double maxGrid = 10.0;
    const double minGrid = -10.0;
    const float SCALE = 40.0f;
    const int startXY = 100;
    const int endXY = 925;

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

    RectangleShape textArea(Vector2f(400.0f, 50.0f));
    textArea.setFillColor(Color(115, 115, 115));
    textArea.setPosition(WINDOW_SIZE + 200, 100);
    textArea.setOutlineThickness(3.0f);
    textArea.setOutlineColor(Color(186, 186, 186));

    RectangleShape btn(Vector2f(250.0f, 35.0f));
    btn.setFillColor(Color(191, 191, 191));
    btn.setPosition(WINDOW_SIZE + 275, 250);
    btn.setOutlineThickness(2.0f);
    btn.setOutlineColor(Color(59, 59, 59));

    FloatRect textRect = btnText.getLocalBounds();
    btnText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    btnText.setPosition(WINDOW_SIZE + 275 + 125, 250 + 17.5f);

    RenderWindow window(sf::VideoMode(1800, WINDOW_SIZE), "SFML");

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
                        std::cout << "Кнопка нажата! Введено: " << inputString << std::endl;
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

        //График
        VertexArray graph(LineStrip);
        for (double i = minGrid; i <= maxGrid; i += 0.001) {
            if (inputString == "1") {
                double y = (i) * SCALE;
                double x = i * SCALE;
                graph.append(Vertex(Vector2f(x + WINDOW_SIZE_2, WINDOW_SIZE_2 - y), Color::Red));
            }
            else if(inputString == "2"){
                double y = (pow(i, 2))*SCALE;
                double x = i * SCALE;
                graph.append(Vertex(Vector2f(x + WINDOW_SIZE_2, WINDOW_SIZE_2 - y), Color::Red));
            }
            else if (inputString == "3") {
                double y = (1/i) * SCALE;
                double x = i * SCALE;
                graph.append(Vertex(Vector2f(x + WINDOW_SIZE_2, WINDOW_SIZE_2 - y), Color::Red));
            }
            else if (inputString == "4") {
                double y = (sin(i)) * SCALE;
                double x = i * SCALE;
                graph.append(Vertex(Vector2f(x + WINDOW_SIZE_2, WINDOW_SIZE_2 - y), Color::Red));
            }
        }

        Text t;
        t.setFont(font);
        t.setCharacterSize(24);
        t.setFillColor(Color::Black);
        int posText = 350;
        for (int i = 0; i < 4; ++i) {
            if (i == 0) t.setString(L"1 - Линейная функция");
            if (i == 1) t.setString(L"2 - Парабола");
            if (i == 2) t.setString(L"3 - Гипербола");
            if (i == 3) t.setString(L"4 - Синус");
            t.setPosition(WINDOW_SIZE + 275, posText);
            window.draw(t);
            posText += 50;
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
        window.draw(graph);
        window.display();
    }
    return 0;
}