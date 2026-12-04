#include "moduls.h"

int main() {

	GameData data;

	sf::RenderWindow window(sf::VideoMode(1000, 800), L"Свет Уладзіміра Караткевіча");
	window.setFramerateLimit(60);

	// Создание шрифта (Montserrat поддерживает белорусские буквы і, ў)
	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	// Цветовая палитра (тёмный пергамент, благородный бордовый, золото)
	sf::Color bgColor(24, 18, 16);
	sf::Color btnColor(92, 28, 34);
	sf::Color outlineNormal(184, 138, 68);
	sf::Color outlineHover(245, 200, 100);
	sf::Color textColor(245, 228, 195);

	// Заголовок меню
	sf::Text txtTitle(L"УЛАДЗІМІР КАРАТКЕВІЧ", font, 44);
	txtTitle.setStyle(sf::Text::Bold);
	txtTitle.setPosition(500.f - txtTitle.getGlobalBounds().width / 2.f, 55.f);
	txtTitle.setFillColor(outlineHover);

	sf::Text txtSubtitle(L"Абярыце твор для падарожжа", font, 20);
	txtSubtitle.setPosition(500.f - txtSubtitle.getGlobalBounds().width / 2.f, 118.f);
	txtSubtitle.setFillColor(textColor);

	// Декоративная разделительная линия
	sf::RectangleShape divider(sf::Vector2f(580.f, 2.f));
	divider.setPosition(500.f - divider.getGlobalBounds().width / 2.f, 160.f);
	divider.setFillColor(outlineNormal);

	// Размеры кнопок для 5 произведений
	float btnWidth = 580.f;
	float btnHeight = 68.f;
	float btnX = 500.f - btnWidth / 2.f;

	// 1. Кнопка -> модуль Дзікае паляванне караля Стаха
	sf::RectangleShape btnOPI(sf::Vector2f(btnWidth, btnHeight));
	btnOPI.setPosition(btnX, 195.f);
	btnOPI.setFillColor(btnColor);
	btnOPI.setOutlineThickness(3.f);
	btnOPI.setOutlineColor(outlineNormal);

	// 2. Кнопка -> модуль KAR
	sf::RectangleShape btnKAR(sf::Vector2f(btnWidth, btnHeight));
	btnKAR.setPosition(btnX, 285.f);
	btnKAR.setFillColor(btnColor);
	btnKAR.setOutlineThickness(3.f);
	btnKAR.setOutlineColor(outlineNormal);

	// 3. Кнопка -> модуль ALOWS
	sf::RectangleShape btnALOWS(sf::Vector2f(btnWidth, btnHeight));
	btnALOWS.setPosition(btnX, 375.f);
	btnALOWS.setFillColor(btnColor);
	btnALOWS.setOutlineThickness(3.f);
	btnALOWS.setOutlineColor(outlineNormal);

	// 4. Кнопка -> модуль OAIP
	sf::RectangleShape btnOAIP(sf::Vector2f(btnWidth, btnHeight));
	btnOAIP.setPosition(btnX, 465.f);
	btnOAIP.setFillColor(btnColor);
	btnOAIP.setOutlineThickness(3.f);
	btnOAIP.setOutlineColor(outlineNormal);

	// 5. Кнопка -> модуль LINAL (новый твор)
	sf::RectangleShape btnLINAL(sf::Vector2f(btnWidth, btnHeight));
	btnLINAL.setPosition(btnX, 555.f);
	btnLINAL.setFillColor(btnColor);
	btnLINAL.setOutlineThickness(3.f);
	btnLINAL.setOutlineColor(outlineNormal);

	// Тексты на кнопках (5 произведений)
	sf::Text txtOPI(L"«Дзікае паляванне караля Стаха»", font, 23);
	txtOPI.setPosition(500.f - txtOPI.getGlobalBounds().width / 2.f, 214.f);
	txtOPI.setFillColor(textColor);

	sf::Text txtKAR(L"«Чорны замак Альшанскі»", font, 23);
	txtKAR.setPosition(500.f - txtKAR.getGlobalBounds().width / 2.f, 304.f);
	txtKAR.setFillColor(textColor);

	sf::Text txtALOWS(L"«Каласы пад сярпом тваім»", font, 23);
	txtALOWS.setPosition(500.f - txtALOWS.getGlobalBounds().width / 2.f, 394.f);
	txtALOWS.setFillColor(textColor);

	sf::Text txtOAIP(L"«Ладдзя Роспачы»", font, 23);
	txtOAIP.setPosition(500.f - txtOAIP.getGlobalBounds().width / 2.f, 484.f);
	txtOAIP.setFillColor(textColor);

	sf::Text txtLINAL(L"«Хрыстос прызямліўся ў Гародні»", font, 23);
	txtLINAL.setPosition(500.f - txtLINAL.getGlobalBounds().width / 2.f, 574.f);
	txtLINAL.setFillColor(textColor);

	// Подсказка внизу экрана
	sf::Text txtHint(L"Націсніце ESC унутры модуля, каб вярнуцца ў меню", font, 16);
	txtHint.setPosition(500.f - txtHint.getGlobalBounds().width / 2.f, 680.f);
	txtHint.setFillColor(outlineNormal);

	// Главный цикл
	while (window.isOpen()) {
		sf::Event event;
		sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				if (btnOPI.getGlobalBounds().contains(cursorPosition)) {
					runOPI(window, data);
				}
				if (btnKAR.getGlobalBounds().contains(cursorPosition)) {
					runKAR(window, data);
				}
				if (btnALOWS.getGlobalBounds().contains(cursorPosition)) {
					runALOWS(window, data);
				}
				if (btnOAIP.getGlobalBounds().contains(cursorPosition)) {
					runOAIP(window, data);
				}
				if (btnLINAL.getGlobalBounds().contains(cursorPosition)) {
					txtSubtitle.setString(L"Раздзел у распрацоўцы...");
					txtSubtitle.setPosition(500.f - txtSubtitle.getGlobalBounds().width / 2.f, 118.f);
				}
			}
		}

		// Подсветка рамок при наведении курсора
		btnOPI.setOutlineColor(btnOPI.getGlobalBounds().contains(cursorPosition) ? outlineHover : outlineNormal);
		btnKAR.setOutlineColor(btnKAR.getGlobalBounds().contains(cursorPosition) ? outlineHover : outlineNormal);
		btnALOWS.setOutlineColor(btnALOWS.getGlobalBounds().contains(cursorPosition) ? outlineHover : outlineNormal);
		btnOAIP.setOutlineColor(btnOAIP.getGlobalBounds().contains(cursorPosition) ? outlineHover : outlineNormal);
		btnLINAL.setOutlineColor(btnLINAL.getGlobalBounds().contains(cursorPosition) ? outlineHover : outlineNormal);

		// Отрисовка элементов
		window.clear(bgColor);
		window.draw(txtTitle);
		window.draw(txtSubtitle);
		window.draw(divider);

		window.draw(btnOPI);
		window.draw(txtOPI);
		window.draw(btnKAR);
		window.draw(txtKAR);
		window.draw(btnALOWS);
		window.draw(txtALOWS);
		window.draw(btnOAIP);
		window.draw(txtOAIP);
		window.draw(btnLINAL);
		window.draw(txtLINAL);

		window.draw(txtHint);

		window.display();
	}
	return 0;
}