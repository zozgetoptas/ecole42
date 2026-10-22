#ifndef FIXED_HPP
# define FIXED_HPP

# include <iostream>

class Fixed
{
    public:
        Fixed(void);
        Fixed(int const value);
        Fixed(float const value);
        Fixed(Fixed const &other);
        Fixed &operator=(Fixed const &other);
        ~Fixed(void);
        float toFloat(void) const;
        int toInt(void) const;
        int getRawBits(void) const;
        void setRawBits(int const raw);

    private:
        int _rawBits;
        static const int _fractionalBits = 8;
};

std::ostream &operator<<(std::ostream &output, Fixed const &value);

#endif