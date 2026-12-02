#include "ez/components/physics/BoxCollider.h"

ez::components::physics::BoxCollider::BoxCollider(GameObject* owner) : Rigidbody(owner)
{
	sf_rect.setSize({ 1.f,1.f });
}

void ez::components::physics::BoxCollider::SetScale(maths::TVecteur2<float>& scale)
{
	m_transform.m_scale = scale;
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

	tr.m_position = m_owner->GetTransform().m_position + m_transform.m_position;
	tr.m_rotation = m_owner->GetTransform().m_rotation + m_transform.m_rotation;
	tr.m_scale = { m_owner->GetTransform().m_scale.x * m_transform.m_scale.x,  m_owner->GetTransform().m_scale.y * m_transform.m_scale.y };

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

bool ez::components::physics::BoxCollider::CheckCollisionAABB(GameObject& other)
{
	auto* box = other.GetComponent<BoxCollider>();

	if (!isActive || !box)
	{
		return false;
	}

	auto& m_transform = m_rect.GetTansform();
	auto& t_transform = box->m_rect.GetTansform();
	
	auto& m_tab = m_rect.GetListeVertices();
	auto& t_tab = box->m_rect.GetListeVertices();

	bool top_r_l = m_tab[1].x > t_tab[0].x;
	bool top_l_r = m_tab[0].x < t_tab[1].x;

	bool bottom_r_l = m_tab[3].y > t_tab[0].y;
	bool bottom_l_r = m_tab[0].y < t_tab[2].y;

	bool res = top_r_l && top_l_r && bottom_r_l && bottom_l_r;

	return res;
}