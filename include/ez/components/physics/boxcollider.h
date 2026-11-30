#pragma once
#include <cmath>

#include <ez/GameScene.h>

#include <ez/components/physics/Rigidbody.h>

namespace ez::components::physics
{
	class BoxCollider final : public Rigidbody
	{
	private:
		maths::Rectangle m_rect = maths::Rectangle(maths::TVecteur2<float>({ 1.0f, 1.0f }));
		maths::TVecteur2<float> m_size = { 1.f, 1.f };
		sf::RectangleShape debug_rect;

		bool debug = false;

	public:
		bool isTrigger = false;
		bool isStatic = false;

	public:
		BoxCollider(GameObject* owner);
		virtual ~BoxCollider() = default;

		void SetSize(maths::TVecteur2<float>& size);
		maths::Rectangle& GetRectangle();

		// Need func OnTrigger enter/leave/stay
		bool OnTriggerEnter(GameObject& other);
		bool OnTriggerStay(GameObject& other);
		bool OnTriggerLeave(GameObject& other);

		bool CheckCollisionAABB(GameObject& other);

		virtual void Update(float dt, systeme::Systeme& m_systeme);
		virtual void Render(sf::RenderWindow& m_window) override;
		virtual void Imgui() override;
	};
}