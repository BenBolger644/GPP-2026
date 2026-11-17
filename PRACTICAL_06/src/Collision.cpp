#include "include/Collision.h"

Circle::Circle(float xPos, float yPos, float r)
    : x(xPos), y(yPos), radius(r)
    // member initializers. copies the arguements in
{

}

bool Circle::circle_to_circle(Circle *a, Circle *b)
// checks whether two circles overlap
{
    float dx = b->x - a->x; // horizontal gap between the two centres
    float dy = b->y - a->y; // vertical gap between the two centres

    float distanceSquared = dx * dx + dy * dy;
    // squared distance between centres
    float radiusSum = a->radius + b->radius;
    // if the centres are closer than the radius, they are overlapping

    return distanceSquared < radiusSum * radiusSum;
    // compare square values. < means values have to be colliding rather than touching
    // This would change to <= if I wanted touching and colliding to count
}

Rectangle::Rectangle(float xPos, float yPos, float w, float h)
    : x(xPos), y(yPos), width(w), height(h)
    // member initializers. copies arguements in
{

}

bool Rectangle::rectangle_to_rectangle(Rectangle *a, Rectangle *b)
// checks whether two rectangles overlap
{
    return a->x < b->x + b->width && // a's left edge is left of b's right edge
        a->x + a->width > b->x && // a's right edge is right of b's left edge
        a->y < b->y + b->height && // a's top edge is above b's bottom edge
        a->y + a->height > b->y; // a's bottom edge is belows b's top edge
}

float Circle::getX() const { return x; } // return the centre x
float Circle::getY() const { return y; } // return the centre y
float Circle::getRadius() const { return radius; } // returns the radius

void Circle::setPosition(float xPos, float yPos) // moves the cicles centre
{
    x = xPos; // store the new x 
    y = yPos; // store the new y
}