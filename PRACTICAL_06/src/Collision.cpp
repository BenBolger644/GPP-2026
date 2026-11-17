#include "include/Collision.h"

Circle::Circle(float xPos, float yPos, float r)
    : x(xPos), y(yPos), radius(r)
{

}

bool Circle::circle_to_circle(Circle *a, Circle *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;

    float distanceSquared = dx * dx + dy * dy;
    float radiusSum = a->radius + b->radius;

    return distanceSquared < radiusSum * radiusSum;
}

Rectangle::Rectangle(float xPos, float yPos, float w, float h)
    : x(xPos), y(yPos), width(w), height(h)
{

}

bool Rectangle::rectangle_to_rectangle(Rectangle *a, Rectangle *b)
{
    return a->x < b->x + b->width &&
        a->x + a->width > b->x &&
        a->y < b->y + b->height &&
        a->y + a->height > b->y;
}