#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongCat.hpp"
#include <iostream>

int main(void)
{
	const Animal* meta = new Animal();
	const Animal* dog = new Dog();
	const Animal* cat = new Cat();

	std::cout << dog->getType() << std::endl;
	std::cout << cat->getType() << std::endl;
	cat->makeSound();
	dog->makeSound();
	meta->makeSound();

	delete meta;
	delete dog;
	delete cat;

	std::cout << "=== Wrong polymorphism test ===" << std::endl;
	const WrongAnimal* wrong = new WrongCat();
	std::cout << wrong->getType() << std::endl;
	wrong->makeSound();
	delete wrong;

	WrongCat wrongCat;
	wrongCat.makeSound();

	std::cout << "=== Copy test ===" << std::endl;
	Dog dogSource;
	Cat catSource;
	Dog dogCopy(dogSource);
	Cat catCopy(catSource);
	Dog dogAssigned;
	Cat catAssigned;
	dogAssigned = dogSource;
	catAssigned = catSource;
	std::cout << "Dog copy: " << dogCopy.getType() << std::endl;
	dogCopy.makeSound();
	std::cout << "Dog assigned: " << dogAssigned.getType() << std::endl;
	dogAssigned.makeSound();
	std::cout << "Cat copy: " << catCopy.getType() << std::endl;
	catCopy.makeSound();
	std::cout << "Cat assigned: " << catAssigned.getType() << std::endl;
	catAssigned.makeSound();

	return 0;
}
