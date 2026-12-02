#include "ez/components/graphics/Camera.h"

#include <ez/GameObject.h>
#include <ez/GameScene.h>

ez::components::graphics::Camera::Camera(GameObject* owner) : Component(owner), m_target(nullptr)
{
	m_view.setCenter(m_owner->GetTransform().m_position);
}

void ez::components::graphics::Camera::SetCamera(const sf::Vector2f& size)
{
	m_view.setSize(size);
}

void ez::components::graphics::Camera::SetTarget(GameObject* target)
{
	m_target = target;
	strncpy_s(m_targetBuffer, target->GetName().c_str(), sizeof(m_targetBuffer) - 1);
	haveTarget = true;	
}

void ez::components::graphics::Camera::Update(float dt, systeme::Systeme& systeme)
{
	if (haveTarget)
	{
		m_owner->GetTransform() = m_target->GetTransform();
	}	
	m_view.setCenter(m_owner->GetTransform().m_position);
}

void ez::components::graphics::Camera::Render(sf::RenderWindow& m_window)
{
	m_window.setView(m_view);
}

void ez::components::graphics::Camera::Imgui()
{
	if (ImGui::TreeNode("Camera"))
	{
		ImGui::Checkbox("Active", &haveTarget);
		if (ImGui::InputText("Target", m_targetBuffer, sizeof(m_targetBuffer), ImGuiInputTextFlags_EnterReturnsTrue))
		{
			auto t = m_owner->GetCurrentScene().GetObject(std::string(m_targetBuffer));
			if (t)
			{
				m_target = t;
			} 
		}
		ImGui::TreePop();
	}
}
