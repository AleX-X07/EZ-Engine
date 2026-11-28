#pragma once

#include <ez/GameScene.h>
#include <systeme/Systeme.h>

namespace ez::physics
{
	class PhysicsManager
	{
	private:
		ez::GameScene* m_scene = nullptr;

		std::vector<ez::GameObject*> m_collider;

	public:
		PhysicsManager() = default;
		~PhysicsManager() = default;
	
		void SetObjectWithCollider();

		void SetScene(ez::GameScene* scene);
		
		// Behaviour collisions
		void ResolveCollisionAABB(GameObject& obj, GameObject& other);

		void Update(float dt, systeme::Systeme& m_systeme);
	};
}