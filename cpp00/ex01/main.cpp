#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>

#include "PhoneBook.hpp"

static bool readNonEmptyLine(const std::string &prompt, std::string &value)
{
	while (true)
	{
		std::cout << prompt;
		if (!std::getline(std::cin, value))
			return (false);
		if (!value.empty())
			return (true);
		std::cout << "Field cannot be empty." << std::endl;
	}
}

static void printColumn(const std::string &value)
{
	std::string display = value;
	if (display.length() > 10)
		display = display.substr(0, 9) + ".";
	std::cout << std::setw(10) << std::right << display;
}

static bool addContact(PhoneBook &phonebook)
{
	Contact contact;
	std::string value;

	if (!readNonEmptyLine("First name: ", value))
		return (false);
	contact.setFirstName(value);
	if (!readNonEmptyLine("Last name: ", value))
		return (false);
	contact.setLastName(value);
	if (!readNonEmptyLine("Nickname: ", value))
		return (false);
	contact.setNickname(value);
	if (!readNonEmptyLine("Phone number: ", value))
		return (false);
	contact.setPhoneNumber(value);
	if (!readNonEmptyLine("Darkest secret: ", value))
		return (false);
	contact.setDarkestSecret(value);
	phonebook.addContact(contact);
	std::cout << "Contact saved." << std::endl;
	return (true);
}

static void printContactDetails(const Contact &contact)
{
	std::cout << "First name: " << contact.getFirstName() << std::endl;
	std::cout << "Last name: " << contact.getLastName() << std::endl;
	std::cout << "Nickname: " << contact.getNickname() << std::endl;
	std::cout << "Phone number: " << contact.getPhoneNumber() << std::endl;
	std::cout << "Darkest secret: " << contact.getDarkestSecret() << std::endl;
}

static bool searchContacts(const PhoneBook &phonebook)
{
	if (phonebook.getCount() == 0)
	{
		std::cout << "PhoneBook is empty." << std::endl;
		return (true);
	}
	std::cout << std::setw(10) << std::right << "index" << "|";
	std::cout << std::setw(10) << std::right << "first name" << "|";
	std::cout << std::setw(10) << std::right << "last name" << "|";
	std::cout << std::setw(10) << std::right << "nickname" << std::endl;
	for (int i = 0; i < phonebook.getCount(); i++)
	{
		std::cout << std::setw(10) << std::right << i << "|";
		printColumn(phonebook.getContact(i)->getFirstName());
		std::cout << "|";
		printColumn(phonebook.getContact(i)->getLastName());
		std::cout << "|";
		printColumn(phonebook.getContact(i)->getNickname());
		std::cout << std::endl;
	}
	std::cout << "Index: ";
	std::string indexInput;
	if (!std::getline(std::cin, indexInput))
		return (false);
	std::istringstream stream(indexInput);
	int index = -1;
	char extra;
	if (!(stream >> index) || (stream >> extra) || !phonebook.getContact(index))
	{
		std::cout << "Invalid index." << std::endl;
		return (true);
	}
	printContactDetails(*phonebook.getContact(index));
	return (true);
}

int main(void)
{
	PhoneBook phonebook;
	std::string command;

	while (true)
	{
		std::cout << "Command (ADD, SEARCH, EXIT): ";
		if (!std::getline(std::cin, command))
			break;
		for (std::string::size_type i = 0; i < command.length(); ++i)
			command[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[i])));
		if (command == "EXIT")
			break;
		if (command == "ADD")
		{
			if (!addContact(phonebook))
				break;
		}
		else if (command == "SEARCH")
		{
			if (!searchContacts(phonebook))
				break;
		}
	}
	return (0);
}