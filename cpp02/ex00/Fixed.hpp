#ifndef FIXED_HPP
# define FIXED_HPP

class Fixed
{
    public:
        Fixed(void);
        Fixed(Fixed const &other);
        Fixed &operator=(Fixed const &other);
        ~Fixed(void);

        int getRawBits(void) const;
        void setRawBits(int const raw);

    private:
        int _rawBits;
        static const int _fractionalBits = 8;
};

#endif