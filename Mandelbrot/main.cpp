#include <SFML/Graphics.hpp>
#include <iostream>
#include "ComplexPlane.h"

using namespace sf;
using namespace std;

int main()
{
    //get desktop resolution
    unsigned int width = VideoMode::getDesktopMode().width / 2;
    unsigned int height = VideoMode::getDesktopMode().height / 2;

    //create window
    RenderWindow window(VideoMode(width, height), "Mandelbrot Set");
    window.setFramerateLimit(30);

    //create complex plane
    ComplexPlane plane(width, height);

    //load the font
    Font font;

    if (!font.loadFromFile("/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf"))
    {
        cerr << "Could not load font!" << endl;
        return -1;
    }

    //set up text
    Text text;
    text.setFont(font);
    text.setCharacterSize(18);
    text.setFillColor(Color::White);
    text.setPosition(10.0f, 10.0f);

    while (window.isOpen())
    {
        Event event;

        //handle events
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            //mouse clicks
            if (event.type == Event::MouseButtonPressed)
            {
                Vector2i mousePixel = Mouse::getPosition(window);

                if (event.mouseButton.button == Mouse::Left)
                {
                    plane.zoomIn();
                }
                else if (event.mouseButton.button == Mouse::Right)
                {
                    plane.zoomOut();
                }

                plane.setCenter(mousePixel);
            }

            //track mouse movement
            if (event.type == Event::MouseMoved)
            {
                plane.setMouseLocation(
                    { event.mouseMove.x, event.mouseMove.y }
                );
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        plane.updateRender();
        plane.loadText(text);

        window.clear();
        window.draw(plane);
        window.draw(text);
        window.display();
    }

    return 0;
}
