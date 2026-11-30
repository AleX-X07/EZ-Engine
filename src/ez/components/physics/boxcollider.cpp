#include "ez/components/physics/BoxCollider.h"

ez::components::physics::BoxCollider::BoxCollider(GameObject* owner) : Rigidbody(owner)
{
}

void ez::components::physics::BoxCollider::SetSize(maths::TVecteur2<float>& size)
{
	m_rect.SetSize(size);
}

maths::Rectangle& ez::components::physics::BoxCollider::GetRectangle()
{
	return m_rect;
}

bool ez::components::physics::BoxCollider::OnTriggerEnter(GameObject& other)
{
	return false;
}


void ez::components::physics::BoxCollider::Update(float dt, systeme::Systeme& m_systeme)
{
	auto& transform = m_owner->GetTransform();

	auto n_size = maths::TVecteur2{ m_size.x * transform.m_scale.x, m_size.y* transform.m_scale.y };

	m_rect.SetPosition(m_owner->GetTransform().m_position);
	m_rect.SetSize(n_size);

	if (debug)
	{
		debug_rect.setFillColor(sf::Color::Transparent);
		debug_rect.setOutlineColor(sf::Color::Green);
		debug_rect.setOutlineThickness(2.f);
		debug_rect.setPosition(m_rect.GetPosition());
		auto size = m_rect.GetSize();
		debug_rect.setSize(size);
		debug_rect.setOrigin(size / 2.f);
	}
}

void ez::components::physics::BoxCollider::Render(sf::RenderWindow& m_window)
{
	if (debug)
	{
		m_window.draw(debug_rect);
	}
}

void ez::components::physics::BoxCollider::Imgui()
{
	if (ImGui::TreeNode("BoxCollider"))
	{
		ImGui::Checkbox("Debug",&debug);
		float tab[2] = { m_size.x, m_size.y };
		if (ImGui::DragFloat2("Size", tab, 0.01f, 0.f, 100.f))
		{
			m_size = { tab[0], tab[1] };
		}
		ImGui::TreePop();
	}
}

bool ez::components::physics::BoxCollider::CheckCollisionAABB(GameObject& other)
{
	auto* target_box = other.GetComponent<BoxCollider>();

	if (target_box)
	{
		auto pos_b = target_box->m_rect.GetPosition();
		auto size_b = target_box->m_rect.GetSize();

		auto m_pos = m_rect.GetPosition();
		auto m_size = m_rect.GetSize();

		size_b = { std::abs(size_b.x), std::abs(size_b.y) };
		m_size = { std::abs(m_size.x), std::abs(m_size.y) };

		auto pos_b_x = pos_b.x - size_b.x / 2;
		auto pos_b_y = pos_b.y - size_b.y / 2;

		auto m_pos_x = m_pos.x - m_size.x / 2;
		auto m_pos_y = m_pos.y - m_size.y / 2;

		return m_pos_x + m_size.x > pos_b_x &&
			m_pos_x < pos_b_x + size_b.x &&
			m_pos_y + m_size.y > pos_b_y &&
			m_pos_y < pos_b_y + size_b.y;
	}
	return false;
}