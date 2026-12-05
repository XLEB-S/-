#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

struct GameData {
	bool stakhSolved = false;    // Дзікае паляванне караля Стаха
	bool zamakSolved = false;    // Чорны замак Альшанскі
	bool kalasySolved = false;   // Каласы пад сярпом тваім
	bool laddzyaSolved = false;  // Ладдзя Роспачы
	bool garodnyaSolved = false; // Хрыстос прызямліўся ў Гародні
};

struct StoryScene {
	std::string imageFile;
	std::wstring title;
	std::wstring storyText;
	sf::FloatRect targetZone;
};

inline void runStoryEngine(
	sf::RenderWindow& window,
	const std::wstring& headerTitle,
	const std::vector<StoryScene>& scenes,
	const std::wstring& finalTitle,
	const std::wstring& finalStory,
	bool& isSolvedFlag,
	const std::string& finalImageFile
) {
	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	sf::Color bgColor(24, 18, 16);
	sf::Color frameBgColor(42, 32, 28);
	sf::Color outlineNormal(184, 138, 68);
	sf::Color outlineHover(245, 200, 100);
	sf::Color textColor(245, 228, 195);

	int currentScene = 0;

	std::vector<sf::Texture> textures(scenes.size());
	std::vector<bool> hasTexture(scenes.size(), false);
	for (size_t i = 0; i < scenes.size(); ++i) {
		if (!scenes[i].imageFile.empty() && textures[i].loadFromFile(scenes[i].imageFile)) {
			hasTexture[i] = true;
		}
	}

	sf::Texture finalTexture;
	bool hasFinalTexture = (!finalImageFile.empty() && finalTexture.loadFromFile(finalImageFile));

	sf::Sprite photoSprite;
	photoSprite.setPosition(120.f, 120.f);

	sf::Text txtHeader(headerTitle, font, 32);
	txtHeader.setStyle(sf::Text::Bold);
	txtHeader.setPosition(500.f - txtHeader.getGlobalBounds().width / 2.f, 25.f);
	txtHeader.setFillColor(outlineHover);

	sf::Text txtSceneTitle(L"", font, 20);
	txtSceneTitle.setFillColor(textColor);

	sf::RectangleShape photoFrame(sf::Vector2f(760.f, 400.f));
	photoFrame.setPosition(120.f, 120.f);
	photoFrame.setFillColor(frameBgColor);
	photoFrame.setOutlineThickness(3.f);
	photoFrame.setOutlineColor(outlineNormal);

	sf::RectangleShape clickZoneBox;
	clickZoneBox.setOutlineThickness(2.f);

	sf::Text txtStory(L"", font, 17);
	txtStory.setFillColor(textColor);

	sf::Text txtControls(L"", font, 15);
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
				if (!isSolvedFlag && scenes[currentScene].targetZone.contains(cursorPos)) {
					if (currentScene < static_cast<int>(scenes.size()) - 1) {
						currentScene++;
					}
					else {
						isSolvedFlag = true;
					}
				}
			}
		}

		// Вывод текущих координат курсора внизу для точной настройки
		std::wstring debugCoords = L"Курсор: X = " + std::to_wstring(static_cast<int>(cursorPos.x))
			+ L", Y = " + std::to_wstring(static_cast<int>(cursorPos.y))
			+ L"  |  ESC — выхад у меню";
		txtControls.setString(debugCoords);
		txtControls.setPosition(500.f - txtControls.getGlobalBounds().width / 2.f, 745.f);

		window.clear(bgColor);
		window.draw(txtHeader);
		window.draw(photoFrame);

		if (!isSolvedFlag) {
			txtSceneTitle.setString(scenes[currentScene].title);
			txtSceneTitle.setPosition(500.f - txtSceneTitle.getGlobalBounds().width / 2.f, 80.f);
			window.draw(txtSceneTitle);

			if (hasTexture[currentScene]) {
				photoSprite.setTexture(textures[currentScene], true);
				sf::Vector2u texSize = textures[currentScene].getSize();
				photoSprite.setScale(760.f / texSize.x, 400.f / texSize.y);
				window.draw(photoSprite);
			}

			clickZoneBox.setPosition(scenes[currentScene].targetZone.left, scenes[currentScene].targetZone.top);
			clickZoneBox.setSize(sf::Vector2f(scenes[currentScene].targetZone.width, scenes[currentScene].targetZone.height));

			if (scenes[currentScene].targetZone.contains(cursorPos)) {
				clickZoneBox.setOutlineColor(outlineHover);
				clickZoneBox.setFillColor(sf::Color(245, 200, 100, 70));
			}
			else {
				clickZoneBox.setOutlineColor(sf::Color(245, 200, 100, 140));
				clickZoneBox.setFillColor(sf::Color(245, 200, 100, 25));
			}
			window.draw(clickZoneBox);

			txtStory.setString(scenes[currentScene].storyText);
			txtStory.setPosition(500.f - txtStory.getGlobalBounds().width / 2.f, 555.f);
			window.draw(txtStory);
		}
		else {
			txtSceneTitle.setString(finalTitle);
			txtSceneTitle.setPosition(500.f - txtSceneTitle.getGlobalBounds().width / 2.f, 80.f);
			window.draw(txtSceneTitle);

			if (hasFinalTexture) {
				photoSprite.setTexture(finalTexture, true);
				sf::Vector2u texSize = finalTexture.getSize();
				photoSprite.setScale(760.f / texSize.x, 400.f / texSize.y);
				window.draw(photoSprite);
			}

			txtStory.setString(finalStory);
			txtStory.setPosition(500.f - txtStory.getGlobalBounds().width / 2.f, 555.f);
			window.draw(txtStory);
		}

		window.draw(txtControls);
		window.display();
	}
}

void runDzikayePalyavanne(sf::RenderWindow& window, GameData& data);
void runChornyZamak(sf::RenderWindow& window, GameData& data);
void runKalasy(sf::RenderWindow& window, GameData& data);
void runLaddzyaRospachy(sf::RenderWindow& window, GameData& data);
void runKhrystosGarodnya(sf::RenderWindow& window, GameData& data);