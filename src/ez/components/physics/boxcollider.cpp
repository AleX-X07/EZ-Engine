#include "ez/components/physics/BoxCollider.h"

ez::components::physics::BoxCollider::BoxCollider(GameObject* owner) : Rigidbody(owner)
{
	m_rect.SetPosition(m_owner->GetTransform().m_position);
	auto size = m_rect.GetSize();
	auto scale = m_owner->GetTransform().m_scale;
	auto n_size = maths::TVecteur2{ size.x * scale.x, size.y * scale.y };
	m_rect.SetSize(n_size);
}

void ez::components::physics::BoxCollider::SetSize(maths::TVecteur2<float>& size)
{
	m_rect.SetSize(size);
}

maths::Rectangle& ez::components::physics::BoxCollider::GetRectangle()
{
	return m_rect;
}

//void ez::components::physics::BoxCollider::Debug()
//{
//	debug = true;
//	m_rect.setFillColor(sf::Color::Transparent);
//	m_rect.setOutlineColor(sf::Color::Green);
//	m_rect.setOutlineThickness(2.f);
//}

bool ez::components::physics::BoxCollider::OnTriggerEnter(GameObject& other)
{
	return false;
}


void ez::components::physics::BoxCollider::Update(float dt, systeme::Systeme& m_systeme)
{
	m_rect.SetPosition(m_owner->GetTransform().m_position);
}

void ez::components::physics::BoxCollider::Render(sf::RenderWindow& m_window)
{
	//if (debug)
	//{
	//	m_window.draw(m_rect);
	//}
}

bool ez::components::physics::BoxCollider::CheckCollisionAABB(GameObject& other)
{
	auto* target_box = other.GetComponent<BoxCollider>();

	if (target_box)
	{
		auto _target_pos = target_box->m_rect.GetPosition();
		auto _target_size = target_box->m_rect.GetSize();

		auto m_pos = m_rect.GetPosition();
		auto m_size = m_rect.GetSize();

		auto m_target_x = _target_pos.x - _target_size.x / 2;
		auto m_target_y = _target_pos.y - _target_size.y / 2;

		auto m_pos_x = m_pos.x - m_size.x / 2;
		auto m_pos_y = m_pos.y - m_size.y / 2;

		return m_pos_x + m_size.x > m_target_x &&
			m_pos_x < m_target_x + _target_size.x &&
			m_pos_y + m_size.y > m_target_y &&
			m_pos_y < m_target_y + _target_size.y;
	}
	return false;
}