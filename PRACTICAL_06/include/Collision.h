#ifndef COLLISION_H
#define COLLISION_H

class Circle // a circle collision shape
{
private:
    float x, y; // the x and y position of the circles centre
    float radius; // distance from the centre of the circle to the edge

public:
    Circle(float xPos, float yPos, float r); // Constructor to build a circles from the centre position and radius

    // returns true if both circles overlap (enemy and player overlap) by taking pointers to both
    bool circle_to_circle(Circle *a, Circle *b);

    float getX() const; // getter for x, const because it does not change x
    float getY() const; // getter for y
    float getRadius() const; // getter for radius of the circle
    void setPosition(float xPos, float yPos); // moves the circles centre around
};

class Rectangle // rectangle collision shape
{
private:
    float x, y; // x and y of the rectangles top left corner
    float width, height; // how wide and tall the rectangle is

public:
    // builds a rectangle with x, y, width and height
    Rectangle(float xPos, float yPos, float w, float h);

    // returns true if both rectangles overlap
    bool rectangle_to_rectangle(Rectangle *a, Rectangle *b);
};

#endif