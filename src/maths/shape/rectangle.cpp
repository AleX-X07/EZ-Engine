#include "maths/shape/rectangle.h"

template<NumberT T>
maths::Rectangle::Rectangle(TVecteur2<T> size)
{
}

void maths::Rectangle::SetPosition(TVecteur2<T>& pos)
{
	Vertex<T> top_left = { m_pos.x - m_size.x / 2.f , m_pos.y + m_size.y / 2.f };
	Vertex<T> top_right = { m_pos.x + m_size.x / 2.f , m_pos.y + m_size.y / 2.f };
	Vertex<T> bottom_left = { m_pos.x - m_size.x / 2.f , m_pos.y - m_size.y / 2.f };
	Vertex<T> bottom_right = { m_pos.x + m_size.x / 2.f , m_pos.y - m_size.y / 2.f };
	m_pos = pos;
}

void maths::Rectangle::SetSize(TVecteur2<T>& size)
{
	Vertex<T> top_left = { m_pos.x - m_size.x / 2.f , m_pos.y + m_size.y / 2.f };
	Vertex<T> top_right = { m_pos.x + m_size.x / 2.f , m_pos.y + m_size.y / 2.f };
	Vertex<T> bottom_left = { m_pos.x - m_size.x / 2.f , m_pos.y - m_size.y / 2.f };
	Vertex<T> bottom_right = { m_pos.x + m_size.x / 2.f , m_pos.y - m_size.y / 2.f };
	m_size = size;
}

maths::TVecteur2<T>& maths::Rectangle::GetPosition()
{
	return m_pos;
}

maths::TVecteur2<T>& maths::Rectangle::GetSize()
{
	return m_size;
}
