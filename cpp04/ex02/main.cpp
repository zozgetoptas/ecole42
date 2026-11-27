#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include <iostream>

int main(void)
{
	Animal* animals[4];

	for (int i = 0; i < 4; ++i)
	{
		if (i < 2)
			animals[i] = new Dog();
		else
			animals[i] = new Cat();
	}

	for (int i = 0; i < 4; ++i)
		animals[i]->makeSound();

	Dog original;
	original.setIdea(0, "abstract dog idea");
	Dog copy(original);
	Dog assigned;
	assigned = original;
	original.setIdea(0, "changed");
	std::cout << "Original: " << original.getIdea(0) << std::endl;
	std::cout << "Copy: " << copy.getIdea(0) << std::endl;
	std::cout << "Assigned: " << assigned.getIdea(0) << std::endl;

	{
		Dog tmp = original;
		tmp.setIdea(0, "temporary abstract dog");
		std::cout << "Temporary: " << tmp.getIdea(0) << std::endl;
	}
	std::cout << "Original after scope: " << original.getIdea(0) << std::endl;

	Cat catOriginal;
	catOriginal.setIdea(0, "abstract cat idea");
	Cat catCopy(catOriginal);
	Cat catAssigned;
	catAssigned = catOriginal;
	catOriginal.setIdea(0, "changed");
	std::cout << "Cat Original: " << catOriginal.getIdea(0) << std::endl;
	std::cout << "Cat Copy: " << catCopy.getIdea(0) << std::endl;
	std::cout << "Cat Assigned: " << catAssigned.getIdea(0) << std::endl;

	{
		Cat tmp = catOriginal;
		tmp.setIdea(0, "temporary abstract cat");
		std::cout << "Temporary Cat: " << tmp.getIdea(0) << std::endl;
	}
	std::cout << "Cat Original after scope: " << catOriginal.getIdea(0)
		<< std::endl;

	for (int i = 0; i < 4; ++i)
		delete animals[i];
	return 0;
}
