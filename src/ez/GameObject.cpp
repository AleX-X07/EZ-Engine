#include "ez/GameObject.h"

#include <systeme/Systeme.h>

#include <ez/GameScene.h>


ez::GameObject::GameObject(GameScene& current_scene, const std::string& name) : m_name(name), m_current_scene(current_scene)
{
}

ez::GameObject::~GameObject()
{
	for (auto& comp : m_components)
	{
		delete comp;
		comp = nullptr;
	}
}

void ez::GameObject::SetOrder(int order)
{
	m_order = order;
}

int ez::GameObject::GetOrder()
{
	return m_order;
}

void ez::GameObject::Update(float dt, systeme::Systeme& m_systeme)
{
	for (auto& comp : m_components)
	{
		if (comp)
		{
			comp->Update(dt, m_systeme);
		}
	}
	Imgui();
}

void ez::GameObject::Render(sf::RenderWindow& m_window)
{
	for (auto& comp : m_components)
	{
		if (comp)
		{
			comp->Render(m_window);
		}
	}
}

void ez::GameObject::Imgui()
{
	ImGui::PushID(this);
	if (ImGui::TreeNode(m_name.c_str()))
	{
		ImGui::DragFloat2("Position", &m_transform.m_position.x, 1.0f);
		ImGui::DragFloat2("Scale", &m_transform.m_scale.x, 1.0f);

		ImGui::DragInt("Order", &m_order);

		if (ImGui::TreeNode("Components"))
		{
			for (auto* comp : m_components)
			{
				if (comp)
				{
					ImGui::PushID(comp);
					comp->Imgui();
					ImGui::PopID();
				}
			}
			ImGui::TreePop();
		}
		ImGui::TreePop();
	}
	ImGui::PopID();
}

const std::string& ez::GameObject::GetName() const
{
	return m_name;
}

data::Transform2D& ez::GameObject::GetTransform()
{
	return m_transform;
}
//
//maths::TVecteur2<float>& ez::GameObject::GetSize()
//{
//	return m_size;
//}