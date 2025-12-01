#include "ComplexPlane.h"
#include <sstream>
#include <cmath>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
	m_pixel_size = { pixelWidth, pixelHeight };
	m_aspectRatio = static_cast<float>(pixelHeight) / static_cast<float>(pixelWidth);
	m_plane_center = { 0,0 };
	m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
	m_zoomCount = 0;
	m_state = State::CALCULATING;
	m_vArray.setPrimitiveType(Points);
	m_vArray.resize(pixelWidth * pixelHeight);
}
void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray);
}
void ComplexPlane::zoomIn()
{
	m_zoomCount++;
	float x = BASE_WIDTH * (pow(BASE_ZOOM, m_zoomCount));
	float y = BASE_HEIGHT * m_aspectRatio * (pow(BASE_ZOOM, m_zoomCount));
	m_plane_size = { x,y };
	m_state = State::CALCULATING;
}
void ComplexPlane::zoomOut()
{
	m_zoomCount--;
	float x = BASE_WIDTH * (pow(BASE_ZOOM, m_zoomCount));
	float y = BASE_HEIGHT * m_aspectRatio * (pow(BASE_ZOOM, m_zoomCount));
	m_plane_size = { x,y };
	m_state = State::CALCULATING;
}
void ComplexPlane::setCenter(Vector2i mousePixel)
{
	m_plane_center = mapPixelToCoords(mousePixel);
	m_state = State::CALCULATING;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	m_mouseLocation = ComplexPlane::mapPixelToCoords(mousePixel);
}

void ComplexPlane::updateRender()
{
	if (m_state == State::CALCULATING)
	{
		for (size_t i = 0; i < m_pixel_size.y; ++i)   
		{
			for (size_t j = 0; j < m_pixel_size.x; ++j)  
			{
				size_t index = j + i * m_pixel_size.x;

				m_vArray[index].position = Vector2f(static_cast<float>(j), static_cast<float>(i));

				Vector2f comCoords = mapPixelToCoords(Vector2i(j, i));

				int iterations = countIterations(comCoords);

				Uint8 r, g, b;

				iterationsToRGB(iterations, r, g, b);

				m_vArray[index].color = Color(r, g, b);
			}
		}

		m_state = State::DISPLAYING;
	}
}

void ComplexPlane::loadText(Text& text)
{
	stringstream words;

	words << "Mandelbrot Set" << endl;
	words << "Center: (" << m_plane_center.x << "," << m_plane_center.y << ")" << endl;
	words << "Cursor: (" << m_mouseLocation.x << "," << m_mouseLocation.y << ")" << endl;
	words << "Left-Click to Zoom in" << endl;
	words << "Right-Click to Zoom out" << endl;

	text.setString(words.str());
}


// the private guys
Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
	Vector2f comCoords;

	comCoords.x = m_plane_center.x - (m_plane_size.x / 2) + (mousePixel.x * m_plane_size.x) / static_cast<float>(m_pixel_size.x);

	
	comCoords.y = m_plane_center.y - (m_plane_size.y / 2.0f) + ((m_pixel_size.y - mousePixel.y) * m_plane_size.y) / static_cast<float>(m_pixel_size.y);

	return comCoords;
}
size_t ComplexPlane::countIterations(Vector2f coord)
{
	size_t iterations = 0;
	float x = 0;
	float y = 0;

	while (x * x + y * y <= 4 && iterations < MAX_ITER)
	{
		float temp = x * x - y * y + coord.x;
		y = 2 * x * y + coord.y;
		x = temp;
		iterations++;
	}
	return iterations;

}
void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
	if (count == MAX_ITER)
	{
		r = g = b = 0;
		return;
	}
	else if (count >= 0 && count <= 13)
	{
		r = 255; g = 0; b = 255; 
	}
	else if (count >= 14 && count <= 25)
	{
		r = 0; g = 0; b = 255;
	}
	else if (count >= 26 && count <= 39)
	{
		r = 64; g = 224; b = 208;
	}
	else if (count >= 40 && count <= 52)
	{
		r = 0; g = 255; b = 0; 
	}
	else if (count >= 53 && count <= 63)
	{
		r = 255; g = 0; b = 0; 
	}


}
