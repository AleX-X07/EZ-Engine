#include "ez/GameScene.h"

#include <imgui/imgui.h>
#include <imgui/imgui-SFML.h>

#include <systeme/Systeme.h>
#include <ez/components/graphics/renderer.h>



ez::GameScene::GameScene(const std::string& name, sf::RenderWindow& window) : m_name(name), m_window(window)
{
}

ez::GameScene::~GameScene()
{
	for (auto& obj : m_objects)
	{
		delete obj;
		obj = nullptr;
	}
	m_objects.clear();
}

ez::GameObject* ez::GameScene::AddObject(const std::string& name)
{
	GameObject* n_obj = new GameObject(*this, name);
	m_objects.push_back(n_obj);
	return n_obj;
}

void ez::GameScene::SortForRender()
{
	m_render.clear();
	for (auto* obj : m_objects)
	{
		m_render[obj->GetOrder()].push_back(obj);
	}
}

void ez::GameScene::Update(float dt, systeme::Systeme& m_systeme)
{
	if (!m_objects.empty())
	{
		for (auto& obj : m_objects)
		{
			ImGui::Begin("Inspector");
			obj->Update(dt, m_systeme);
			ImGui::End();
		}	
	}
}

void ez::GameScene::Render(sf::RenderWindow& m_window)
{
	if (!sort)
	{
		SortForRender();
		sort = true;
	}
	for (auto& [order, comps] : m_render)
	{
		for (auto* comp : comps)
		{
			comp->Render(m_window);
		}
	}
}

ez::GameObject* ez::GameScene::GetObject(const std::string& name)
{
	if (!m_objects.empty())
	{
		for (auto& obj : m_objects)
		{
			if (obj->GetName() == name)
			{
				return obj;
			}
		}
	}
	return nullptr;
}

const std::string& ez::GameScene::GetName() const
{
	return m_name;
}

std::vector<ez::GameObject*>& ez::GameScene::GetListObject()
{
	return m_objects;
}

sf::RenderWindow& ez::GameScene::GetWindow()
{
	return m_window;
}
