#pragma once
#include <SFML/Graphics.hpp>

#include <imgui/imgui.h>
#include <imgui/imgui-SFML.h>

#include <systeme/Systeme.h>

#include <ez/data/Transform.h>

namespace ez
{
	class GameObject;

	class Component
	{
	protected:
		GameObject* m_owner = nullptr;

	public:
		Component(GameObject* owner);
		virtual ~Component() = default;

		GameObject* GetOwner();
		
		virtual void Update(float dt, systeme::Systeme& m_systeme);
		virtual void Render(sf::RenderWindow& m_window);
		virtual void Imgui();

		void ImguiTransform(data::Transform2D& transform);
	};
}