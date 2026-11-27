#include "ScavTrap.hpp"
#include <iostream>

int main(void)
{
	std::cout << "=== Construction and basic actions ===" << std::endl;
	ClapTrap clap("Clappy");
	ScavTrap scav("Scavy");

	clap.attack("the dummy");
	scav.attack("the dummy");
	scav.guardGate();

	std::cout << "=== Damage and repair ===" << std::endl;
	scav.takeDamage(30);
	scav.beRepaired(10);

	std::cout << "=== Copy constructor and assignment ===" << std::endl;
	ScavTrap copied(scav);
	ScavTrap assigned("Assigned");
	assigned = scav;
	copied.attack("the copied target");
	assigned.guardGate();

	std::cout << "=== Dead ScavTrap cannot act ===" << std::endl;
	scav.takeDamage(1000);
	scav.attack("the destroyed target");
	scav.beRepaired(20);

	return 0;
}
