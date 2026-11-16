#pragma once
#include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag *_bag;

		// default constructor
		set();
		// copy constructor
		set(const set &copy);
		// assignment operator
		set	&operator=(const set &copy);

	public:
		// constructor with searchable_bag reference 
		set(searchable_bag &bag);
		// destructor
		virtual ~set();

		// getter
		const searchable_bag& get_bag();

		// array_bag similar functions
		void insert(int);
		void insert(int *, int);
		void print() const;
		void clear();

		//has
		bool has(int) const;
};