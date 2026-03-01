#include "Card.h"
#include <string>
#include <iostream>

Card::Card(sf::Vector2f position, int id)
    : id(id), revealed(false)
{
    // Zdjecia
    std::string frontPath = "assets/" + std::to_string(id) + ".png";
    std::string backPath = "assets/back.png";
    
	// Wczytanie tekstur
    if (!frontTexture.loadFromFile(frontPath))
        std::cout << "Nie zaladowano front: " << frontPath << std::endl;

    if (!backTexture.loadFromFile(backPath))
        std::cout << "Nie zaladowano back.png" << std::endl;

    // Stały rozmiar karty
    const float targetWidth = 100.f;
    const float targetHeight = 150.f;

	// Ustawienie tekstury i skali
    sprite.setTexture(backTexture);
    updateScale();

    // Pozycja to środek karty
    sprite.setPosition(position);
}

void Card::draw(sf::RenderWindow& window){
    window.draw(sprite);
}

void Card::reveal(){
    revealed = true;
    sprite.setTexture(frontTexture, true);
    updateScale();
}

void Card::hide(){
    revealed = false;
    sprite.setTexture(backTexture, true);
    updateScale();
}

bool Card::contains(sf::Vector2f point){
    return sprite.getGlobalBounds().contains(point);
}

bool Card::isRevealed() const{
    return revealed;
}

int Card::getId() const{
    return id;
}

// Skalowanie karty do stałego rozmiaru
void Card::updateScale(){
    if (!sprite.getTexture())
        return;

    const float targetWidth = 100.f;
    const float targetHeight = 150.f;
    
	// Pobranie rozmiaru tekstury
    sf::Vector2u size = sprite.getTexture()->getSize();

    if (size.x == 0 || size.y == 0)
        return;

	// Obliczenie współczynników skalowania
    float scaleX = targetWidth / size.x;
    float scaleY = targetHeight / size.y;

    float uniformScale = std::min(scaleX, scaleY);

	// Ustawienie skali
    sprite.setScale(uniformScale, uniformScale);

    sprite.setOrigin(
        size.x / 2.f,
        size.y / 2.f
    );
}