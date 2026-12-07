#pragma once
#include <vector>

#include <maths/globals.h>
#include <maths/vecteur/vecteur2d.h>
#include <data/Transform.h>

namespace maths
{

	template<NumberT T>
	class Rectangle
	{
	private:
		data::Transform2D m_tranform;

		std::vector<TVecteur2<T>> vertices;
		std::vector<TVecteur2<T>> edges;
		std::vector<TVecteur2<T>> normales;

	public:
		Rectangle();
		~Rectangle() = default;

		void UpdateVertices(data::Transform2D& tr);
		void UpdateTransform(data::Transform2D& transform);

		std::vector<TVecteur2<T>>& GetVertices();
		std::vector<TVecteur2<T>>& GetEdges();
		std::vector<TVecteur2<T>>& GetNormales();
		data::Transform2D& GetTansform();
		
		int GetIndexVertices(maths::TVecteur2<float>& vertice);
		int GetIndexEdges(maths::TVecteur2<float>& edge);
		int GetIndexNormales(maths::TVecteur2<float>& normal);
	};
}

#include "rectangle.inl"
