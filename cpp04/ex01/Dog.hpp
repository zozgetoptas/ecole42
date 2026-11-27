#ifndef DOG_HPP
# define DOG_HPP

# include "Animal.hpp"

class Brain;

class Dog : public Animal
{
private:
	Brain *brain;

public:
	Dog(void);
	Dog(Dog const &other);
	Dog &operator=(Dog const &other);
	~Dog(void);

	void makeSound(void) const;
	void setIdea(int index, std::string const &idea);
	std::string getIdea(int index) const;
};

#endif
