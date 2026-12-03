#include "moduls.h"
#include <vector>
#include <string>

struct StoryScene {
	std::wstring title;        // Заголовок сцены
	std::wstring photoStub;    // Описание того, что должно быть на фото (заглушка)
	std::wstring storyText;    // Текст рассказа и подсказка, что искать
	sf::FloatRect targetZone;  // Область на экране, куда нужно нажать (x, y, ширина, высота)
};

void runOPI(sf::RenderWindow& window, GameData& data) {
	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	// Палитра в стиле меню
	sf::Color bgColor(24, 18, 16);
	sf::Color frameBgColor(42, 32, 28);
	sf::Color outlineNormal(184, 138, 68);
	sf::Color outlineHover(245, 200, 100);
	sf::Color textColor(245, 228, 195);

	// 5 сцен рассказа с тайной БелАЗа (координаты зон рассчитаны внутри рамки фото: X от 120 до 880, Y от 120 до 520)
	std::vector<StoryScene> scenes = {
		{
			L"Фота 1/5: Начны кар'ер ля Жодзіна",
			L"[ ЗАГЛУШКА ФОТА №1: Велізарны БелАЗ у тумане ля абрыву ]",
			L"Гіганцкі БелАЗ-75710 заглох сярод ночы. Націсніце на ПЯРЭДНЯЕ КОЛА, дзе бачныя дзіўныя сляды.",
			sf::FloatRect(180.f, 340.f, 200.f, 160.f) // Левый нижний угол фото (колесо)
		},
		{
			L"Фота 2/5: Сляды на мокрай гліне",
			L"[ ЗАГЛУШКА ФОТА №2: Глыбокія адбіткі капытоў побач з пратэктарам ]",
			L"Побач з колам — сляды конніцы, нібы з легенды пра караля Стаха. Праверце РАЗБІТУЮ ФАРУ справа.",
			sf::FloatRect(680.f, 250.f, 160.f, 130.f) // Правая часть фото (фара)
		},
		{
			L"Фота 3/5: Пустая кабіна гіганта",
			L"[ ЗАГЛУШКА ФОТА №3: Прыборная панэль і адчыненыя дзверы кабіны ]",
			L"Кіроўца знік, але рухавік яшчэ цёплы. Націсніце на ПРЫБОРНУЮ ПАНЭЛЬ, там нешта блішчыць.",
			sf::FloatRect(410.f, 220.f, 180.f, 120.f) // Центр фото (приборная панель)
		},
		{
			L"Фота 4/5: Старажытны медальён",
			L"[ ЗАГЛУШКА ФОТА №4: Медальён з гербам і старая карта кар'ера ]",
			L"На сядзенні ляжыць медальён з выявай вершніка. Націсніце на КАРТУ КАР'ЕРА ў верхнім правым куце.",
			sf::FloatRect(660.f, 140.f, 190.f, 140.f) // Верхний правый угол фото (карта)
		},
		{
			L"Фота 5/5: Засыпаная штольня",
			L"[ ЗАГЛУШКА ФОТА №5: Стары ўваход у падзямелле ў сцяне кар'ера ]",
			L"Карта прывяла да старога ходу пад зямлёй. Націсніце на ЦЁМНЫ ПРАЁМ ШТОЛЬНІ, каб раскрыць тайну!",
			sf::FloatRect(420.f, 170.f, 170.f, 260.f) // Центр-верх фото (вход в штольню)
		}
	};

	int currentScene = 0;
	bool mysterySolved = false;

	// --- БЛОК ДЛЯ БУДУЩИХ РЕАЛЬНЫХ ФОТО ---
	// Когда появятся картинки belaz1.png ... belaz5.png, раскомментируйте код ниже:
	/*
	sf::Texture textures[5];
	textures[0].loadFromFile("belaz1.png");
	textures[1].loadFromFile("belaz2.png");
	textures[2].loadFromFile("belaz3.png");
	textures[3].loadFromFile("belaz4.png");
	textures[4].loadFromFile("belaz5.png");
	sf::Sprite photoSprite;
	photoSprite.setPosition(120.f, 120.f);
	*/

	// Заголовок модуля
	sf::Text txtHeader(L"ТАЙНА БЕЛАЗА-ПРЫВІДА", font, 34);
	txtHeader.setStyle(sf::Text::Bold);
	txtHeader.setPosition(500.f - txtHeader.getGlobalBounds().width / 2.f, 25.f);
	txtHeader.setFillColor(outlineHover);

	// Номер и название текущего фото
	sf::Text txtSceneTitle(L"", font, 20);
	txtSceneTitle.setFillColor(textColor);

	// Рамка под фотографию (760 x 400)
	sf::RectangleShape photoFrame(sf::Vector2f(760.f, 400.f));
	photoFrame.setPosition(120.f, 120.f);
	photoFrame.setFillColor(frameBgColor);
	photoFrame.setOutlineThickness(3.f);
	photoFrame.setOutlineColor(outlineNormal);

	// Текст внутри заглушки фото
	sf::Text txtPhotoStub(L"", font, 19);
	txtPhotoStub.setFillColor(outlineNormal);

	// Подсветка активной области (помогает игроку понять, куда нажимать)
	sf::RectangleShape clickZoneBox;
	clickZoneBox.setFillColor(sf::Color(245, 200, 100, 35)); // Лёгкая полупрозрачная заливка
	clickZoneBox.setOutlineThickness(2.f);
	clickZoneBox.setOutlineColor(sf::Color(245, 200, 100, 120));

	// Текст рассказа внизу экрана
	sf::Text txtStory(L"", font, 18);
	txtStory.setFillColor(textColor);

	// Подсказка управления
	sf::Text txtControls(L"Шукайце актыўную вобласць на фота мышшу  |  ESC — выхад у меню", font, 15);
	txtControls.setPosition(500.f - txtControls.getGlobalBounds().width / 2.f, 745.f);
	txtControls.setFillColor(outlineNormal);

	while (window.isOpen()) {
		sf::Event event;
		sf::Vector2f cursorPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				window.close();
				return;
			}
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
				return;
			}
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				if (!mysterySolved) {
					// Проверяем, попал ли игрок в нужную область текущего фото
					if (scenes[currentScene].targetZone.contains(cursorPos)) {
						data.ClickCounterOPI += 20; // Начисляем прогресс в общие данные игры
						if (currentScene < 4) {
							currentScene++;
						}
						else {
							mysterySolved = true;
						}
					}
				}
			}
		}

		// Обновляем тексты под текущую сцену
		if (!mysterySolved) {
			txtSceneTitle.setString(scenes[currentScene].title);
			txtSceneTitle.setPosition(500.f - txtSceneTitle.getGlobalBounds().width / 2.f, 80.f);

			txtPhotoStub.setString(scenes[currentScene].photoStub);
			txtPhotoStub.setPosition(500.f - txtPhotoStub.getGlobalBounds().width / 2.f, 305.f);

			txtStory.setString(scenes[currentScene].storyText);
			txtStory.setPosition(500.f - txtStory.getGlobalBounds().width / 2.f, 555.f);

			clickZoneBox.setPosition(scenes[currentScene].targetZone.left, scenes[currentScene].targetZone.top);
			clickZoneBox.setSize(sf::Vector2f(scenes[currentScene].targetZone.width, scenes[currentScene].targetZone.height));

			// При наведении на нужную область рамка становится ярче
			if (scenes[currentScene].targetZone.contains(cursorPos)) {
				clickZoneBox.setOutlineColor(outlineHover);
				clickZoneBox.setFillColor(sf::Color(245, 200, 100, 70));
			}
			else {
				clickZoneBox.setOutlineColor(sf::Color(245, 200, 100, 90));
				clickZoneBox.setFillColor(sf::Color(245, 200, 100, 20));
			}
		}
		else {
			txtSceneTitle.setString(L"ТАЙНА РАЗГАДАНА! (5/5 фота пройдзена)");
			txtSceneTitle.setPosition(500.f - txtSceneTitle.getGlobalBounds().width / 2.f, 80.f);

			txtPhotoStub.setString(L"[ ФІНАЛ: БелАЗ выехаў са старой штольні цэлым! ]");
			txtPhotoStub.setPosition(500.f - txtPhotoStub.getGlobalBounds().width / 2.f, 305.f);

			txtStory.setString(L"Пад кар'ерам знайшлі забытыя сутарэнні старога замка.\nКіроўца выратаваны, а легенда пра прывідаў засталася толькі ў кнігах.\nНацісніце ESC, каб вярнуцца ў галоўнае меню.");
			txtStory.setPosition(500.f - txtStory.getGlobalBounds().width / 2.f, 545.f);
		}

		// Отрисовка
		window.clear(bgColor);
		window.draw(txtHeader);
		window.draw(txtSceneTitle);

		window.draw(photoFrame);

		// Если раскомментируете текстуры выше, раскомментируйте и эти 2 строки для вывода реальных фото:
		// photoSprite.setTexture(textures[currentScene]);
		// window.draw(photoSprite);

		window.draw(txtPhotoStub);

		if (!mysterySolved) {
			window.draw(clickZoneBox);
		}

		window.draw(txtStory);
		window.draw(txtControls);

		window.display();
	}
}