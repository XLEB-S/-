#pragma once
struct GameData {
	int ClickCounterAlows = 0;
    int ClickCounterOPI = 0;
    int ClickCounterKAR = 0;
    int ClickCounterOAIP = 0;
};
struct FloatingText {
    sf::Text text;
    float lifetime = 1.0f;
};
