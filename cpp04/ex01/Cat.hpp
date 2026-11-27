#ifndef CAT_HPP
# define CAT_HPP

# include "Animal.hpp"

class Brain;

class Cat : public Animal
{
private:
	Brain *brain;

public:
	Cat(void);
	Cat(Cat const &other);
	Cat &operator=(Cat const &other);
	~Cat(void);

	void makeSound(void) const;
	void setIdea(int index, std::string const &idea);
	std::string getIdea(int index) const;
};

#endif
