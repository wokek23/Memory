/******************************************************************************
 * Tytuł       : Memory
 * Autor       : Wojciech Majchrzak
 * Klasa       : 3 TIP
 * Data        : 2026-02-20
 * Wersja      : 1.0
 * Opis        : Program z grą Memory, w której gracz musi znaleźć pary kart. 
 *               Po odkryciu wszystkich kart gracz wygrywa. Program 
 *               wykorzystuje bibliotekę SFML do tworzenia okna i obsługi 
 *               grafiki. 
 * Zależności  : C++17 lub nowszy
 * Kompilacja  : g++ main.cpp -o main
 * Uruchomienie: ./main
 * Kontakt     : w.majchrzak@zset.leszno.pl
 ******************************************************************************/
#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <random>
#include "Card.h"
#include <filesystem>
#include <iostream>

int main()
{
    //napis WYGRANA!
    sf::Font font;
    if (!font.loadFromFile("assets/arial.ttf"))
        std::cout << "Brak czcionki\n";

    sf::Text winText;
    winText.setFont(font);
    winText.setCharacterSize(50);
    winText.setFillColor(sf::Color::Green);
    winText.setString("WYGRANA!");
    winText.setPosition(250.f, 250.f);

	//Tworzenie okna
    sf::RenderWindow window(sf::VideoMode(800, 750), "Memory");

	// Tworzenie kart
    std::vector<Card> cards;

	// 8 par kart (16 kart)
    std::vector<int> ids = { 1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8 };
       
	// Tasowanie kart
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(ids.begin(), ids.end(), g);

	// Ustawienia pozycji kart
    const float cardWidth = 100.f;
    const float cardHeight = 150.f;

	// Początkowa pozycja pierwszej karty
    float startX = 150.f;
    float startY = 100.f;
    float spacingX = cardWidth + 20.f;
    float spacingY = cardHeight + 20.f;

    int index = 0;
    int moves = 0;

	// Tworzenie kart i ustawianie ich pozycji
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            sf::Vector2f centerPos(
                startX + col * spacingX + cardWidth / 2.f,
                startY + row * spacingY + cardHeight / 2.f
            );

            cards.emplace_back(centerPos, ids[index]);
            index++;
        }
    }

    Card* first = nullptr;
    Card* second = nullptr;

    bool waiting = false;
    bool gameWon = false;
    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

			// Obsługa kliknięć myszy
            if (event.type == sf::Event::MouseButtonPressed && !waiting)
            {
                sf::Vector2f mousePos = window.mapPixelToCoords(
                    sf::Mouse::getPosition(window)
                );
                
				// Sprawdzenie czy kliknięto na kartę
                for (auto& card : cards)
                {
                    if (card.contains(mousePos) && !card.isRevealed())
                    {
                        card.reveal();

                        if (!first)
                            first = &card;
                        else if (!second)
                            second = &card;
                    }
                }
            }
        }

        // Sprawdzenie pary
        if (first && second && !waiting)
        {
            moves++;
            waiting = true;
            clock.restart();
        }

		// Czekanie 1 sekundę, aby gracz mógł zobaczyć drugą kartę
        if (waiting && clock.getElapsedTime().asSeconds() > 1.f)
        {
            if (first->getId() != second->getId())
            {
                first->hide();
                second->hide();
            }

            first = nullptr;
            second = nullptr;
            waiting = false;
        }

        bool allRevealed = true;

		// Sprawdzenie, czy wszystkie karty są odkryte
        for (auto& card : cards)
        {
            if (!card.isRevealed())
            {
                allRevealed = false;
                break;
            }
        }

		// Renderowanie okna
        window.clear(sf::Color::Black);

        for (auto& card : cards)
            card.draw(window);

        if (allRevealed)
            window.draw(winText);
        
		// Sprawdzenie czy gracz wygrał
        if (allRevealed && !gameWon)
        {
            gameWon = true;
            std::cout << "WYGRANA! Ruchy: " << moves << std::endl;
        }

        window.display();
       
    }

    return 0;
}
