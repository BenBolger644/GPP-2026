#include <math.h>

#include "circle.h"

// Checks if the circles are colliding
// This is Pythagoras Theorem, dx and dy are how far they are apart on both axis.
// eg. if A (100,100) and B(150, 130) then dx = 50 and dy = 30
// dx and dy are then squared
// radiusSum is then made and then squared
// if distance squared is less than radiusSum squared, then the circles overlap
bool collision(Circle a, Circle b)
{
    float dx = b.x - a.x; // dx is circleB X - CircleA x
    float dy = b.y - a.y; // dy is CircleB Y - CircleA y
    float distanceSquared = dx * dx + dy * dy; // Distance squared is dx times itself by dy times itself
    float radiusSum = a.r + b.r; // Radius sum is both radius's added
    return distanceSquared < (radiusSum * radiusSum); // return true if distance squared is less than radius sum times itself
}