#ifndef COLLISION_H
#define COLLISION_H

class Circle
{
private:
    float x, y;
    float radius;

public:
    Circle(float xPos, float yPos, float r);

    bool circle_to_circle(Circle *a, Circle *b);
};

class Rectangle
{
private:
    float x, y;
    float width, height;

public:
    Rectangle(float xPos, float yPos, float w, float h);

    bool rectangle_to_rectangle(Rectangle *a, Rectangle *b);
};

#endif