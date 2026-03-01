#pragma once
#include <SFML/Graphics.hpp>

class Card
{
private:
	// Właściwości karty
    sf::Sprite sprite;
    sf::Texture frontTexture;
    sf::Texture backTexture;

    bool revealed;
    int id;
	void updateScale();

public:
	// Konstruktor karty
    Card(sf::Vector2f position, int id);

	// "Metody" karty
    void draw(sf::RenderWindow& window);
    void reveal();
    void hide();
    bool contains(sf::Vector2f point);
    bool isRevealed() const;
    int getId() const;
};