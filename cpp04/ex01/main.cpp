#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"
#include <iostream>

int main(void)
{
	Animal* animals[6];

	for (int i = 0; i < 6; ++i)
	{
		if (i < 3)
			animals[i] = new Dog();
		else
			animals[i] = new Cat();
	}

	std::cout << "=== Sounds ===" << std::endl;
	for (int i = 0; i < 6; ++i)
		animals[i]->makeSound();

	std::cout << "=== Deep copy tests ===" << std::endl;
	Dog original;
	original.setIdea(0, "fetch");
	Dog copy(original);
	Dog assigned;
	assigned = original;
	original.setIdea(0, "sleep");
	std::cout << "Dog copy idea: " << copy.getIdea(0) << std::endl;
	std::cout << "Dog assigned idea: " << assigned.getIdea(0) << std::endl;

	std::cout << "=== Scoped deep copy test ===" << std::endl;
	original.setIdea(0, "basic dog");
	{
		Dog tmp = original;
		tmp.setIdea(0, "temporary dog");
		std::cout << "Temporary Dog idea: " << tmp.getIdea(0) << std::endl;
	}
	std::cout << "Original Dog idea after scope: " << original.getIdea(0) << std::endl;

	Cat catOriginal;
	catOriginal.setIdea(0, "climb");
	Cat catCopy(catOriginal);
	Cat catAssigned;
	catAssigned = catOriginal;
	catOriginal.setIdea(0, "sleep");
	std::cout << "Cat copy idea: " << catCopy.getIdea(0) << std::endl;
	std::cout << "Cat assigned idea: " << catAssigned.getIdea(0) << std::endl;

	std::cout << "=== Array cleanup ===" << std::endl;
	for (int i = 0; i < 6; ++i)
		delete animals[i];

	return 0;
}
