#include "ComplexPlane.h"

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight) {
    m_pixel_size = { pixelWidth, pixelHeight }; //this stores dimensions of SFML window
    float ratio = static_cast<float>(pixelHeight) / pixelWidth; //prevent integer division
    m_aspectRatio = { 1.0f, ratio };
    m_plane_center = { 0.0f, 0.0f }; //intial width of 4.0, height adjusted to match window proportions
    m_plane_size = { BASE_WIDTH, BASE_HEIGHT * ratio };
    m_zoomCount = 0;
    m_State = State::CALCULATING;
    m_vArray.setPrimitiveType(Points); //creates a SFML pt for every pixel
    m_vArray.resize(pixelWidth * pixelHeight);
}
void ComplexPlane::draw(RenderTarget& target, RenderStates states) const {
    target.draw(m_vArray, states);
}
Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel) {
    //calculate left and bottom boundaries of plane
    float left = m_plane_center.x - m_plane_size.x / 2.0f;
    float bottom = m_plane_center.y - m_plane_size.y / 2.0f;
    //map pixels x coord to real axis
    float real = (static_cast<float>(mousePixel.x) / m_pixel_size.x) * m_plane_size.x + left;
    //map pixels y coord to imaginary axis
    float imag = (static_cast<float>(m_pixel_size.y - mousePixel.y) / m_pixel_size.y) * m_plane_size.y + bottom;
    
    return { real, imag };
}
size_t ComplexPlane::countIterations(Vector2f coord) {
    //convert coordinate into complex num
    complex<double> c(coord.x, coord.y);
    //initialize z
    complex<double> z = c;

    size_t count = 0;

    //iterate until z escapes or reaches MAX_ITER
    while (abs(z) < 2.0 && count < MAX_ITER) {
        z = z * z + c;
        count++;
    }
    return count;
}
void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b) {
    if (count == MAX_ITER) {
        //points inside Mandelbrot set are black
        r = 0;
        g = 0;
        b = 0;
    }
    else if (count < 13) {
        //purple/blue
        r = 75;
        g = 0;
        b = static_cast<Uint8>(150 + count * 8);
    }
    else if (count < 26) {
        //turquoise
        r = 0;
        g = static_cast<Uint8>(100 + (count - 13) * 10);
        b = 255;
    }
    else if (count < 39) {
        //green
        r = 0;
        g = 255;
        b = static_cast<Uint8>(255 - (count - 26) * 19);
    }
    else if (count < 52) {
        //yellow
        r = static_cast<Uint8>((count - 39) * 19);
        g = 255;
        b = 0;
    }
    else {
        //red
        r = 255;
        g = static_cast<Uint8>(255 - (count - 52) * 23);
        b = 0;
    }
}
void ComplexPlane::updateRender() {
    if (m_State == State::CALCULATING) {
        for (int i = 0; i < m_pixel_size.y; i++) {
            for (int j = 0; j < m_pixel_size.x; j++) {
                //find vertex array index
                int index = j + i * m_pixel_size.x;
                //set pixel position
                m_vArray[index].position = { static_cast<float>(j), static_cast<float>(i) };
                //map  pixel to complex plane
                Vector2f coord = mapPixelToCoords({ j, i });
                //calculate iteration count
                size_t count = countIterations(coord);
                //calculate pixel color
                Uint8 r, g, b;
                iterationsToRGB(count, r, g, b);
                //assign pixel color
                m_vArray[index].color = { r, g, b };
            }
        }
        // Finish calculating complex plane
        m_State = State::DISPLAYING;
    }
}
void ComplexPlane::zoomIn() {
    m_zoomCount++;

    float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float y = BASE_HEIGHT * m_aspectRatio.y * pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = { x, y };

    m_State = State::CALCULATING;
}

void ComplexPlane::zoomOut() {
    m_zoomCount--;

    float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float y = BASE_HEIGHT * m_aspectRatio.y * pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = { x, y };

    m_State = State::CALCULATING;
}
void ComplexPlane::setCenter(Vector2i mousePixel) {
    m_plane_center = mapPixelToCoords(mousePixel);

    m_State = State::CALCULATING;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel) {
    m_mouseLocation = mapPixelToCoords(mousePixel);
}
void ComplexPlane::loadText(Text& text) {
    stringstream ss;

    ss << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << "\nCursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")";

    text.setString(ss.str());
}
