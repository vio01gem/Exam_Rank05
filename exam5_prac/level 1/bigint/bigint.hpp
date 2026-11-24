#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>

class bigint
{
    private:
        std::string str;

    public:
        bigint();
        bigint(unsigned int n);
        bigint(const bigint &copy);
        bigint& operator=(const bigint &copy);
        ~bigint();

        std::string getStr() const;

        friend std::ostream& operator<<(std::ostream& os, const bigint &copy);

        bigint operator+(const bigint &copy) const;
        bigint& operator+=(const bigint &copy);

        bigint& operator++();
        bigint operator++(int);

        bigint operator<<(unsigned int n) const;
        bigint operator>>(unsigned int n) const;
        bigint& operator<<= (unsigned int n);
        bigint& operator>>= (unsigned int n);

        bigint operator<<(const bigint &copy) const;
        bigint operator>>(const bigint &copy) const;
        bigint& operator<<= (const bigint &copy);
        bigint& operator>>= (const bigint &copy);

        bool operator>(const bigint &copy) const;
        bool operator<(const bigint &copy) const;
        bool operator==(const bigint &copy) const;
        bool operator!=(const bigint &copy) const;
        bool operator<=(const bigint &copy) const;
        bool operator>=(const bigint &copy) const;


};