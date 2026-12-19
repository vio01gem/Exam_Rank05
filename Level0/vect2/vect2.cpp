#include "vect2.hpp"

// ---------------- constructors, destructor, and getter ----------------

vect2::vect2() : x(0), y(0) {}

vect2::vect2(int x, int y) : x(x), y(y) {}

vect2::vect2(const vect2 &copy)
{
	this->x = copy.x;
	this->y = copy.y;
}

vect2	&vect2::operator=(const vect2 &copy)
{
	if (this != &copy)
	{
		this->x = copy.x;
		this->y = copy.y;
	}
	return *this;
}
vect2::~vect2() {}

// ---------------- constructors, destructor, and getter ----------------

// --------------------------------- [] ---------------------------------

int	&vect2::operator[](int i)
{
	if (i == 0)
		return this->x;
	return this->y;
}

const int &vect2::operator[](int i) const
{
	if (i == 0)
		return this->x;
	return this->y;
}

// --------------------------------- [] ---------------------------------

// ------------------------------ addition ------------------------------

vect2	vect2::operator+(const vect2 &other) const
{
	vect2 result(*this);
	result.x += other.x;
	result.y += other.y;
	return result;
}

vect2	&vect2::operator+=(const vect2 &other)
{
	*this = *this + other;
	return *this;
}

// ------------------------------ addition ------------------------------

// ----------------------------- subtraction -----------------------------

vect2	vect2::operator-() const
{
	vect2 result(*this);
	result.x = -this->x;
	result.y = -this->y;
	return result;
}

vect2	vect2::operator-(const vect2 &other) const
{
	vect2 result(*this);
	result.x -= other.x;
	result.y -= other.y;
	return result;
}

vect2	&vect2::operator-=(const vect2 &other)
{
	*this = *this - other;
	return *this;
}

// ----------------------------- subtraction -----------------------------

// --------------------------- multiplication ---------------------------

vect2	vect2::operator*(int n) const
{
	vect2 result(*this);
	result.x = this->x * n;
	result.y = this->y * n;
	return result;
}

vect2	vect2::operator*(const vect2 &other) const
{
	vect2 result(*this);
	result.x = this->x * other.x;
	result.y = this->y * other.y;
	return result;
}

vect2	&vect2::operator*=(int n)
{
	*this = *this * n;
	return *this;
}

vect2	&vect2::operator*=(const vect2 &other)
{
	*this = *this * other;
	return *this;
}

// --------------------------- multiplication ---------------------------

// ------------------------ increment, decrement ------------------------

vect2	&vect2::operator++()    // ++x
{
	*this += vect2(1, 1);
	return *this;
}

vect2	vect2::operator++(int)  // x++
{
	vect2	temp(*this);
	*this += vect2(1, 1);
	return temp;
}

vect2	&vect2::operator--()    // --x
{
	*this -= vect2(1, 1);
	return *this;
}

vect2	vect2::operator--(int)  // x--
{
	vect2	temp(*this);
	*this -= vect2(1, 1);
	return temp;
}


// ------------------------ increment, decrement ------------------------

// ----------------------------- comparison -----------------------------

bool	vect2::operator==(const vect2 &other) const
{
	if (x == other.x && y == other.y)
		return true;
	return false;
}

bool	vect2::operator!=(const vect2 &other) const
{
	return (!(*this == other));
}

// ----------------------------- comparison -----------------------------

// ---------------------- printing and (3 * vect2) ----------------------

std::ostream &operator<<(std::ostream& os,const vect2 &other)
{
	os << "{" << other[0] << ", " << other[1] << "}";
	return (os);
}

vect2	operator*(int num, const vect2 &other)
{
	return (other * num);
}

// ---------------------- printing and (3 * vect2) ----------------------
