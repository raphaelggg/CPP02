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

int Fixed::toInt(void) const{
	return (_storeFixed >> _storeBits);
}

float Fixed::toFloat(void) const{
	return ((float)_storeFixed / (1 << _storeBits)); 
}

bool Fixed::operator>(const Fixed &other) const{
	return (_storeFixed > other._storeFixed);
}

bool Fixed::operator<(const Fixed &other) const{
	return (_storeFixed < other._storeFixed);
}

bool Fixed::operator>=(const Fixed &other) const{
	return (_storeFixed >= other._storeFixed);
}

bool Fixed::operator<=(const Fixed &other) const{
	return (_storeFixed <= other._storeFixed);
}

bool Fixed::operator==(const Fixed &other) const{
	return (_storeFixed == other._storeFixed);
}

bool Fixed::operator!=(const Fixed &other) const{
	return (_storeFixed != other._storeFixed);
}

Fixed Fixed::operator+(const Fixed &other) const{
	Fixed local;
	local.setRawBits(_storeFixed + other._storeFixed);
	return (local);
}

Fixed Fixed::operator-(const Fixed &other) const{
	Fixed local;
	local.setRawBits(_storeFixed - other._storeFixed);
	return (local);
}

Fixed Fixed::operator/(const Fixed &other) const{
	Fixed local;
	local.setRawBits((_storeFixed << _storeBits) / other._storeFixed);
	return (local);
}

Fixed Fixed::operator*(const Fixed &other) const{
	Fixed local;
	local.setRawBits((_storeFixed * other._storeFixed) >> _storeBits);
	return (local);
}

Fixed &Fixed::operator++(void){
	_storeFixed += 1;
	return (*this);
}

Fixed Fixed::operator++(int){
	Fixed old(*this);
	_storeFixed += 1;
	return (old);
}

Fixed &Fixed::operator--(void){
	_storeFixed -= 1;
	return (*this);
}

Fixed Fixed::operator--(int){
	Fixed old(*this);
	_storeFixed -= 1;
	return (old);
}

Fixed &Fixed::min(Fixed &a, Fixed &b){
	if (a <= b)
		return (a);
	else
		return (b);
}

Fixed const &Fixed::min(const Fixed &a, const Fixed &b){
	if (a <= b)
		return (a);
	else
		return (b);
}

Fixed &Fixed::max(Fixed &a, Fixed &b){
	if (a >= b)
		return (a);
	else
		return (b);
}

Fixed const &Fixed::max(const Fixed &a, const Fixed &b){
	if (a >= b)
		return (a);
	else
		return (b);
}

std::ostream &operator<<(std::ostream &out, const Fixed &fixed){
	out << fixed.toFloat();
	return (out);
}