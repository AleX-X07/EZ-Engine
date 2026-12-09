#pragma once
#include <cmath>

#include <ez/components/physics/2D/Rigidbody2D.h>

namespace ez::components::physics
{
	class BoxCollider2D final : public Rigidbody2D
	{
	private:
		maths::Rectangle<float> m_rect;
		sf::RectangleShape sf_rect;
	
	public:
		BoxCollider2D(GameObject* owner);
		virtual ~BoxCollider2D() = default;

		void SetScale(maths::TVecteur2<float>& scale);

		maths::Rectangle<float>& GetShape();

		virtual void Update(float dt, systeme::Systeme& m_systeme) override;
		virtual void Render(sf::RenderWindow& m_window) override;
		virtual void Imgui() override;
		
		virtual void CreateInerties() override;	
	};
}