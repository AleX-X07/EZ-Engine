#pragma once
#include <cmath>

#include <ez/GameScene.h>

#include <ez/components/physics/2D/Rigidbody2D.h>

namespace ez::components::physics
{
	class BoxCollider2D final : public Rigidbody2D
	{
	private:
		maths::Rectangle<float> m_rect;
		sf::RectangleShape sf_rect;

		data::Transform2D m_transform;

		bool debug = false;

	public:
		bool isActive = true;
		bool isTrigger = false;
		bool isStatic = false;

	public:
		BoxCollider2D(GameObject* owner);
		virtual ~BoxCollider2D() = default;

		void SetScale(maths::TVecteur2<float>& scale);

		maths::Rectangle<float>& GetShape();
		data::Transform2D& GetTransform();

		// Need func OnTrigger enter/leave/stay
		bool OnTriggerEnter(GameObject& other);
		bool OnTriggerStay(GameObject& other);
		bool OnTriggerLeave(GameObject& other);

		virtual void Update(float dt, systeme::Systeme& m_systeme) override;
		virtual void Render(sf::RenderWindow& m_window) override;
		virtual void Imgui() override;
	};
}