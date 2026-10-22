#include "HumanB.hpp"
#include <iostream>

HumanB::HumanB( std::string name ) : name( name ), weapon( 0 ) {}

void HumanB::setWeapon( Weapon &newWeapon )
{
	weapon = &newWeapon;
}

void HumanB::attack( void ) const
{
	if ( weapon != 0 )
		std::cout << name << " attacks with their " << weapon->getType() << std::endl;
}
