#include "ez/data/Transform.h"

ez::data::Transform2D ez::data::Transform2D::operator+(const Transform2D& other)
{
    Transform2D tr;
    tr.m_position = m_position + other.m_position;
    tr.m_rotation = m_rotation + other.m_rotation;
    tr.m_scale = { m_scale.x * other.m_scale.x, m_scale.y * other.m_scale.y };
    return tr;
}

ez::data::Transform2D& ez::data::Transform2D::operator+=(const Transform2D& other)
{
    *this = *this + other;
    return *this;
}

void ez::data::Transform2D::Rotate(float angle)
{
    m_rotation += angle;
}

void ez::data::Transform2D::SetRotation(float angle)
{
    m_rotation = angle;
}

