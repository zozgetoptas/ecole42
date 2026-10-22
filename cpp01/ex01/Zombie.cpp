#include "Zombie.hpp"
#include <iostream>

Zombie::Zombie( void ) : name( "" ) {}

Zombie::~Zombie( void )
{
	std::cout << "Zombie " << name << " is destroyed." << std::endl;
}

void Zombie::announce( void ) const
{
	std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}

void Zombie::setName( std::string newName )
{
	name = newName;
}
