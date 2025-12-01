#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <complex>
#include "ComplexPlane.h"

using namespace std;
using namespace sf;

int main()
{
	int pixelWidth = VideoMode::getDesktopMode().width / 2;
	int pixelHeight = VideoMode::getDesktopMode().height / 2;
	VideoMode vm(pixelWidth, pixelHeight);

	RenderWindow window(vm, "Manderbrot", Style::Default);

	ComplexPlane cPlane(pixelWidth, pixelHeight);

	Font newFont;
	newFont.loadFromFile("font/RobotoSlab.ttf");

	Text text("", newFont, 20);
	text.setFillColor(Color::White);
	text.setStyle(Text::Bold);

	//sound
	SoundBuffer zoomInBuffer;
	zoomInBuffer.loadFromFile("sound/zoomIn.wav");
	Sound zoomInSound;
	zoomInSound.setBuffer(zoomInBuffer);

	
	SoundBuffer zoomOutBuffer;
	zoomOutBuffer.loadFromFile("sound/zoomout.wav");
	Sound zoomOutSound;
	zoomOutSound.setBuffer(zoomOutBuffer);
	
	Event event;
	while (window.isOpen())
	{
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				window.close();
			}
			if (event.type == Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == Mouse::Left)
				{
					zoomInSound.play();
					cPlane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
					cPlane.zoomIn();
				}
				else if (event.mouseButton.button == Mouse::Right)
				{
					zoomOutSound.play();
					cPlane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
					cPlane.zoomOut();
					
				}
			}

			if (event.type == Event::MouseMoved)
			{
				cPlane.setMouseLocation(Vector2i(event.mouseMove.x, event.mouseMove.y));
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		cPlane.updateRender();
		cPlane.loadText(text);
		window.clear();
		window.draw(cPlane);
		window.draw(text);
		window.display();



	}

	return 0;

}