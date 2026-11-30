#include "ez/components/graphics/renderer.h"

#include <ez/GameObject.h>

ez::components::graphics::Renderer::Renderer(GameObject* owner) : Component(owner), m_texture(nullptr), m_color({ 255,255,255,255 })
{
	m_rect.setSize(m_size);
	m_rect.setOrigin(m_size / 2.0f);
	m_rect.setPosition(m_owner->GetTransform().m_position);

	m_rect.setFillColor(m_color);
}

void ez::components::graphics::Renderer::SetTexture(const std::string& path)
{
	m_path = path;

	m_texture = new sf::Texture();

	bool load = m_texture->loadFromFile(path);

	if (!load)
	{
		delete m_texture;
		m_texture = nullptr;
	}
	else
	{
		texture = true;
		m_rect.setFillColor({ 255,255,255,255 });
		m_rect.setTexture(m_texture);
	}
}

void ez::components::graphics::Renderer::SetColor(const sf::Color& color)
{
	m_color = color;
	m_rect.setFillColor(m_color);
}

const sf::Texture* ez::components::graphics::Renderer::GetTexture() const
{
	return m_texture;
}

const sf::Color& ez::components::graphics::Renderer::GetColor() const
{
	return m_color;
}

const sf::RectangleShape& ez::components::graphics::Renderer::GetRect() const
{
	return m_rect;
}

void ez::components::graphics::Renderer::Update(float dt, systeme::Systeme& m_systeme)
{
	auto& scale = m_owner->GetTransform().m_scale;
	sf::Vector2f size = { m_size.x * scale.x, m_size.y * scale.y };

	m_rect.setPosition(m_owner->GetTransform().m_position);
	m_rect.setSize(size);
	m_rect.setOrigin(size / 2.0f);
}

void ez::components::graphics::Renderer::Render(sf::RenderWindow& m_window)
{
	if (visible)
	{
		if (!texture)
		{
			m_rect.setTexture(nullptr);
		}
		m_window.draw(m_rect);
	}
}

void ez::components::graphics::Renderer::Imgui()
{

	if (ImGui::TreeNode("Renderer"))
	{
		ImGui::Checkbox("Visibility", &visible);
		if (m_texture)
		{
			ImGui::Checkbox("Texture", &texture);
			if (texture && !m_path.empty())
			{
				SetTexture(m_path);
			}
			ImGui::Text("Texture : %s", m_path.c_str());
		}
		else
		{
			ImGui::TextDisabled("Texture : aucune");
		}

		ImGui::Checkbox("Color", &color);
		if (color)
		{
			std::uint8_t tab[4] = { m_color.r, m_color.g, m_color.b, m_color.a };
			ImGui::DragScalarN("Color :", ImGuiDataType_U8, tab, 4, 1.0f);
			m_color = sf::Color({ tab[0],tab[1], tab[2], tab[3] });
			m_rect.setFillColor(m_color);
		}

		ImGui::TreePop();
	}
}
