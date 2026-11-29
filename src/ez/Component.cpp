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
