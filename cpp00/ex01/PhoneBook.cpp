#include "PhoneBook.hpp"

PhoneBook::PhoneBook(void) : _nextIndex(0), _count(0) {}

void PhoneBook::addContact(const Contact &contact)
{
	_contacts[_nextIndex] = contact;
	_nextIndex = (_nextIndex + 1) % 8;
	if (_count < 8)
		_count++;
}

const Contact *PhoneBook::getContact(int index) const
{
	if (index < 0 || index >= _count)
		return (0);
	if (_count < 8)
		return (&_contacts[index]);
	return (&_contacts[(_nextIndex + index) % 8]);
}

int PhoneBook::getCount(void) const
{
	return (_count);
}