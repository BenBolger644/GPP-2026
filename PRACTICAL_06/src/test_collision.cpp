#include <iostream>
#include "include/Collision.h"

int passed = 0; // How many tests have passed so far
int total = 0; // How many tests have run so far

// compares a result with what it should be and prints PASS or FAIL
void check(const char *description, bool actual, bool expected)
{
    total++; // Count the test
    if (actual == expected)
    {
        passed++; // count the pass
        std::cout << "PASS: " << description << std::endl; // Announce the Pass
    }
    else
    {
        std::cout << "FAIL: " << description << std::endl; // Announce the fail
    }
}

int main()
{
    std::cout << "Circle to Circle" << std::endl;

    Circle c1(0, 0, 5); // reference circle at the origin with radius 5

    Circle overlapping(6, 0, 5); // centres 6 apart, radii add to 10 so they overlap
    Circle far(20, 0, 6); // centres 20 apart, radii add to 11 so they are apart
    Circle touching(10, 0, 5); // centres 10 apart, radii add to 10 so they only just touch
    Circle inside(1, 1, 1); // small circle fully inside c1

    check("overlapping Circles Collide", c1.circle_to_circle(&c1, &overlapping), true); // expect a collision
    check("Distant Cirles do not Collide", c1.circle_to_circle(&c1, &far), false); // expect no collision
    check("Circles exactly touching do not collide", c1.circle_to_circle(&c1, &touching), false); // the < means edge doesn't count as a collision
    check("Circle Inside another collides", c1.circle_to_circle(&c1, &inside), true); // expect a collision
    
    std::cout << "\n Rectangle to Rectangle" << std::endl;

    Rectangle r1(0, 0, 10, 10); // reference rectangle 10 by 10 at the origin

    Rectangle rOverlap(5, 5, 10, 10); // the area from 5 - 10 on both axes
    Rectangle rFar(50, 50, 10, 10); // nowhere near r1
    Rectangle rTouching(10, 0, 10, 10); // checks edge contact
    Rectangle rInside(2, 2, 3, 3); // small rectangle fully inside r1

    check("Overlapping Rectangles Collide", r1.rectangle_to_rectangle(&r1, &rOverlap), true); // expect a collision
    check("Distant Rectangles do not collide", r1.rectangle_to_rectangle(&r1, &rFar), false); // expect no collision
    check("Rectangles Touching Edges do not Collide", r1.rectangle_to_rectangle(&r1, &rTouching), false); // strict comparison mean edge contact is not a collision
    check("Rectangle Inside another Collides", r1.rectangle_to_rectangle(&r1, &rInside), true); // expect a collision

    std::cout << "\n" << passed << " of " << total << " tests passed" << std::endl;

    return (passed == total) ? 0 : 1; // exit code 0 if everything passed and 1 if anything failed
}