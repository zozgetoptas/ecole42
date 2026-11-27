#include "FragTrap.hpp"
#include "ScavTrap.hpp"
#include <iostream>

int main(void)
{
	std::cout << "=== Construction and special abilities ===" << std::endl;
	ScavTrap scav("Scavy");
	FragTrap frag("Fraggy");

	scav.attack("the dummy");
	scav.guardGate();
	frag.attack("the dummy");
	frag.highFivesGuys();

	std::cout << "=== Damage, repair and copy operations ===" << std::endl;
	frag.takeDamage(40);
	frag.beRepaired(15);
	FragTrap copied(frag);
	FragTrap assigned("Assigned");
	assigned = frag;
	copied.attack("the copied target");
	assigned.highFivesGuys();

	std::cout << "=== Polymorphic attack ===" << std::endl;
	ClapTrap *robot = &frag;
	robot->attack("the polymorphic target");

	std::cout << "=== Dead FragTrap cannot act ===" << std::endl;
	frag.takeDamage(1000);
	frag.attack("the destroyed target");
	frag.beRepaired(20);

	return 0;
}
