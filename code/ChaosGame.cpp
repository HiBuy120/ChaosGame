// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>


//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	srand(time(0));
	Font font;
	font.loadFromFile("DejaVuSans.ttf");
	Text text("Press 3 (Triangle), 4 (Square), or 5 (Pentagon) | R to reset", font, 28);
	text.setFillColor(Color::White);
	text.setPosition(250, 100);
	vector<Vector2f> vertices;
	vector<Vector2f> points;
	int sides = 3;
	int lastVertex = -1;
	vector<Color> pointColors;
	Color colors[5] = { Color::Green, Color::Cyan, Color::Magenta, Color::Yellow, Color::Red };
	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
			if (event.mouseButton.button == sf::Mouse::Left)
			{
			    std::cout << "the left button was pressed" << std::endl;
			    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
			    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
			    if((int)vertices.size() < sides)
			    {
				vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
			    }
			    else if(points.size() == 0)
			    {
				///fourth click
				///push back to points vector
					points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					pointColors.push_back(Color::White);
			    }
			}
		    }
			if (event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Num3)
					sides = 3;
				if (event.key.code == Keyboard::Num4)
					sides = 4;
				if (event.key.code == Keyboard::Num5)
					sides = 5;
				if (event.key.code == Keyboard::Num3 || event.key.code == Keyboard::Num4 || event.key.code == Keyboard::Num5 || event.key.code == Keyboard::R)
				{
					vertices.clear();
					points.clear();
					pointColors.clear();
					lastVertex = -1;
				}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		if(points.size() > 0)
		{
		    ///generate more point(s)
		    ///select random vertex
		    ///calculate midpoint between random vertex and the last point in the vector
		    ///push back the newly generated coord.
			for (int i = 0; i < 100; i++)
				{
					int r = rand() % sides;
					if (sides >= 4)
					{
						while (r == lastVertex)
							r = rand() % sides;
					}
					lastVertex = r;
					float ratio = (sides == 5) ? 0.618f : 0.5f;
					Vector2f mid(points.back().x + (vertices[r].x - points.back().x) * ratio, points.back().y + (vertices[r].y - points.back().y) * ratio);
					points.push_back(mid);
					pointColors.push_back(colors[r]);
				}
		}
	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(10,10));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		///TODO:  Draw points
		window.draw(text);
		for (size_t i = 0; i < points.size(); i++)
			{
				RectangleShape pt(Vector2f(2, 2));
				pt.setPosition(points[i]);
				pt.setFillColor(pointColors[i]);
				window.draw(pt);
			}
		window.display();
	}
}
