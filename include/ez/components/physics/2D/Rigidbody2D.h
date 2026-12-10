#pragma once
#include <ez/Component.h>
#include <ez/GameScene.h>

#include <maths/maths.h>

namespace ez::components::physics
{
	class Rigidbody2D : public Component
	{
	public:
		// Velocity
		maths::TVecteur2<float> LineareVelocity = { 0.0f,0.0f };
		float AngularVelocity = 0.0f;
		
		// Physics var
		float Mass = 0.0f;
		float Restitution = 0.0f; // entre 0 et 1, 0 = très dure
		float Inerties = 0.0f;
		
		// Behaviour 
		bool isStatic = true;
		bool isTrigger = false;
		
		// Transform
		data::Transform2D m_transform;

		// Imgui - Debug
		bool isActive = true;
		bool debug = false;
		
	public:
		Rigidbody2D(GameObject* owner);
		virtual ~Rigidbody2D() = default;
		
		virtual void Update(float dt, systeme::Systeme& m_systeme) override;
		
		// Need func OnTrigger enter/leave/stay
		virtual bool OnTriggerEnter(GameObject& other) { return false; }
		virtual bool OnTriggerStay(GameObject& other) { return false; }
		virtual bool OnTriggerLeave(GameObject& other) {return false; }
		
		data::Transform2D& GetTransform();
		
	protected:
		virtual void CreateInerties() {}
	};
}