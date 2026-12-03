#include "moduls.h"
void runALOWS(sf::RenderWindow& window, GameData& data) {
    bool ShowQuest = false;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));


    //Создание кнопок
    float radius = 110.f;
    sf::CircleShape btnClick(radius);
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(sf::Color(28, 115, 82));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab1(sf::Vector2f(300.f, 70.f));
    btnLab1.setPosition(842.f - btnLab1.getGlobalBounds().width / 2.f, 8.f);      //  Кнопка кр 1
    btnLab1.setFillColor(sf::Color(28, 115, 82));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(842.f - btnLab2.getGlobalBounds().width / 2.f, 90.f);      //  Кнопка кр 2
    btnLab2.setFillColor(sf::Color(28, 115, 82));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(842.f - btnLab3.getGlobalBounds().width / 2.f, 172.f);      //  Кнопка кр 3
    btnLab3.setFillColor(sf::Color(28, 115, 82));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(842.f - btnLab4.getGlobalBounds().width / 2.f, 252.f);      //  Кнопка кр 4
    btnLab4.setFillColor(sf::Color(28, 115, 82));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnQuest(sf::Vector2f(320.f, 160.f));
    btnQuest.setPosition(500.f - btnQuest.getGlobalBounds().width / 2.f, 160.f);    
    btnQuest.setFillColor(sf::Color(28, 115, 82));
    btnQuest.setOutlineThickness(3.f);
    btnQuest.setOutlineColor(sf::Color(70, 185, 135));

    //Загрузка шрифтов
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");

    //Создание текста
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 140, 35));
    
    sf::Text txtLabor1(L"Контрольная работа №1 ", font, 18);                               // Текст кр 1
    txtLabor1.setPosition(845.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor2(L"Контрольная работа №2  ", font, 18);                              // Текст кр 2
    txtLabor2.setPosition(845.f - txtLabor2.getGlobalBounds().width / 2.f, 115.f);
    txtLabor2.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor3(L"Контрольная работа №3  ", font, 18);                              // Текст кр 3
    txtLabor3.setPosition(845.f - txtLabor3.getGlobalBounds().width / 2.f, 195.f);
    txtLabor3.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor4(L"Контрольная работа №4  ", font, 18);                              // Текст кр 4
    txtLabor4.setPosition(845.f - txtLabor4.getGlobalBounds().width / 2.f, 275.f);
    txtLabor4.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtCounter(L"Процент подготовленности: " + std::to_wstring(data.ClickCounterAlows) + L"%", font, 18);
    txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);
    txtCounter.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuest1(L"----Первый вопроc----", font, 20);                              
    txtQuest1.setPosition(500.f - txtQuest1.getGlobalBounds().width / 2.f, 160.f);
    txtQuest1.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuestQ(L" \t\t\t Переведите 9 в \n двоичную систему счисления", font, 18);
    txtQuestQ.setPosition(500.f - txtQuestQ.getGlobalBounds().width / 2.f, 185.f);
    txtQuestQ.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuestQ1(L"1. 1010", font, 16);
    txtQuestQ1.setPosition(500.f - txtQuestQ1.getGlobalBounds().width / 2.f, 230.f);
    txtQuestQ1.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuestQ2(L"2. 1011", font, 16);
    txtQuestQ2.setPosition(500.f - txtQuestQ2.getGlobalBounds().width / 2.f, 250.f);
    txtQuestQ2.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuestQ3(L"3. 1001", font, 16);
    txtQuestQ3.setPosition(500.f - txtQuestQ3.getGlobalBounds().width / 2.f, 270.f);
    txtQuestQ3.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtQuestQ4(L"4. 0111", font, 16);
    txtQuestQ4.setPosition(500.f - txtQuestQ4.getGlobalBounds().width / 2.f, 290.f);
    txtQuestQ4.setFillColor(sf::Color(255, 140, 35));

    std::vector<FloatingText> floatingTexts;
    sf::Clock deltaClock;
    
    //Главный цикл
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        float dt = deltaClock.restart().asSeconds();

        while (window.pollEvent(event)) { //Обработка действий пользователя
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (btnClick.getGlobalBounds().contains(cursorPosition)) {
                    if (data.ClickCounterAlows < 100) {               //  Ограничение на счетчик
                        data.ClickCounterAlows += 10;
                    }
                }
                if (btnLab1.getGlobalBounds().contains(cursorPosition)) {                                         //при наведении на кнопку
                    if (data.ClickCounterAlows == 100) {                                                           // необходимое кол-во кликов
                        ShowQuest = true;
                    }
                }
                FloatingText ft; //Всплывающий текст при нажатии на кликер
                ft.text.setFont(font);
                ft.text.setString(L"+1");
                ft.text.setCharacterSize(24);
                ft.text.setFillColor(sf::Color(255, 255, 255, 255));
                if (btnClick.getGlobalBounds().contains(cursorPosition)) {
                    float randomX = static_cast<float>(std::rand() % 61 - 30);
                    ft.text.setPosition(cursorPosition.x + randomX, cursorPosition.y - 20.f);
                    floatingTexts.push_back(ft);
                }
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                return;
            }
            if (ShowQuest) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Num3) {
                    ShowQuest = false;
                    
                    window.clear();
                }
            }
        }

        for (size_t i = 0; i < floatingTexts.size(); ) {
            floatingTexts[i].lifetime -= dt;
            if (floatingTexts[i].lifetime <= 0.f) {
                floatingTexts.erase(floatingTexts.begin() + i);
            }
            else {
                floatingTexts[i].text.move(0.f, -60.f * dt);
                sf::Color color = floatingTexts[i].text.getFillColor();
                color.a = static_cast<sf::Uint8>(255 * (floatingTexts[i].lifetime / 1.0f));
                floatingTexts[i].text.setFillColor(color);
                i++;
            }
        }
        if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
            btnLab1.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab1.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab2.getGlobalBounds().contains(cursorPosition)) {
            btnLab2.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab2.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab3.getGlobalBounds().contains(cursorPosition)) {
            btnLab3.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab3.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab4.getGlobalBounds().contains(cursorPosition)) {
            btnLab4.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab4.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnClick.getGlobalBounds().contains(cursorPosition)) {
            btnClick.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnClick.setOutlineColor(sf::Color(70, 185, 135));
        }
        // Загрузка новых элементов
        txtCounter.setString(L"Процент подготовленности: " + std::to_wstring(data.ClickCounterAlows) + L"%");

        window.clear(sf::Color(16, 26, 24));
        window.draw(btnClick);
        for (const auto& ft : floatingTexts) window.draw(ft.text);
        window.draw(btnLab1);
        window.draw(btnLab2);
        window.draw(btnLab3);
        window.draw(btnLab4);
        window.draw(txtTraining);
        window.draw(txtCounter);
        window.draw(txtLabor1);
        window.draw(txtLabor2);
        window.draw(txtLabor3);
        window.draw(txtLabor4);
        if (ShowQuest) {
            window.draw(btnQuest);
            window.draw(txtQuest1);
            window.draw(txtQuestQ);
            window.draw(txtQuestQ1);
            window.draw(txtQuestQ2);
            window.draw(txtQuestQ3);
            window.draw(txtQuestQ4);
            
        }
        window.display();
    }
}