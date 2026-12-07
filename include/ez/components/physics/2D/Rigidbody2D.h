#pragma once
#include <ez/Component.h>

#include <maths/maths.h>

namespace ez::components::physics
{
	class Rigidbody2D : public Component
	{
	public:
		maths::TVecteur2<float> Velocity = { 0.0f,0.0f };
		float AngularVelocity = 0.0f;
		float Mass = 0.0f;
		bool IsDynamic = true;
		data::Transform2D m_transform;

	public:
		Rigidbody2D(GameObject* owner);
		virtual ~Rigidbody2D() = default;

		virtual void Update(float dt, systeme::Systeme& m_systeme) override;
	};
}