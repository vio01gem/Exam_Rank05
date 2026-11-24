#ifndef VECT2_HPP
#define VECT2_HPP

#include <iostream>

class vect2
{
    private:
        int x;
        int y;

    public:
        vect2(); // default constructor
        vect2(int _x, int _y); // parameterized constructor
        vect2(const vect2 &copy); // copy constructor
        vect2& operator=(const vect2 &copy); // copy assignment operator
        ~vect2();

    //[]
        int& operator[](int); // subscript operator
        const int& operator[](int) const; // subscript operator for const objects

    //friend <<
        friend std::ostream& operator<<(std::ostream &os, const vect2 &copy);

    //INCR/DECR &++ ++ &-- --
        vect2& operator++();
        vect2 operator++(int);
        vect2& operator--();
        vect2 operator--(int);

    //unary
        vect2 operator-()const;
        vect2 operator+()const;

    //compound
        vect2& operator+=(const vect2 &copy);
        vect2& operator-=(const vect2 &copy);
        vect2& operator*=(const int scalar);

    //binary
        vect2 operator+(const vect2 &copy) const;
        vect2 operator-(const vect2 &copy) const;
        vect2 operator*(const int scalar) const;

    //comparisons
        bool operator==(const vect2 &copy) const;
        bool operator!=(const vect2 &copy) const;

};
    vect2 operator*(const int scalar, const vect2 &copy);

#endif