#include "ez/components/physics/BoxCollider.h"

ez::components::physics::BoxCollider::BoxCollider(GameObject* owner) : Rigidbody(owner)
{
	sf_rect.setSize({ 1.f,1.f });
}

void ez::components::physics::BoxCollider::SetScale(maths::TVecteur2<float>& scale)
{
	m_transform.m_scale = scale;
}

maths::Rectangle<float>& ez::components::physics::BoxCollider::GetShape()
{
	return m_rect;
}

data::Transform2D& ez::components::physics::BoxCollider::GetTransform()
{
	return m_transform;
}

bool ez::components::physics::BoxCollider::OnTriggerEnter(GameObject& other)
{
	return false;
}


void ez::components::physics::BoxCollider::Update(float dt, systeme::Systeme& m_systeme)
{
	data::Transform2D tr;

	tr = m_owner->GetTransform() + m_transform;

	m_rect.UpdateTransform(tr);

	if (debug)
	{
		sf_rect.setFillColor(sf::Color::Transparent);
		sf_rect.setOutlineColor(sf::Color::Green);
		sf_rect.setOutlineThickness(2.f);
		sf_rect.setPosition(tr.m_position);
		sf_rect.setSize(tr.m_scale);
		sf_rect.setOrigin(sf_rect.getSize() / 2.f);
		sf_rect.setRotation(sf::degrees(tr.m_rotation));
	}
}

void ez::components::physics::BoxCollider::Render(sf::RenderWindow& m_window)
{
	if (debug)
	{
		m_window.draw(sf_rect);
	}
}

void ez::components::physics::BoxCollider::Imgui()
{
	if (ImGui::TreeNode("BoxCollider"))
	{
		ImguiTransform(m_transform);
		ImGui::Checkbox("Active", &isActive);
		ImGui::Checkbox("Static", &isStatic);
		ImGui::Checkbox("Trigger", &isTrigger);
		ImGui::Checkbox("Debug",&debug);
		ImGui::TreePop();
	}
}