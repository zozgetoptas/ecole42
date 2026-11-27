#include "Brain.hpp"
#include <iostream>

Brain::Brain(void)
{
	for (int i = 0; i < 100; ++i)
		ideas[i] = "";
	std::cout << "Brain constructor called" << std::endl;
}

Brain::Brain(Brain const &other)
{
	for (int i = 0; i < 100; ++i)
		ideas[i] = other.ideas[i];
	std::cout << "Brain copy constructor called" << std::endl;
}

Brain &Brain::operator=(Brain const &other)
{
	std::cout << "Brain copy assignment operator called" << std::endl;
	if (this != &other)
		for (int i = 0; i < 100; ++i)
			ideas[i] = other.ideas[i];
	return *this;
}

Brain::~Brain(void)
{
	std::cout << "Brain destructor called" << std::endl;
}

void Brain::setIdea(int index, std::string const &idea)
{
	if (index >= 0 && index < 100)
		ideas[index] = idea;
}

std::string Brain::getIdea(int index) const
{
	if (index >= 0 && index < 100)
		return ideas[index];
	return "";
}
