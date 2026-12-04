#include "ez/components/physics/2D/BoxCollider2D.h"

ez::components::physics::BoxCollider2D::BoxCollider2D(GameObject* owner) : Rigidbody2D(owner)
{
	sf_rect.setSize({ 1.f,1.f });
}

void ez::components::physics::BoxCollider2D::SetScale(maths::TVecteur2<float>& scale)
{
	m_transform.m_scale = scale;
}

maths::Rectangle<float>& ez::components::physics::BoxCollider2D::GetShape()
{
	return m_rect;
}

data::Transform2D& ez::components::physics::BoxCollider2D::GetTransform()
{
	return m_transform;
}

bool ez::components::physics::BoxCollider2D::OnTriggerEnter(GameObject& other)
{
	return false;
}


void ez::components::physics::BoxCollider2D::Update(float dt, systeme::Systeme& m_systeme)
{
	data::Transform2D tr;

	tr = m_owner->GetTransform() + m_transform;

	m_rect.UpdateTransform(tr);

	/*std::cout << m_owner->GetName() << std::endl;
	for (auto& v : m_rect.GetVertices())
	{
		std::cout << v << " ";
	}
	std::cout << std::endl;*/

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

void ez::components::physics::BoxCollider2D::Render(sf::RenderWindow& m_window)
{
	if (debug)
	{
		m_window.draw(sf_rect);
	}
}

void ez::components::physics::BoxCollider2D::Imgui()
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