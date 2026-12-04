#pragma once

namespace maths
{
	// Constructor - Desctructor
	template<NumberT T>
	TVecteur2<T>::TVecteur2() : TVecteur<T, 2>(), x(this->m_vec[0]), y(this->m_vec[1]) {}

	template<NumberT T>
	TVecteur2<T>::TVecteur2(const T& _x, const T& _y) : TVecteur2<T>()
	{
		this->m_vec[0] = _x;
		this->m_vec[1] = _y;
	}

	template<NumberT T>
	TVecteur2<T>::TVecteur2(const TVecteur2<T>& other) : TVecteur2<T>()
	{
		for (size_t i = 0; i < 2; i++)
		{
			this->m_vec[i] = other.m_vec[i];
		}
	}

	template<NumberT T>
	TVecteur2<T>::TVecteur2(const TVecteur<T,2>& other) : TVecteur2<T>()
	{
		for (size_t i = 0; i < 2; i++)
		{
			this->m_vec[i] = other[i];
		}
	}

	template<NumberT T>
	TVecteur2<T>::TVecteur2(const TMatrix<T, 2, 1>& other) : TVecteur<T, 2>(other), x(this->m_vec[0]), y(this->m_vec[1])
	{
	}

	template<NumberT T>
	TVecteur2<T>::TVecteur2(const sf::Vector2<T>& other) : TVecteur2<T>()
	{
		this->m_vec[0] = other.x;
		this->m_vec[1] = other.y;
	}

	// Operator
	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::operator=(const TVecteur2<T>& other)
	{
		TVecteur<T,2>::operator=(other);
		return *this;
	}

	template<NumberT T>
	TVecteur<T, 2>& TVecteur2<T>::operator=(const TMatrix<T, 2, 1>& other)
	{
		TVecteur<T, 2>::operator=(other);
		return *this;
	}

	template<NumberT T>
	TVecteur2<T>::operator TVecteur<T, 2>()
	{
		TVecteur<T, 2> res = { x,y };
		return res;
	}

	template<NumberT T>
	TVecteur2<T>::operator sf::Vector2f()
	{
		return sf::Vector2f(x, y);
	}

	//template<NumberT T>
	//TVecteur2<T> TVecteur2<T>::operator+(const TVecteur2<T>& other)
	//{
	//	return TVecteur<T, 2>::operator+(other);
	//}

	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::operator+=(const TVecteur2<T>& other)
	{
		TVecteur<T, 2>::operator+=(other);
		return *this;
	}

	template<NumberT T>
	TVecteur2<T> TVecteur2<T>::operator-(const TVecteur2<T>& other)
	{
		return TVecteur<T, 2>::operator-(other);
	}

	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::operator-=(const TVecteur2<T>& other)
	{
		TVecteur<T, 2>::operator-=(other);
		return *this;
	}

	template<NumberT T>
	TVecteur2<T> TVecteur2<T>::operator*(const T& other)
	{
		return TVecteur<T, 2>::operator*(other);
	}

	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::operator*=(const T& other)
	{
		TVecteur<T, 2>::operator*=(other);
		return *this;
	}

	template<NumberT T>
	TVecteur2<T> TVecteur2<T>::operator/(const T& other)
	{
		return TVecteur<T, 2>::operator/(other);
	}

	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::operator/=(const T& other)
	{
		TVecteur<T, 2>::operator/=(other);
		return *this;
	}

	template<NumberT T>
	bool TVecteur2<T>::operator==(const TVecteur2<T>& other)
	{
		return TVecteur<T, 2>::operator==(other);
	}

	template<NumberT T>
	bool TVecteur2<T>::operator!=(const TVecteur2<T>& other)
	{
		return TVecteur<T, 2>::operator!=(other);
	}

	// Function
	template<NumberT T>
	T TVecteur2<T>::CrossProduct(const TVecteur2<T>& other)
	{
		T res = T();
		res = x * other.y - y * other.x;
		return res;
	}

	template<NumberT T>
	TVecteur2<T>& TVecteur2<T>::Rotate(float angle)
	{
		auto rad = maths::DegreeToRad(angle);
		
		float _x = x;
		float _y = y;
		
		x = _x * std::cos(rad) - _y * std::sin(rad);
		y = _x * std::sin(rad) + _y * std::cos(rad);

		return *this;
	}
}
