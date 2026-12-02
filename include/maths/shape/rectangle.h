#pragma once
#include <vector>

#include <maths/vecteur/vecteur2d.h>

#include <maths/globals.h>

#include <data/Transform.h>

namespace maths
{
	template<NumberT T>
	class Rectangle
	{
	private:
		data::Transform2D m_tranform;

		std::vector<TVecteur2<T>> vertices;

	public:
		Rectangle();
		~Rectangle() = default;

		void UpdateTransform(data::Transform2D& transform);

		std::vector<TVecteur2<T>>& GetListeVertices();
		data::Transform2D& GetTansform();

	private:
		void Rotate();
		void UpdateLocalVertices();
		void UpdateVertices();
	};
}

#include "rectangle.inl"
