#include "ClapTrap.hpp"
#include <iostream>

int main(void)
{
	std::cout << "=== Basic actions ===" << std::endl;
	ClapTrap clap("Clappy");

	clap.attack("a training dummy");
	clap.takeDamage(4);
	clap.beRepaired(2);

	std::cout << "=== Copy constructor and assignment ===" << std::endl;
	ClapTrap copy(clap);
	ClapTrap assigned("Assigned");
	assigned = clap;
	copy.attack("the copied target");
	assigned.beRepaired(3);

	std::cout << "=== Energy exhaustion ===" << std::endl;
	ClapTrap exhausted("Exhausted");
	for (int i = 0; i < 10; ++i)
		exhausted.attack("the energy target");
	exhausted.attack("the target after energy is gone");
	exhausted.beRepaired(5);

	std::cout << "=== Destruction and dead ClapTrap ===" << std::endl;
	clap.takeDamage(100);
	clap.attack("a destroyed target");
	clap.beRepaired(5);
	return 0;
}
