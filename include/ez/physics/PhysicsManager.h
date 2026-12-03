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
	
		void SetScene(ez::GameScene* scene);
		
		void Update(float dt, systeme::Systeme& m_systeme);

	private:
		void SetObjectWithCollider();

		// Check collisions
		bool SeparatedAxisTheorem(GameObject& obj, GameObject& other);

		bool CheckCollisionAABB(GameObject& obj, GameObject& other);
		bool CheckCollisionOBB(GameObject& obj, GameObject& other);

		// Resolve collisions
		void ResolveCollision(GameObject& obj, GameObject& other);
	};
}