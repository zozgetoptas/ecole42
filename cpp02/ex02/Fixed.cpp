#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed(void) : _rawBits(0) {}

Fixed::Fixed(int const value) : _rawBits(value << _fractionalBits) {}

Fixed::Fixed(float const value)
    : _rawBits(static_cast<int>(roundf(value * (1 << _fractionalBits)))) {}

Fixed::Fixed(Fixed const &other) : _rawBits(other._rawBits) {}

Fixed &Fixed::operator=(Fixed const &other)
{
    if (this != &other)
        _rawBits = other._rawBits;
    return *this;
}

Fixed::~Fixed(void) {}

float Fixed::toFloat(void) const
{
    return static_cast<float>(_rawBits) / (1 << _fractionalBits);
}

int Fixed::toInt(void) const
{
    return _rawBits >> _fractionalBits;
}

int Fixed::getRawBits(void) const
{
    return _rawBits;
}

void Fixed::setRawBits(int const raw)
{
    _rawBits = raw;
}

bool Fixed::operator>(Fixed const &other) const { return _rawBits > other._rawBits; }
bool Fixed::operator<(Fixed const &other) const { return _rawBits < other._rawBits; }
bool Fixed::operator>=(Fixed const &other) const { return _rawBits >= other._rawBits; }
bool Fixed::operator<=(Fixed const &other) const { return _rawBits <= other._rawBits; }
bool Fixed::operator==(Fixed const &other) const { return _rawBits == other._rawBits; }
bool Fixed::operator!=(Fixed const &other) const { return _rawBits != other._rawBits; }

Fixed Fixed::operator+(Fixed const &other) const
{
    Fixed result;
    result._rawBits = _rawBits + other._rawBits;
    return result;
}

Fixed Fixed::operator-(Fixed const &other) const
{
    Fixed result;
    result._rawBits = _rawBits - other._rawBits;
    return result;
}

Fixed Fixed::operator*(Fixed const &other) const
{
    Fixed result;
    result._rawBits = static_cast<int>((static_cast<long long>(_rawBits)
        * other._rawBits) >> _fractionalBits);
    return result;
}

Fixed Fixed::operator/(Fixed const &other) const
{
    Fixed result;
    result._rawBits = static_cast<int>((static_cast<long long>(_rawBits)
        << _fractionalBits) / other._rawBits);
    return result;
}

Fixed &Fixed::operator++(void)
{
    ++_rawBits;
    return *this;
}

Fixed Fixed::operator++(int)
{
    Fixed previous(*this);
    ++_rawBits;
    return previous;
}

Fixed &Fixed::operator--(void)
{
    --_rawBits;
    return *this;
}

Fixed Fixed::operator--(int)
{
    Fixed previous(*this);
    --_rawBits;
    return previous;
}

Fixed &Fixed::min(Fixed &first, Fixed &second)
{
    if (first < second)
        return first;
    else
        return second;
}

Fixed const &Fixed::min(Fixed const &first, Fixed const &second)
{
    if (first < second)
        return first;
    else
        return second;
}

Fixed &Fixed::max(Fixed &first, Fixed &second)
{
    if (first > second)
        return first;
    else
        return second;
}

Fixed const &Fixed::max(Fixed const &first, Fixed const &second)
{
    if (first > second)
        return first;
    else
        return second;
}

std::ostream &operator<<(std::ostream &output, Fixed const &value)
{
    output << value.toFloat();
    return output;
}