#pragma once
#include <SFML/System/Vector2.hpp>

#include <maths/vecteur/vecteur.h>

namespace maths
{
	template<NumberT T>
	class TVecteur2 : public TVecteur<T, 2>
	{
	public:
		T& x;
		T& y;

	public:
		// Constructor - Destructeur
		TVecteur2();
		TVecteur2(const T& _x, const T& _y);
		TVecteur2(const TVecteur2<T>& other);
		TVecteur2(const TVecteur<T,2>& other);
		TVecteur2(const TMatrix<T,2,1>& other);
		TVecteur2(const sf::Vector2<T>& other);

		// Operator
		TVecteur2<T>& operator=(const TVecteur2<T>& other);
		TVecteur<T, 2>& operator=(const TMatrix<T, 2, 1>& other);
		operator sf::Vector2f();
		operator TVecteur<T, 2>();

		//TVecteur2<T> operator+(const TVecteur2<T>& other);
		TVecteur2<T>& operator+=(const TVecteur2<T>& other);

		TVecteur2<T> operator-(const TVecteur2<T>& other);
		TVecteur2<T>& operator-=(const TVecteur2<T>& other);

		TVecteur2<T> operator*(const T& other);
		TVecteur2<T>& operator*=(const T& other);

		TVecteur2<T> operator/(const T& other);
		TVecteur2<T>& operator/=(const T& other);

		bool operator==(const TVecteur2<T>& other);
		bool operator!=(const TVecteur2<T>& other);

		// Function
		T CrossProduct(const TVecteur2<T>& other);
		TVecteur2<T>& Rotate(float angle);
	};
}

#include <maths/vecteur/vecteur2d.inl>