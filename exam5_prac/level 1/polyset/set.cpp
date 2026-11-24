#include "set.hpp"

set::set(searchable_bag &bag) : _bag(bag) {}

set::~set() {}

const searchable_bag& set::get_bag()
{
    return(this->_bag);
}

bool set::has(int value)const
{
    return (_bag.has(value));
}

void set::insert(int value)
{

}
void set::insert(int *data, int size)
{

}

void set::print() const
{
    _bag.print();
}

void set::clear()
{
    _bag.clear();
}
