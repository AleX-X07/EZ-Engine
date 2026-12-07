#pragma once

#include <data/Transform.h>
#include "rectangle.h"

namespace maths
{
	template<NumberT T>
	Rectangle<T>::Rectangle()
	{
		for (size_t i = 0; i < 4; i++)
		{
			vertices.push_back(TVecteur2<T>());
			edges.push_back(TVecteur2<T>());
			normales.push_back(TVecteur2<T>());
		}
		UpdateVertices(m_tranform);
	};

	template<NumberT T>
	void Rectangle<T>::UpdateVertices(data::Transform2D& tr)
	{
		auto size = tr.m_scale;
		// top left, top right, bottom right, bottom left  
		vertices[0] = { -size.x * 0.5f, -size.y * 0.5f };
		vertices[1] = { size.x * 0.5f, -size.y * 0.5f };
		vertices[2] = { size.x * 0.5f, size.y * 0.5f };
		vertices[3] = { -size.x * 0.5f, size.y * 0.5f };

		for (auto& v : vertices)
		{
			v.Rotate(tr.m_rotation);
			auto val = v + tr.m_position;
			v = val;
		}

		for (size_t i = 0; i < vertices.size(); i++)
		{
			TVecteur2<T> p1 = vertices[i];
			TVecteur2<T> p2 = vertices[(i + 1) % vertices.size()];
			TVecteur2<T> edge = p2 - p1;
			edges[i] = edge;
			TVecteur2<T> val = edge.Normalize();
			normales[i] = { val.y,-val.x };
		}
	}

	template<NumberT T>
	void Rectangle<T>::UpdateTransform(data::Transform2D& other)
	{	 
		data::Transform2D tr = m_tranform + other;
		UpdateVertices(tr);
	}

	template<NumberT T>
	std::vector<TVecteur2<T>>& Rectangle<T>::GetVertices()
	{
		return vertices;
	}

	template<NumberT T>
	std::vector<TVecteur2<T>>& Rectangle<T>::GetEdges()
	{
		return edges;
	}

	template<NumberT T>
	std::vector<TVecteur2<T>>& Rectangle<T>::GetNormales()
	{
		return normales;
	}

	template<NumberT T>
	data::Transform2D& Rectangle<T>::GetTansform()
	{
		return m_tranform;
	}

	template <NumberT T>
	int Rectangle<T>::GetIndexVertices(maths::TVecteur2<float>& vertice)
	{
		int index = -1;
		for (auto& v : vertice)
		{
			if (v == vertice)
			{
				break;
			}
			index++;
		}
		return index;
	}

	template <NumberT T>
	int Rectangle<T>::GetIndexEdges(maths::TVecteur2<float>& edge)
	{
		int index = -1;
		for (auto& e : edges)
		{
			if (e == edge)
			{
				break;
			}
			index++;
		}
		return index;
	}

	template <NumberT T>
	int Rectangle<T>::GetIndexNormales(maths::TVecteur2<float>& normal)
	{
		int index = -1;
		for (auto& n : normales)
		{
			if (n == normal)
			{
				break;
			}
			index++;
		}
		return index;
	}
}
