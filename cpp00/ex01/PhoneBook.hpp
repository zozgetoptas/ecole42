#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include "Contact.hpp"

class PhoneBook
{
public:
	PhoneBook(void);

	void addContact(const Contact &contact);
	const Contact *getContact(int index) const;
	int getCount(void) const;

private:
	Contact _contacts[8];
	int _nextIndex;
	int _count;
};

#endif