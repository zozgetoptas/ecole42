#include "Animal.hpp"
#include <iostream>

Animal::Animal(void) : type("")
{
	std::cout << "Animal default constructor called" << std::endl;
}

Animal::Animal(Animal const &other) : type(other.type)
{
	std::cout << "Animal copy constructor called" << std::endl;
}

Animal &Animal::operator=(Animal const &other)
{
	std::cout << "Animal copy assignment operator called" << std::endl;
	if (this != &other)
		type = other.type;
	return *this;
}

Animal::~Animal(void)
{
	std::cout << "Animal destructor called" << std::endl;
}

void Animal::makeSound(void) const
{
	std::cout << "* generic animal sound *" << std::endl;
}

std::string Animal::getType(void) const
{
	return type;
}
