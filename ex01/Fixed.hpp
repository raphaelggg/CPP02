#ifndef FIXED_H
#define FIXED_H

#include <iostream>

class Fixed{
	private:
	int _storeFixed;
	static const int _storeBits = 8;

	public:
	Fixed(void);
	Fixed(const int value);
	Fixed(const float value);
	Fixed(const Fixed &other);
	Fixed &operator=(const Fixed &other);
	~Fixed(void);

	int getRawBits(void)const;
	void setRawBits(int const raw);

	float toFloat(void) const;
	int toInt(void)const;
};

std::ostream &operator<<(std::ostream &out, const Fixed &fixed);

#endif