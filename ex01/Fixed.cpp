#include "Fixed.hpp"

#include <iostream>
#include <cmath>

Fixed::Fixed(void) : _storeFixed(0){
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int value) : _storeFixed(value << _storeBits){
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float value) : _storeFixed(roundf(value * (1 << _storeBits))){
	std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other){
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed &Fixed::operator=(const Fixed &other){
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other){
		_storeFixed = other.getRawBits();
	}
	return (*this);
}

Fixed::~Fixed(void){
	std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits(void) const{
	return (_storeFixed);
}

void Fixed::setRawBits(int const raw){
	_storeFixed = raw;
}

float Fixed::toFloat(void) const{
	return ((float)_storeFixed / (1 << _storeBits)); 
}

int Fixed::toInt(void) const{
	return (_storeFixed >> _storeBits);
}

std::ostream &operator<<(std::ostream &out, const Fixed &fixed){
	out << fixed.toFloat();
	return (out);
}