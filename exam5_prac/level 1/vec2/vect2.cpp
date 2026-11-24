#include "vect2.hpp"

vect2::vect2() : x(0) , y(0) {}

vect2::vect2(int _x, int _y) : x(_x) , y(_y) {}

vect2::vect2(const vect2 &copy) : x(copy.x) , y(copy.y) {}

vect2& vect2::operator=(const vect2 &copy)
{
    if (this != &copy)
    {    
        x = copy.x;
        y = copy.y;
    }
    return(*this);
}

vect2::~vect2() {}

    //[]
int& vect2::operator[](int i)
{
    if (i == 0)
        return (x);
    return (y);
}
const int& vect2::operator[](int i) const
{
    if (i == 0)
        return (x);
    return (y);
}

    //friend <<
std::ostream& operator<<(std::ostream &os, const vect2 &copy)
{
    os << "{" << copy.x << "," << copy.y << "}";
    return os;
}

    //&++ ++ &-- --
vect2& vect2::operator++()
{
    x++;
    y++;
    return (*this);
}

vect2 vect2::operator++(int)
{
    vect2 old = *this;
    x++;
    y++;
    return (old);
}

vect2& vect2::operator--()
{
    x--;
    y--;
    return (*this);
}

vect2 vect2::operator--(int)
{
    vect2 old = *this;
    x--;
    y--;
    return (old);
}

    //unary
vect2 vect2::operator-()const
{
    return vect2(-x, -y);
}

vect2 vect2::operator+()const
{
    return (*this);
}

    //compound
vect2& vect2::operator+=(const vect2 &copy)
{
    x += copy.x;
    y += copy.y;
    return (*this);
}
vect2& vect2::operator-=(const vect2 &copy)
{
    x -= copy.x;
    y -= copy.y;
    return (*this);
}
vect2& vect2::operator*=(const int scalar)
{
    x *= scalar;
    y *= scalar;
    return (*this);
}

    //binary
vect2 vect2::operator+(const vect2 &copy) const
{
    return vect2(x + copy.x, y + copy.y);
}

vect2 vect2::operator-(const vect2 &copy) const
{
    return vect2(x - copy.x, y - copy.y);
}

vect2 vect2::operator*(const int scalar) const
{
    return vect2(x * scalar, y * scalar);
}

    //comparisons
bool vect2::operator==(const vect2 &copy) const
{
    if (x == copy.x && y == copy.y)
        return true;
    return false;
}
bool vect2::operator!=(const vect2 &copy) const
{
    return !(*this == copy);
}


vect2 operator*(const int scalar, const vect2 &copy)
{
    return vect2(copy * scalar);
}
