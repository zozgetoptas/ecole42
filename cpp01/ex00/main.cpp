#include "Zombie.hpp"

int main( void )
{
	Zombie stackZombie("Stack");
	stackZombie.announce();

	Zombie *heapZombie = newZombie("Heap");
	heapZombie->announce();
	delete heapZombie;

	randomChump("Random");
	return 0;
}
