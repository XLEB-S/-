#include "moduls.h"

int main() {

	GameData data;

	sf::RenderWindow window(sf::VideoMode(1000, 800), L"Свет Уладзіміра Караткевіча");
	window.setFramerateLimit(60);

	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	// Цветовая палитра
	sf::Color bgColor(24, 18, 16);
	sf::Color btnColor(92, 28, 34);
	sf::Color outlineNormal(184, 138, 68);
	sf::Color outlineHover(245, 200, 100);
	sf::Color outlineSolved(70, 185, 135); // Зелёная рамка для пройденных произведений
	sf::Color textColor(245, 228, 195);

	// Заголовок меню
	sf::Text txtTitle(L"УЛАДЗІМІР КАРАТКЕВІЧ", font, 44);
	txtTitle.setStyle(sf::Text::Bold);
	txtTitle.setPosition(500.f - txtTitle.getGlobalBounds().width / 2.f, 55.f);
	txtTitle.setFillColor(outlineHover);

	sf::Text txtSubtitle(L"Абярыце твор для падарожжа", font, 20);
	txtSubtitle.setPosition(500.f - txtSubtitle.getGlobalBounds().width / 2.f, 118.f);
	txtSubtitle.setFillColor(textColor);

	sf::RectangleShape divider(sf::Vector2f(580.f, 2.f));
	divider.setPosition(500.f - divider.getGlobalBounds().width / 2.f, 160.f);
	divider.setFillColor(outlineNormal);

	// Параметры кнопок
	float btnWidth = 580.f;
	float btnHeight = 68.f;
	float btnX = 500.f - btnWidth / 2.f;

	sf::RectangleShape btnStakh(sf::Vector2f(btnWidth, btnHeight));
	btnStakh.setPosition(btnX, 195.f);
	btnStakh.setFillColor(btnColor);
	btnStakh.setOutlineThickness(3.f);

	sf::RectangleShape btnZamak(sf::Vector2f(btnWidth, btnHeight));
	btnZamak.setPosition(btnX, 285.f);
	btnZamak.setFillColor(btnColor);
	btnZamak.setOutlineThickness(3.f);

	sf::RectangleShape btnKalasy(sf::Vector2f(btnWidth, btnHeight));
	btnKalasy.setPosition(btnX, 375.f);
	btnKalasy.setFillColor(btnColor);
	btnKalasy.setOutlineThickness(3.f);

	sf::RectangleShape btnLaddzya(sf::Vector2f(btnWidth, btnHeight));
	btnLaddzya.setPosition(btnX, 465.f);
	btnLaddzya.setFillColor(btnColor);
	btnLaddzya.setOutlineThickness(3.f);

	sf::RectangleShape btnGarodnya(sf::Vector2f(btnWidth, btnHeight));
	btnGarodnya.setPosition(btnX, 555.f);
	btnGarodnya.setFillColor(btnColor);
	btnGarodnya.setOutlineThickness(3.f);

	// Тексты кнопок
	sf::Text txtStakh(L"«Дзікае паляванне караля Стаха»", font, 23);
	txtStakh.setPosition(500.f - txtStakh.getGlobalBounds().width / 2.f, 214.f);
	txtStakh.setFillColor(textColor);

	sf::Text txtZamak(L"«Чорны замак Альшанскі»", font, 23);
	txtZamak.setPosition(500.f - txtZamak.getGlobalBounds().width / 2.f, 304.f);
	txtZamak.setFillColor(textColor);

	sf::Text txtKalasy(L"«Каласы пад сярпом тваім»", font, 23);
	txtKalasy.setPosition(500.f - txtKalasy.getGlobalBounds().width / 2.f, 394.f);
	txtKalasy.setFillColor(textColor);

	sf::Text txtLaddzya(L"«Ладдзя Роспачы»", font, 23);
	txtLaddzya.setPosition(500.f - txtLaddzya.getGlobalBounds().width / 2.f, 484.f);
	txtLaddzya.setFillColor(textColor);

	sf::Text txtGarodnya(L"«Хрыстос прызямліўся ў Гародні»", font, 23);
	txtGarodnya.setPosition(500.f - txtGarodnya.getGlobalBounds().width / 2.f, 574.f);
	txtGarodnya.setFillColor(textColor);

	sf::Text txtHint(L"Націсніце ESC унутры модуля, каб вярнуцца ў меню", font, 16);
	txtHint.setPosition(500.f - txtHint.getGlobalBounds().width / 2.f, 680.f);
	txtHint.setFillColor(outlineNormal);

	while (window.isOpen()) {
		sf::Event event;
		sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				if (btnStakh.getGlobalBounds().contains(cursorPosition)) {
					runDzikayePalyavanne(window, data);
				}
				if (btnZamak.getGlobalBounds().contains(cursorPosition)) {
					runChornyZamak(window, data);
				}
				if (btnKalasy.getGlobalBounds().contains(cursorPosition)) {
					runKalasy(window, data);
				}
				if (btnLaddzya.getGlobalBounds().contains(cursorPosition)) {
					runLaddzyaRospachy(window, data);
				}
				if (btnGarodnya.getGlobalBounds().contains(cursorPosition)) {
					runKhrystosGarodnya(window, data);
				}
			}
		}

		// Подсветка рамок (наведение / пройдено / обычное состояние)
		btnStakh.setOutlineColor(btnStakh.getGlobalBounds().contains(cursorPosition) ? outlineHover : (data.stakhSolved ? outlineSolved : outlineNormal));
		btnZamak.setOutlineColor(btnZamak.getGlobalBounds().contains(cursorPosition) ? outlineHover : (data.zamakSolved ? outlineSolved : outlineNormal));
		btnKalasy.setOutlineColor(btnKalasy.getGlobalBounds().contains(cursorPosition) ? outlineHover : (data.kalasySolved ? outlineSolved : outlineNormal));
		btnLaddzya.setOutlineColor(btnLaddzya.getGlobalBounds().contains(cursorPosition) ? outlineHover : (data.laddzyaSolved ? outlineSolved : outlineNormal));
		btnGarodnya.setOutlineColor(btnGarodnya.getGlobalBounds().contains(cursorPosition) ? outlineHover : (data.garodnyaSolved ? outlineSolved : outlineNormal));

		window.clear(bgColor);
		window.draw(txtTitle);
		window.draw(txtSubtitle);
		window.draw(divider);

		window.draw(btnStakh);
		window.draw(txtStakh);
		window.draw(btnZamak);
		window.draw(txtZamak);
		window.draw(btnKalasy);
		window.draw(txtKalasy);
		window.draw(btnLaddzya);
		window.draw(txtLaddzya);
		window.draw(btnGarodnya);
		window.draw(txtGarodnya);

		window.draw(txtHint);
		window.display();
	}
	return 0;
}