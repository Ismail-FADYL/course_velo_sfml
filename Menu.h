#include <SFML/Graphics.hpp>  

class Menu  
{  
public:  
   Menu(float width, float height);  
   ~Menu();  

   void draw(sf::RenderWindow& window);  
   void moveUp();  
   void moveDown();  
   int getSelectedOption() const;  
   void update(sf::Time deltaTime);  
   void setPosition(float x, float y);  

private:  
   sf::Font font;  
   sf::Texture backgroundTexture; // Déclaration de backgroundTexture  
   sf::Sprite background;  
   sf::Text titleText;  
   std::vector<sf::Text> menuOptions;  
   size_t selectedOptionIndex;  
   float animationOffset;  
};