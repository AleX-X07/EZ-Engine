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
		
		// Function
		T CrossProduct(const TVecteur2<T>& other);
		TVecteur2<T>& Rotate(float angle);
	};
}

// template<maths::NumberT T>
// maths::TVecteur2<float> operator*(const T& other, const maths::TVecteur2<T>& _other);

// template <maths::NumberT T>
// maths::TVecteur2<float> operator*(const T& other, maths::TVecteur2<T>& _other)
// {
// 	return _other * other;
// }

#include <maths/vecteur/vecteur2d.inl>
