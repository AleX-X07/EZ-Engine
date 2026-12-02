#include <data/Transform.h>
#include "rectangle.h"
#pragma once

namespace maths
{
	template<NumberT T>
	Rectangle<T>::Rectangle()
	{
		for (size_t i = 0; i < 4; i++)
		{
			vertices.push_back(TVecteur2<T>());
		}
		UpdateLocalVertices();
	};

	template<NumberT T>
	void Rectangle<T>::UpdateLocalVertices()
	{
		auto size = m_tranform.m_scale;
		vertices[0] = { -size.x, -size.y };
		vertices[1] = { size.x, -size.y };
		vertices[2] = { size.x, -size.y };
		vertices[3] = { size.x, size.y };
	}

	template<NumberT T>
	void Rectangle<T>::UpdateVertices()
	{
		// top left, top right, bottom left, bottom right  
		auto size = m_tranform.m_scale;
		vertices[0] = { -size.x, -size.y };
		vertices[1] = { size.x, -size.y };
		vertices[2] = { -size.x, size.y };
		vertices[3] = { size.x, size.y };

		for (auto& v : vertices)
		{
			v.Rotate(m_tranform.m_rotation);
		}
	}

	template<NumberT T>
	void Rectangle<T>::UpdateTransform(data::Transform2D& other)
	{	
		UpdateVertices();
		if (m_tranform.m_scale == other.m_scale)
		{
			m_tranform = other;
			return;
		}
		m_tranform = other;
		UpdateLocalVertices();
	}

	template<NumberT T>
	std::vector<TVecteur2<T>>& Rectangle<T>::GetListeVertices()
	{
		return vertices;
	}
	template<NumberT T>
	data::Transform2D& Rectangle<T>::GetTansform()
	{
		return m_tranform;
	}
}