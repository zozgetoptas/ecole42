#ifndef ZOMBIE_HPP
# define ZOMBIE_HPP

# include <string>

class Zombie;

Zombie *newZombie(std::string name);
void randomChump(std::string name);

class Zombie{
    public:
        Zombie( std::string name );
        ~Zombie( void );

        void announce( void ) const;

    private:
        std::string name;
};

#endif