#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib> 
#include <ctime>  
#include "gamedata.h"
void runOPI(sf::RenderWindow& window, GameData& data);
void runKAR(sf::RenderWindow& window, GameData& data);
void runALOWS(sf::RenderWindow& window, GameData& data);
void runOAIP(sf::RenderWindow& window, GameData& data);
void runLINAL(sf::RenderWindow& window, GameData& data);
void runLINAL();