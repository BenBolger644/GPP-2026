#include <iostream>
#include "include/Collision.h"

int passed = 0;
int total = 0;

void check(const char *description, bool actual, bool expected)
{
    total++;
    if (actual == expected)
    {
        passed++;
        std::cout << "PASS: " << description << std::endl;
    }
    else
    {
        std::cout << "FAIL: " << description << std::endl;
    }
}

int main()
{
    std::cout << "Circle to Circle" << std::endl;

    Circle c1(0, 0, 5);

    Circle overlapping(6, 0, 5);
    Circle far(20, 0, 6);
    Circle touching(10, 0, 5);
    Circle inside(1, 1, 1);

    check("overlapping Circles Collide", c1.circle_to_circle(&c1, &overlapping), true);
    check("Distant Cirles do not Collide", c1.circle_to_circle(&c1, &far), false);
    check("Circles exactly touching do not collide", c1.circle_to_circle(&c1, &touching), false);
    check("Circle Inside another collides", c1.circle_to_circle(&c1, &inside), true);
    
    std::cout << "\n Rectangle to Rectangle" << std::endl;

    Rectangle r1(0, 0, 10, 10);

    Rectangle rOverlap(5, 5, 10, 10);
    Rectangle rFar(50, 50, 10, 10);
    Rectangle rTouching(10, 0, 10, 0);
    Rectangle rInside(2, 2, 3, 3);

    check("Overlapping Rectangles Collide", r1.rectangle_to_rectangle(&r1, &rOverlap), true);
    check("Distant Rectangles do not collide", r1.rectangle_to_rectangle(&r1, &rFar), false);
    check("Rectangles Touching Edges do not Collide", r1.rectangle_to_rectangle(&r1, &rTouching), false);
    check("Rectangle Inside another Collides", r1.rectangle_to_rectangle(&r1, &rInside), true);

    std::cout << "\n" << passed << " of " << total << " tests passed" << std::endl;

    return (passed == total) ? 0 : 1; 
}