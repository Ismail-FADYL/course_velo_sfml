#ifndef MENU_H
#define MENU_H
#include <SFML/Graphics.hpp>  

class Menu  
{  
private:  
   sf::Font &font;  
   sf::Texture backgroundTexture;  
   sf::Sprite background;  
   sf::Text titleText;  
   std::vector<sf::Text> menuOptions;  
   int selectedOptionIndex;  
public:
	Menu(float width, float height, sf::Font& font);
	void draw(sf::RenderWindow& window);
	void moveUp();
	void moveDown();
	int getSelectedOption() const;
};

#endif