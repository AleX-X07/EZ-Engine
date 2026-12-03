#include "ez/Component.h"

ez::Component::Component(GameObject* owner) : m_owner(owner)
{
}

ez::GameObject* ez::Component::GetOwner()
{
    return m_owner;
}

void ez::Component::Update(float dt, systeme::Systeme& m_systeme)
{
}

void ez::Component::Render(sf::RenderWindow& m_window)
{
}

void ez::Component::Imgui()
{
}

void ez::Component::ImguiTransform(data::Transform2D& transform)
{
	if (ImGui::TreeNode("Transform"))
	{
		ImGui::DragFloat2("Position", &transform.m_position.x, 1.0f);
		ImGui::DragFloat2("Scale", &transform.m_scale.x, 0.01f, 0.0f, ImGuiSliderFlags_AlwaysClamp);
		if (ImGui::DragFloat("Orientation", &transform.m_rotation, 1.0f, 0.0f, 360.0f))
		{
			transform.SetRotation(transform.m_rotation);
		}
		ImGui::TreePop();
	}
}
